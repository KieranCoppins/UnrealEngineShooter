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
#include "Kismet/GameplayStatics.h"
#include "UEShooter54GameState.h"

#include "WeaponBase.h"
#include "Grenade.h"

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
	DesiredSpringArmYOffset = CameraBoom->SocketOffset.Y;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Create a damage component
	DamageComponent = CreateDefaultSubobject<UActorDamageComponent>(TEXT("DamageComponent"));

	// Create a physical animation component
	PhysicalAnimComponent = CreateDefaultSubobject<UCharacterPhysicalAnimComponent>(TEXT("PhysicalAnimComponent"));
}

void ABaseCharacter::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	TeamId = (EGameTeam)NewTeamID.GetId();
}

UAISense_Sight::EVisibilityResult ABaseCharacter::CanBeSeenFrom(const FCanBeSeenFromContext& Context, FVector& OutSeenLocation, int32& OutNumberOfLoSChecksPerformed, int32& OutNumberOfAsyncLosCheckRequested, float& OutSightStrength, int32* UserData, const FOnPendingVisibilityQueryProcessedDelegate* Delegate)
{
	if (Context.IgnoreActor == this)
	{
		return UAISense_Sight::EVisibilityResult::NotVisible;
	}

	if (Context.ObserverLocation.Equals(GetActorLocation(), 1e-3f))
	{
		return UAISense_Sight::EVisibilityResult::Visible;
	}

	if (USkeletalMeshComponent* const Skeleton = GetMesh())
	{
		FVector TargetLocation;
		if (IsInCombat())
		{
			// Do a LoS check to the head
			TargetLocation = Skeleton->GetBoneLocation(TEXT("head"));
		}
		else
		{
			// Do a LoS check to the chest
			TargetLocation = Skeleton->GetBoneLocation(TEXT("spine_05"));
		}
		FHitResult			  LoSResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(Context.IgnoreActor);

		OutNumberOfLoSChecksPerformed++;
		if (GetWorld()->LineTraceSingleByChannel(LoSResult, Context.ObserverLocation, TargetLocation, ECC_Bullet, Params))
		{
			if (LoSResult.GetActor() == this)
			{
				OutSeenLocation = LoSResult.ImpactPoint;
				return UAISense_Sight::EVisibilityResult::Visible;
			}
		}
	}
	return UAISense_Sight::EVisibilityResult::NotVisible;
}

void ABaseCharacter::GetActorEyesViewPoint(FVector& OutLocation, FRotator& OutRotation) const
{
	if (USkeletalMeshComponent* const Skeleton = GetMesh())
	{
		FTransform HeadTransform = Skeleton->GetBoneTransform(TEXT("head"), ERelativeTransformSpace::RTS_World);
		OutLocation = HeadTransform.GetLocation();
		FRotator HeadRotation = HeadTransform.GetRotation().GetRightVector().ToOrientationRotator();
		HeadRotation.Pitch = 0.f;
		OutRotation = HeadRotation;
	}
	else
	{
		OutLocation = GetActorLocation();
		OutRotation = GetActorRotation();
	}
}

FVector ABaseCharacter::GetGrenadeThrowFromLocation() const
{
	FVector ForwardVector = GetControlRotation().Vector();
	ForwardVector.Z = 0.f;
	ForwardVector.Normalize();

	FVector Location = GetActorLocation();
	Location += ForwardVector * (GetCapsuleComponent()->GetUnscaledCapsuleRadius() + 15.f);
	Location.Z += GetCapsuleComponent()->GetScaledCapsuleHalfHeight() / 2.f;
	return Location;
}

void ABaseCharacter::PickUpWeapon(AWeaponBase* const Weapon)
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

