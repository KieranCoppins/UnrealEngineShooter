// Copyright Epic Games, Inc. All Rights Reserved.

#include "BaseCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Engine/DamageEvents.h"
#include "CollisionChannels.h"

//////////////////////////////////////////////////////////////////////////
// ABaseCharacter

ABaseCharacter::ABaseCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 180.f;
	CameraBoom->bUsePawnControlRotation = true;
	DesiredSpringArmLength = CameraBoom->TargetArmLength;
	DefaultSpringArmLength = CameraBoom->TargetArmLength;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Create a damage component
	DamageComponent = CreateDefaultSubobject<UActorDamageComponent>(TEXT("DamageComponent"));
}

void ABaseCharacter::PickUpWeapon(AWeaponBase* const Weapon) const
{
	if (Weapon == nullptr)
	{
		return;
	}

	// Check weapon slot
	if (AWeaponBase* const CurrentWeapon = GetWeaponInSocket(GetSocketNameForWeapon(*Weapon)))
	{
		DropWeapon(*CurrentWeapon);
	}

	// Check our equipped weapon
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		if (HeldWeapon->GetWeaponData().Slot == Weapon->GetWeaponData().Slot)
		{
			GetMesh()->UnlinkAnimClassLayers(HeldWeapon->GetWeaponData().AnimBlueprint);
			DropWeapon(*HeldWeapon);
		}
		else
		{
			HolsterWeapon(*HeldWeapon);
		}
	}

	Weapon->GetMesh()->SetPhysicsAsset(Weapon->GetWeaponData().EquippedPhysicsAsset, true);
	EquipWeapon(*Weapon);
}

void ABaseCharacter::SwapWeapon() const
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		HolsterWeapon(*HeldWeapon);
		if (HeldWeapon->GetWeaponData().Slot == EWeaponSlot::PRIMARY)
		{
			if (AWeaponBase* const SecondaryWeapon = GetWeaponInSocket(SecondaryWeaponSocket))
			{
				EquipWeapon(*SecondaryWeapon);
			}
		}
		else
		{
			if (AWeaponBase* const PrimaryWeapon = GetWeaponInSocket(PrimaryWeaponSocket))
			{
				EquipWeapon(*PrimaryWeapon);
			}
		}
	}
}

bool ABaseCharacter::TryGetWeaponInSocket(AWeaponBase*& OutWeapon, const FName SocketName) const
{
	AWeaponBase* Weapon = GetWeaponInSocket(SocketName);
	if (Weapon)
	{
		OutWeapon = Weapon;
		return true;
	}
	return false;
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (UAnimInstance* const AnimInstance = GetAnimInstance())
	{
		AnimInstance->OnMontageStarted.AddDynamic(this, &ABaseCharacter::AnimMontageStarted);
		AnimInstance->OnMontageEnded.AddDynamic(this, &ABaseCharacter::AnimMontageFinished);
	}

	if (DamageComponent)
	{
		DamageComponent->OnDeath.AddUObject(this, &ABaseCharacter::OnDeath);
	}

	// Initialise Vars
	DesiredSpringArmLength = CameraBoom->TargetArmLength;
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (DesiredSpringArmLength != CameraBoom->TargetArmLength)
	{
		CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, DesiredSpringArmLength, DeltaTime, 10.f);
	}
}

void ABaseCharacter::EquipWeapon(AWeaponBase& Weapon) const
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		HolsterWeapon(*HeldWeapon);
	}

	Weapon.GetMesh()->SetSimulatePhysics(false);
	GetMesh()->LinkAnimClassLayers(Weapon.GetWeaponData().AnimBlueprint);
	GetMesh()->UnlinkAnimClassLayers(UnarmedAnimBlueprint);
	AttachWeaponToSocket(Weapon, EquippedWeaponSocket);
	OnWeaponEquip.Broadcast(&Weapon);
}

