// Fill out your copyright notice in the Description page of Project Settings.

#include "BasePlayerController.h"
#include "BaseCharacter.h"
#include "InputActionValue.h"
#include "Camera/CameraComponent.h"
#include "CollisionChannels.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

ABasePlayerController::ABasePlayerController()
{
}

bool ABasePlayerController::GetWeaponFireTargetLocation(FVector& OutTargetLocation) const
{
	AWeaponBase* HeldWeapon = nullptr;
	if (!PossessedCharacter || !PossessedCharacter->TryGetWeaponInSocket(HeldWeapon, ABaseCharacter::EquippedWeaponSocket))
	{
		return false;
	}
	const UCameraComponent* const FollowCamera = PossessedCharacter->GetFollowCamera();
	if (!ensureAlways(FollowCamera))
	{
		return false;
	}

	// Get center of viewport
	int32 ViewportX, ViewportY;
	GetViewportSize(ViewportX, ViewportY);
	FVector2D ViewportCenter(ViewportX / 2, ViewportY / 2);
	FVector2D AimScreenSpace = ViewportCenter + HeldWeapon->GetRecoilOffset();
	FVector	  WorldLocation, WorldDirection;
	DeprojectScreenPositionToWorld(AimScreenSpace.X, AimScreenSpace.Y, WorldLocation, WorldDirection);

	OutTargetLocation = WorldLocation + WorldDirection * HeldWeapon->GetWeaponData().Range;

	FCollisionQueryParams Params = FCollisionQueryParams::DefaultQueryParam;
	Params.AddIgnoredActor(this);
	TArray<AActor*> AttachedActors;
	GetAttachedActors(AttachedActors, true);
	for (AActor* AttachedActor : AttachedActors)
	{
		Params.AddIgnoredActor(AttachedActor);
	}

	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(
			Hit,
			FollowCamera->GetComponentLocation(),
			OutTargetLocation,
			ECC_Bullet,
			Params))
	{
		// Overshoot a tad for minor animation movements on targets
		OutTargetLocation = Hit.Location + (FollowCamera->GetForwardVector() * 10.f);
	}

	return true;
}

void ABasePlayerController::AddInteractable(AInteractableActor* Item)
{
	check(Item);
	if (Item->IsInteractable(PossessedCharacter))
	{
		Interactables.Add(Item);
	}
}

void ABasePlayerController::RemoveInteractable(AInteractableActor* Item)
{
	check(Item);
	Interactables.Remove(Item);
}

AInteractableActor* ABasePlayerController::GetFocusedInteractable() const
{
	if (!PossessedCharacter)
	{
		return nullptr;
	}

	const UCameraComponent* FollowCamera = PossessedCharacter->GetFollowCamera();
	check(FollowCamera);

	const FVector CameraLocation = FollowCamera->GetComponentLocation();
	const FVector CameraDirection = FollowCamera->GetForwardVector();

	float				BestDot = -1.f;
	AInteractableActor* BestInteractable = nullptr;
	for (AInteractableActor* Interactable : Interactables)
	{
		// Calculate the direction to the interactable
		const FVector InteractableLocation = Interactable->GetInteractableLocation();
		const FVector DirectionToInteractable = (InteractableLocation - CameraLocation).GetSafeNormal();
		const float	  Dot = FVector::DotProduct(DirectionToInteractable, CameraDirection);
		if (Dot > BestDot)
		{
			BestDot = Dot;
			BestInteractable = Interactable;
		}
	}

	return BestInteractable;
}

bool ABasePlayerController::PickupGrenade()
{
	if (Grenades + 1 <= MaxGrenades)
	{
		Grenades++;
		OnGrenadeCountChanged.Broadcast();
		return true;
	}
	return false;
}

void ABasePlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ReceivePossess(InPawn);

	if (ABaseCharacter* const BaseCharacterPawn = Cast<ABaseCharacter>(InPawn))
	{
		PossessedCharacter = BaseCharacterPawn;
		PossessedCharacter->OnTakePointDamage.AddDynamic(this, &ABasePlayerController::OnPossessedPawnTakePointDamage);

		// The camera shake will always run, we will adjust the scale based on the player's health
		LowHealthCameraShakeInstance = PlayerCameraManager->StartCameraShake(LowHealthCameraShake);
	}
}

void ABasePlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (PossessedCharacter && PossessedCharacter->GetDamageComponent() && LowHealthCameraShakeInstance)
	{
		const float HealthPercentage = PossessedCharacter->GetDamageComponent()->GetActualHealth() / PossessedCharacter->GetDamageComponent()->GetHealth();
		LowHealthCameraShakeInstance->ShakeScale = 1.f - HealthPercentage;
	}
}

void ABasePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ABasePlayerController::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ABasePlayerController::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Look);

		// Sprinting
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Sprint);

		// Aiming
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Aim);

		// Shooting
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Shoot);

		// Reloading
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Reload);

		// Weapon Swapping
		EnhancedInputComponent->BindAction(EquipPrimaryAction, ETriggerEvent::Triggered, this, &ABasePlayerController::EquipPrimary);
		EnhancedInputComponent->BindAction(EquipSecondaryAction, ETriggerEvent::Triggered, this, &ABasePlayerController::EquipSecondary);

		// Interacting
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Interact);

		// Swapping Shoulder
		EnhancedInputComponent->BindAction(SwapShoulderAction, ETriggerEvent::Triggered, this, &ABasePlayerController::SwapShoulder);

		// Crouching
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Crouch);

		// Throwing Grenades
		EnhancedInputComponent->BindAction(GrenadeAction, ETriggerEvent::Triggered, this, &ABasePlayerController::AimGrenade);
		EnhancedInputComponent->BindAction(GrenadeAction, ETriggerEvent::Completed, this, &ABasePlayerController::ThrowGrenade);
	}
}

void ABasePlayerController::Move(const FInputActionValue& Value)
{
	if (APawn* ControlledPawn = GetPawn())
	{
		// input is a Vector2D
		FVector2D	   MovementVector = Value.Get<FVector2D>();
		const FRotator Rotation = GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		ControlledPawn->AddMovementInput(ForwardDirection, MovementVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ABasePlayerController::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	AddYawInput(LookAxisVector.X);
	AddPitchInput(LookAxisVector.Y);
}

void ABasePlayerController::Aim(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->Aim(Value.Get<bool>());
	}
}

void ABasePlayerController::Shoot(const FInputActionValue& Value)
{
	const float Actuation = Value.Get<float>();
	const bool	bTriggerPulled = Actuation > 0.5f;

	AWeaponBase* HeldWeapon = nullptr;
	if (PossessedCharacter != nullptr && PossessedCharacter->TryGetWeaponInSocket(HeldWeapon, ABaseCharacter::EquippedWeaponSocket))
	{
		if (!bTriggerPulled)
		{
			HeldWeapon->SetTriggerPulled(false);
			return;
		}

		if ((HeldWeapon->GetWeaponData().Flags & (uint8)EWeaponFlags::SINGLE) == (uint8)EWeaponFlags::SINGLE && HeldWeapon->GetTriggerPulled())
		{
			return;
		}

		if ((HeldWeapon->GetWeaponData().Flags & (uint8)EWeaponFlags::BURST) == (uint8)EWeaponFlags::BURST && HeldWeapon->GetTriggerPulled() && HeldWeapon->GetShotsFired() >= HeldWeapon->GetWeaponData().BurstCount)
		{
			return;
		}

		HeldWeapon->SetTriggerPulled(bTriggerPulled);

		FVector HitLocation;
		if (GetWeaponFireTargetLocation(HitLocation))
		{
			if (PossessedCharacter->Shoot(HitLocation))
			{
				ClientPlayForceFeedback(HeldWeapon->GetWeaponData().ShootFeedback);
			}
			else
			{
				if (HeldWeapon->GetCurrentClip() <= 0)
				{
					PossessedCharacter->Reload();
				}
			}
		}
	}
}

void ABasePlayerController::Reload(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->Reload();
	}
}