bool ABaseCharacter::HasWeaponEquipped(AWeaponBase*& OutWeapon, const AWeaponBase& Weapon) const
{
	if (TryGetWeaponInSocket(OutWeapon, EquippedWeaponSocket) && OutWeapon->GetWeaponData().Name == Weapon.GetWeaponData().Name)
	{
		return true;
	}
	else if (TryGetWeaponInSocket(OutWeapon, PrimaryWeaponSocket) && OutWeapon->GetWeaponData().Name == Weapon.GetWeaponData().Name)
	{
		return true;
	}
	else if (TryGetWeaponInSocket(OutWeapon, SecondaryWeaponSocket) && OutWeapon->GetWeaponData().Name == Weapon.GetWeaponData().Name)
	{
		return true;
	}

	OutWeapon = nullptr;
	return false;
}

void ABaseCharacter::SwapWeapon()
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
	OutWeapon = GetWeaponInSocket(SocketName);
	return OutWeapon != nullptr;
}

void ABaseCharacter::SetCombatMode(ECombatMode NewCombatMode)
{
	if (AUEShooter54GameState* const GameState = Cast<AUEShooter54GameState>(UGameplayStatics::GetGameState(GetWorld())))
	{
		GameState->SetCombatMode(NewCombatMode);
	}
}

const bool ABaseCharacter::IsInCombat() const
{
	if (AUEShooter54GameState* const GameState = Cast<AUEShooter54GameState>(UGameplayStatics::GetGameState(GetWorld())))
	{
		return GameState->GetCombatMode() == ECombatMode::Combat;
	}

	return false;
}

const bool ABaseCharacter::IsSprinting() const
{
	check(GetCharacterMovement());

	return GetCharacterMovement()->MaxWalkSpeed == GetRunSpeed();
}

const bool ABaseCharacter::IsCrouching() const
{
	check(GetCharacterMovement());
	return GetCharacterMovement()->IsCrouching();
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (DamageComponent)
	{
		DamageComponent->OnDeath.AddUObject(this, &ABaseCharacter::OnDeath);
	}

	// Initialise Vars
	DesiredSpringArmLength = CameraBoom->TargetArmLength;
	DesiredSpringArmYOffset = CameraBoom->SocketOffset.Y;

	if (AUEShooter54GameState* const GameState = Cast<AUEShooter54GameState>(UGameplayStatics::GetGameState(GetWorld())))
	{
		GameState->OnCombatModeChanged.AddDynamic(this, &ABaseCharacter::UpdateMovementSpeed);
	}

	FActorSpawnParameters WeaponSpawnParams;
	// Spawn Weapons
	if (!SpawnPrimaryWeapon.IsNull())
	{
		WeaponSpawnParams.CustomPreSpawnInitalization = [this](AActor* Actor) {
			if (AWeaponBase* Weapon = Cast<AWeaponBase>(Actor))
			{
				Weapon->LoadWeaponData(SpawnPrimaryWeapon);
			}
		};
		AWeaponBase* const SpawnedPrimaryWeapon = GetWorld()->SpawnActor<AWeaponBase>(WeaponBP, GetActorLocation(), GetActorRotation(), WeaponSpawnParams);
		PickUpWeapon(SpawnedPrimaryWeapon);
	}

	// Spawn Secondary Weapon
	if (!SpawnSecondaryWeapon.IsNull())
	{
		WeaponSpawnParams.CustomPreSpawnInitalization = [this](AActor* Actor) {
			if (AWeaponBase* Weapon = Cast<AWeaponBase>(Actor))
			{
				Weapon->LoadWeaponData(SpawnSecondaryWeapon);
			}
		};
		AWeaponBase* const SpawnedSecondaryWeapon = GetWorld()->SpawnActor<AWeaponBase>(WeaponBP, GetActorLocation(), GetActorRotation(), WeaponSpawnParams);
		SpawnedSecondaryWeapon->LoadWeaponData(SpawnSecondaryWeapon);
		PickUpWeapon(SpawnedSecondaryWeapon);
	}

	if (DamageComponent)
	{
		if (FollowCamera)
		{
			FollowCamera->PostProcessSettings.bOverride_ColorSaturation = true;
		}

		DamageComponent->OnHealthChanged.AddDynamic(this, &ABaseCharacter::OnHealthChanged);
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		CachedCrouchedHalfHeight = MoveComp->GetCrouchedHalfHeight();
	}

	OnTakePointDamage.AddDynamic(this, &ABaseCharacter::OnTookPointDamage);
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (DesiredSpringArmLength != CameraBoom->TargetArmLength)
	{
		CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, DesiredSpringArmLength, DeltaTime, 10.f);
	}

	if (DesiredSpringArmYOffset != CameraBoom->SocketOffset.Y)
	{
		CameraBoom->SocketOffset.Y = FMath::FInterpTo(CameraBoom->SocketOffset.Y, DesiredSpringArmYOffset, DeltaTime, 10.f);
	}

	if (GetCharacterMovement()->GetLastInputVector().Length() > 0.f)
	{
		GetCharacterMovement()->bUseControllerDesiredRotation = true;
	}
	else
	{
		if (bIsAiming && !GetCharacterMovement()->bUseControllerDesiredRotation)
		{
			const double AimingDirDot = FVector::DotProduct(GetActorForwardVector(), GetControlRotation().Vector());

			if (AimingDirDot < -0.1f)
			{
				GetCharacterMovement()->bUseControllerDesiredRotation = true;
			}
		}

		if (GetCharacterMovement()->bUseControllerDesiredRotation)
		{
			if (!bIsAiming)
			{
				GetCharacterMovement()->bUseControllerDesiredRotation = false;
			}

			const double AimingDirDot = FVector::DotProduct(GetActorForwardVector(), GetControlRotation().Vector());
			if (AimingDirDot > 0.98f)
			{
				GetCharacterMovement()->bUseControllerDesiredRotation = false;
			}
		}
	}

	if (DamageComponent && FollowCamera)
	{
		const float HealthPercentage = DamageComponent->GetActualHealth() / DamageComponent->GetHealth();
		FollowCamera->PostProcessSettings.ColorSaturation = FVector4(HealthPercentage, HealthPercentage, HealthPercentage, 1.f);
	}
}