void ABaseCharacter::HolsterWeapon(AWeaponBase& Weapon) const
{
	Weapon.GetMesh()->SetSimulatePhysics(true);
	GetMesh()->UnlinkAnimClassLayers(Weapon.GetWeaponData().AnimBlueprint);
	GetMesh()->LinkAnimClassLayers(UnarmedAnimBlueprint);
	AttachWeaponToSocket(Weapon, GetSocketNameForWeapon(Weapon));
	OnWeaponHoster.Broadcast(&Weapon);
}

void ABaseCharacter::DropWeapon(AWeaponBase& Weapon) const
{
	Weapon.GetMesh()->SetSimulatePhysics(true);
	GetMesh()->UnlinkAnimClassLayers(Weapon.GetWeaponData().AnimBlueprint);
	GetMesh()->LinkAnimClassLayers(UnarmedAnimBlueprint);
	Weapon.GetMesh()->SetPhysicsAsset(Weapon.GetWeaponData().NormalPhysicsAsset, true);
	Weapon.DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	OnWeaponDrop.Broadcast(&Weapon);
}

void ABaseCharacter::AttachWeaponToSocket(AWeaponBase& Weapon, const FName& SocketName) const
{
	Weapon.DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Weapon.AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, SocketName);
}

void ABaseCharacter::AnimMontageStarted(UAnimMontage* Montage)
{
}

void ABaseCharacter::AnimMontageFinished(UAnimMontage* Montage, bool bInterrupted)
{
	if (!bInterrupted && Montage->GetName().ToUpper().Contains("RELOAD"))
	{
		if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
		{
			if (Montage == HeldWeapon->GetWeaponData().ReloadMontage)
			{
				HeldWeapon->Reload();
			}
		}
	}
}

void ABaseCharacter::OnDeath(AActor* const DeathSource)
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		DropWeapon(*HeldWeapon);
	}
}

AWeaponBase* ABaseCharacter::GetWeaponInSocket(const FName& SocketName) const
{
	TArray<AActor*> AttachedActors;
	GetAttachedActors(AttachedActors, true);

	for (AActor* AttachedActor : AttachedActors)
	{
		if (AttachedActor->GetAttachParentSocketName() == SocketName)
		{
			if (AWeaponBase* Weapon = Cast<AWeaponBase>(AttachedActor))
			{
				return Weapon;
			}
		}
	}
	return nullptr;
}

const FName& ABaseCharacter::GetSocketNameForWeapon(const AWeaponBase& Weapon) const
{
	if (Weapon.GetWeaponData().Slot == EWeaponSlot::PRIMARY)
	{
		return PrimaryWeaponSocket;
	}
	else if (Weapon.GetWeaponData().Slot == EWeaponSlot::SECONDARY)
	{
		return SecondaryWeaponSocket;
	}
	else
	{
		return EquippedWeaponSocket;
	}
}

UAnimInstance* ABaseCharacter::GetAnimInstance() const
{
	if (USkeletalMeshComponent* const MeshPtr = GetMesh())
	{
		return MeshPtr->GetAnimInstance();
	}
	return nullptr;
}

//////////////////////////////////////////////////////////////////////////
// Input

void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Look);

		// Aiming
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Aim);

		// Shooting
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Shoot);

		// Reloading
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Reload);

		// Weapon Swapping
		EnhancedInputComponent->BindAction(EquipPrimaryAction, ETriggerEvent::Triggered, this, &ABaseCharacter::EquipPrimary);
		EnhancedInputComponent->BindAction(EquipSecondaryAction, ETriggerEvent::Triggered, this, &ABaseCharacter::EquipSecondary);
	}
}

void ABaseCharacter::StartSprint(const bool StartSprint)
{
	if (UCharacterMovementComponent* const MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = StartSprint ? BaseRunSpeed : BaseWalkSpeed;
	}
}

void ABaseCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ABaseCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ABaseCharacter::Aim(const FInputActionValue& Value)
{
	const float Actuation = Value.Get<float>();
	bIsAiming = Actuation > 0.5f;

	if (bIsAiming)
	{
		DesiredSpringArmLength = AimingSpringArmLength;
		GetCharacterMovement()->MaxWalkSpeed = AimingWalkSpeed;
	}
	else
	{
		DesiredSpringArmLength = DefaultSpringArmLength;
		GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	}
}

void ABaseCharacter::Shoot(const FInputActionValue& Value)
{
	const float Actuation = Value.Get<float>();

	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		if (Actuation <= 0.5f)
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

		HeldWeapon->SetTriggerPulled(Actuation > 0.5f);

		if (APlayerController* const OwningController = Cast<APlayerController>(GetController()))
		{
			if (FollowCamera)
			{
				// Get center of viewport
				int32 ViewportX, ViewportY;
				OwningController->GetViewportSize(ViewportX, ViewportY);
				FVector2D ViewportCenter(ViewportX / 2, ViewportY / 2);
				FVector2D AimScreenSpace = ViewportCenter + HeldWeapon->GetRecoilOffset();
				FVector	  WorldLocation, WorldDirection;
				OwningController->DeprojectScreenPositionToWorld(AimScreenSpace.X, AimScreenSpace.Y, WorldLocation, WorldDirection);

				FVector HitLocation = WorldLocation + WorldDirection * HeldWeapon->GetWeaponData().Range;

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
						HitLocation,
						ECC_Bullet,
						Params))
				{
					HitLocation = Hit.ImpactPoint + (FollowCamera->GetForwardVector() * 10.f);
				}
				if (HeldWeapon->Fire(HitLocation))
				{
					if (UAnimInstance* const AnimInstance = GetAnimInstance())
					{
						AnimInstance->Montage_Play(HeldWeapon->GetWeaponData().FireMontage);
					}
				}
			}
		}
	}
}

void ABaseCharacter::Reload(const FInputActionValue& Value)
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		if (UAnimInstance* const AnimInstance = GetAnimInstance())
		{
			if (!AnimInstance->Montage_IsPlaying(HeldWeapon->GetWeaponData().ReloadMontage))
			{
				AnimInstance->Montage_Play(HeldWeapon->GetWeaponData().ReloadMontage);
			}
		}
	}
}

void ABaseCharacter::Sprint(const FInputActionValue& Value)
{
	const float Actuation = Value.Get<float>();
	StartSprint(Actuation > 0.5f);
}

float ABaseCharacter::InternalTakePointDamage(float Damage, FPointDamageEvent const& PointDamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (PointDamageEvent.HitInfo.BoneName.ToString().Contains("HEAD"))
	{
		return 1000.f;
	}
	return Damage;
}

void ABaseCharacter::EquipPrimary(const FInputActionValue& Value)
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		HolsterWeapon(*HeldWeapon);

		if (HeldWeapon->GetWeaponData().Slot == EWeaponSlot::PRIMARY)
		{
			return;
		}
	}

	if (AWeaponBase* const PrimaryWeapon = GetWeaponInSocket(PrimaryWeaponSocket))
	{
		EquipWeapon(*PrimaryWeapon);
	}
}

void ABaseCharacter::EquipSecondary(const FInputActionValue& Value)
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		HolsterWeapon(*HeldWeapon);

		if (HeldWeapon->GetWeaponData().Slot == EWeaponSlot::SECONDARY)
		{
			return;
		}
	}

	if (AWeaponBase* const SecondaryWeapon = GetWeaponInSocket(SecondaryWeaponSocket))
	{
		EquipWeapon(*SecondaryWeapon);
	}
}

const FName ABaseCharacter::PrimaryWeaponSocket = "PRIMARY_SLOT";
const FName ABaseCharacter::SecondaryWeaponSocket = "SECONDARY_SLOT";
const FName ABaseCharacter::EquippedWeaponSocket = "EQUIP_SLOT";