void ABasePlayerController::Sprint(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		bool bStartSprinting = Value.Get<bool>();
		if (bStartSprinting)
		{
			bStartSprinting = !PossessedCharacter->IsSprinting();
		}
		PossessedCharacter->Sprint(bStartSprinting);
	}
}

void ABasePlayerController::Jump(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->Jump();
	}
}

void ABasePlayerController::StopJumping(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->StopJumping();
	}
}

void ABasePlayerController::EquipPrimary(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->EquipPrimary();
	}
}

void ABasePlayerController::EquipSecondary(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->EquipSecondary();
	}
}

void ABasePlayerController::Interact(const FInputActionValue& Value)
{
	if (AInteractableActor* const Interactable = GetFocusedInteractable())
	{
		Interactable->Interact(PossessedCharacter);
		RemoveInteractable(Interactable);
	}
}

void ABasePlayerController::SwapShoulder(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->SwapShoulder();
	}
}

void ABasePlayerController::Crouch(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		if (PossessedCharacter->IsCrouching())
		{
			PossessedCharacter->UnCrouch();
		}
		else
		{
			PossessedCharacter->Crouch();
		}
	}
}

void ABasePlayerController::AimGrenade(const FInputActionValue& Value)
{
	if (Grenades <= 0)
	{
		return;
	}

	if (PossessedCharacter)
	{
		FPredictProjectilePathParams Params;

		Params.LaunchVelocity = CalculateGrenadeThrowVelocity();
		Params.StartLocation = PossessedCharacter->GetGrenadeThrowFromLocation();
		Params.SimFrequency = 15.f;
		Params.MaxSimTime = 5.f;
		Params.bTraceWithCollision = true;
		Params.bTraceWithChannel = true;
		Params.TraceChannel = ECC_Environment;
		Params.ProjectileRadius = 8.f;

		UGameplayStatics::PredictProjectilePath(GetWorld(), Params, GrenadeAimResult);

		// Spawn area actor at last point
		if (GrenadeAimResult.HitResult.bBlockingHit)
		{
			if (!GrenadeAreaVisualiserInstance)
			{
				GrenadeAreaVisualiserInstance = GetWorld()->SpawnActor<AActor>(GrenadeAreaVisualiser, GrenadeAimResult.HitResult.Location, FRotator::ZeroRotator);
			}

			if (GrenadeAreaVisualiserInstance)
			{
				GrenadeAreaVisualiserInstance->SetActorLocation(GrenadeAimResult.HitResult.Location);
			}
		}
		else
		{

			if (GrenadeAreaVisualiserInstance)
			{
				GrenadeAreaVisualiserInstance->Destroy();
				GrenadeAreaVisualiserInstance = nullptr;
			}
		}
	}
}

void ABasePlayerController::ThrowGrenade(const FInputActionValue& Value)
{
	if (Grenades <= 0)
	{
		return;
	}

	if (PossessedCharacter)
	{
		// Clear aim data
		GrenadeAimResult = FPredictProjectilePathResult();

		if (GrenadeAreaVisualiserInstance)
		{
			GrenadeAreaVisualiserInstance->Destroy();
			GrenadeAreaVisualiserInstance = nullptr;
		}

		PossessedCharacter->ThrowGrenade(CalculateGrenadeThrowVelocity());

		Grenades--;
		OnGrenadeCountChanged.Broadcast();
	}
}

void ABasePlayerController::OnPossessedPawnTakePointDamage(AActor* DamagedActor, float Damage, AController* InstigatedBy, FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName, FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser)
{
	if (Damage > 0)
	{
		ClientPlayForceFeedback(ImpactFeedback);
	}
}

FVector ABasePlayerController::CalculateGrenadeThrowVelocity() const
{
	if (PossessedCharacter)
	{
		// Get the current direction of the camera
		const UCameraComponent* FollowCamera = PossessedCharacter->GetFollowCamera();
		check(FollowCamera);

		// Provide a 25 degree upwards pitch to the throw, prevents the player having to always look up
		// Also gives a nicer looking arc to the throw
		return FollowCamera->GetForwardVector().RotateAngleAxis(-25.f, FollowCamera->GetRightVector()) * GrenadeThrowForce;
	}

	return FVector();
}