void ABaseCharacter::EquipWeapon(AWeaponBase& Weapon)
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		HolsterWeapon(*HeldWeapon);
	}

	if (UAnimInstance* const AnimInstance = GetAnimInstance())
	{
		if (Weapon.GetWeaponData().EquipMontage)
		{
			AnimInstance->Montage_Play(Weapon.GetWeaponData().EquipMontage);
		}
	}

	Weapon.GetMesh()->SetSimulatePhysics(false);
	GetMesh()->LinkAnimClassLayers(Weapon.GetWeaponData().AnimBlueprint);
	GetMesh()->UnlinkAnimClassLayers(UnarmedAnimBlueprint);
	AttachWeaponToSocket(Weapon, EquippedWeaponSocket);
	LastEquippedWeapon = &Weapon;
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

void ABaseCharacter::DropWeapon(AWeaponBase& Weapon)
{
	Weapon.GetMesh()->SetSimulatePhysics(true);
	GetMesh()->UnlinkAnimClassLayers(Weapon.GetWeaponData().AnimBlueprint);
	GetMesh()->LinkAnimClassLayers(UnarmedAnimBlueprint);
	Weapon.GetMesh()->SetPhysicsAsset(Weapon.GetWeaponData().NormalPhysicsAsset, true);
	Weapon.DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Weapon.OnWeaponDetached.Broadcast();

	if (&Weapon == LastEquippedWeapon)
	{
		LastEquippedWeapon = nullptr;
	}

	OnWeaponDrop.Broadcast(&Weapon);
}

void ABaseCharacter::AttachWeaponToSocket(AWeaponBase& Weapon, const FName& SocketName) const
{
	Weapon.DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Weapon.AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, SocketName);
	Weapon.OnWeaponAttached.Broadcast();
}

void ABaseCharacter::UpdateMovementSpeed(ECombatMode NewCombatMode)
{
	if (UCharacterMovementComponent* const MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = GetWalkSpeed();
		MovementComponent->MaxWalkSpeedCrouched = CrouchWalkSpeed;
	}
}

void ABaseCharacter::OnHealthChanged()
{
	check(PhysicalAnimComponent);
	PhysicalAnimComponent->SetHealthPercent(DamageComponent->GetActualHealth() / DamageComponent->GetHealth());
}

