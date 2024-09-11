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

void ABasePlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (ABaseCharacter* const BaseCharacterPawn = Cast<ABaseCharacter>(InPawn))
	{
		PossessedCharacter = BaseCharacterPawn;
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
		PossessedCharacter->Aim(Value.Get<float>() > 0.5f);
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
			PossessedCharacter->Shoot(HitLocation);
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
		PossessedCharacter->Sprint(Value.Get<bool>());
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