void ABaseCharacter::OnTookPointDamage(AActor* DamagedActor, float Damage, AController* InstigatedBy, FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName, FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser)
{
	check(PhysicalAnimComponent);
	PhysicalAnimComponent->Impact(-ShotFromDirection, BoneName);
}

float ABaseCharacter::GetRunSpeed() const
{
	return IsInCombat() ? CombatRunSpeed : BaseRunSpeed;
}

float ABaseCharacter::GetWalkSpeed() const
{
	return IsInCombat() ? CombatWalkSpeed : BaseWalkSpeed;
}

void ABaseCharacter::OnDeath(AActor* const DeathSource)
{
	// Drop all weapons
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		DropWeapon(*HeldWeapon);
	}

	if (AWeaponBase* const PrimaryWeapon = GetWeaponInSocket(PrimaryWeaponSocket))
	{
		DropWeapon(*PrimaryWeapon);
	}

	if (AWeaponBase* const SecondaryWeapon = GetWeaponInSocket(SecondaryWeaponSocket))
	{
		DropWeapon(*SecondaryWeapon);
	}

	// Drop grenade if throwing grenade
	if (bThrowingGrenade)
	{
		SpawnGrenade(false);
	}
}

FVector ABaseCharacter::GetAimLocation() const
{
	FVector AimLocation = GetActorLocation();

	// Our actor location's z offset is our current capsule half height, we need to add the difference to what the half height would be when crouched
	if (IsCrouching())
	{
		AimLocation.Z += -(GetCapsuleComponent()->GetScaledCapsuleHalfHeight()) + (CachedCrouchedHalfHeight + PeakHeight) * 2;
	}
	else
	{
		AimLocation.Z += GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	}

	// Just knock a touch off the top to bring it down to more chest level
	AimLocation.Z -= 20.f;

	return AimLocation;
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

USplineComponent* ABaseCharacter::GetPathSpline() const
{
	if (PathSplineActor)
	{
		return PathSplineActor->FindComponentByClass<USplineComponent>();
	}
	return nullptr;
}

UAnimInstance* ABaseCharacter::GetAnimInstance() const
{
	if (USkeletalMeshComponent* const MeshPtr = GetMesh())
	{
		return MeshPtr->GetAnimInstance();
	}
	return nullptr;
}

void ABaseCharacter::Aim(const bool bAim)
{
	if (bAim != bIsAiming)
	{
		bIsAiming = bAim;
		OnAimStateChanged.Broadcast(bIsAiming);

		if (bIsAiming)
		{
			DesiredSpringArmLength = AimingSpringArmLength;
			GetCharacterMovement()->MaxWalkSpeed = AimingWalkSpeed;

			if (IsCrouching())
			{
				GetCharacterMovement()->SetCrouchedHalfHeight(CachedCrouchedHalfHeight + PeakHeight);

				// Recrouch to get new capsule size
				GetCharacterMovement()->Crouch();
			}

			AWeaponBase* EquippedWeapon = GetWeaponInSocket(EquippedWeaponSocket);
			if (!EquippedWeapon && LastEquippedWeapon)
			{
				EquipWeapon(*LastEquippedWeapon);
			}
		}
		else
		{
			DesiredSpringArmLength = DefaultSpringArmLength;
			GetCharacterMovement()->MaxWalkSpeed = GetWalkSpeed();
			GetCharacterMovement()->SetCrouchedHalfHeight(CachedCrouchedHalfHeight);

			if (IsCrouching())
			{
				// Recrouch to get new capsule size
				GetCharacterMovement()->Crouch();
			}
		}
	}
}

bool ABaseCharacter::Shoot(const FVector& Location)
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		if (HeldWeapon->Fire(Location))
		{
			if (UAnimInstance* const AnimInstance = GetAnimInstance())
			{
				const FWeaponData& WeaponData = HeldWeapon->GetWeaponData();
				AnimInstance->Montage_Play(WeaponData.FireMontage);

				USkeletalMeshComponent* const WeaponMesh = HeldWeapon->GetMesh();

				if (ensureAlways(WeaponMesh) && ensureAlways(WeaponMesh->GetAnimInstance()))
				{
					const float PlayRate = WeaponData.GunFireMontage->GetSectionLength(0) / (60.f / WeaponData.RateOfFire);
					WeaponMesh->GetAnimInstance()->Montage_Play(WeaponData.GunFireMontage, PlayRate);
				}
			}
			return true;
		}
	}
	return false;
}

bool ABaseCharacter::Reload()
{
	if (AWeaponBase* const HeldWeapon = GetWeaponInSocket(EquippedWeaponSocket))
	{
		if (UAnimInstance* const AnimInstance = GetAnimInstance())
		{
			if (HeldWeapon->GetCurrentClip() < HeldWeapon->GetWeaponData().ClipSize && HeldWeapon->GetCurrentAmmo() > 0)
			{
				if (!AnimInstance->Montage_IsPlaying(HeldWeapon->GetWeaponData().ReloadMontage))
				{
					AnimInstance->Montage_Play(HeldWeapon->GetWeaponData().ReloadMontage);

					USkeletalMeshComponent* const WeaponMesh = HeldWeapon->GetMesh();

					if (ensureAlways(WeaponMesh) && ensureAlways(WeaponMesh->GetAnimInstance()))
					{
						WeaponMesh->GetAnimInstance()->Montage_Play(HeldWeapon->GetWeaponData().GunReloadMontage);
					}

					return true;
				}
			}
		}
	}

	return false;
}

void ABaseCharacter::Sprint(const bool StartSprint)
{
	if (UCharacterMovementComponent* const MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = StartSprint ? GetRunSpeed() : GetWalkSpeed();
		MovementComponent->MaxWalkSpeedCrouched = StartSprint ? CrouchRunSpeed : CrouchWalkSpeed;
	}
}

void ABaseCharacter::SwapShoulder()
{
	bInvertShoulder = !bInvertShoulder;
	if (CameraBoom)
	{
		if (bInvertShoulder)
		{
			DesiredSpringArmYOffset = LeftShoulderOffset;
		}
		else
		{
			DesiredSpringArmYOffset = RightShoulderOffset;
		}
	}
}

void ABaseCharacter::EquipPrimary()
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

void ABaseCharacter::EquipSecondary()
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

void ABaseCharacter::ThrowGrenade(const FVector& Velocity)
{
	CachedGrenadeVelocity = Velocity;

	if (UAnimInstance* AnimInstance = GetAnimInstance())
	{
		if (AnimInstance->Montage_IsPlaying(GrenadeThrowMontage))
		{
			return;
		}

		AnimInstance->Montage_Play(GrenadeThrowMontage);
		bThrowingGrenade = true;
	}
	else
	{
		SpawnGrenade();
	}
}

void ABaseCharacter::SpawnGrenade(const bool bThrow)
{
	bThrowingGrenade = false;
	// Spawn the grenade actor and set its velocity
	if (GrenadeBP)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = this;

		AGrenade* const Grenade = GetWorld()->SpawnActor<AGrenade>(GrenadeBP, GetGrenadeThrowFromLocation(), GetActorRotation(), SpawnParams);
		if (bThrow && Grenade)
		{
			Grenade->Throw(CachedGrenadeVelocity);
		}
	}
}

float ABaseCharacter::InternalTakePointDamage(float Damage, FPointDamageEvent const& PointDamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	check(EventInstigator);
	// Only the player can deal headshot damage
	if (EventInstigator->IsPlayerController() && PointDamageEvent.HitInfo.BoneName.ToString().Contains("HEAD"))
	{
		return 1000.f;
	}
	return Damage;
}

const FName ABaseCharacter::PrimaryWeaponSocket = "PRIMARY_SLOT";
const FName ABaseCharacter::SecondaryWeaponSocket = "SECONDARY_SLOT";
const FName ABaseCharacter::EquippedWeaponSocket = "EQUIP_SLOT";