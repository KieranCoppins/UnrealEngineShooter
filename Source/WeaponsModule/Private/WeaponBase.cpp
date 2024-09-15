#include "WeaponBase.h"
#include "Engine/DamageEvents.h"
#include "CollisionChannels.h"
#include "BaseCharacter.h"
#include "BasePlayerController.h"

AWeaponBase::AWeaponBase()
	: CurrentAmmo(this), CurrentClip(this)
{
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	Mesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
	Mesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void AWeaponBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	RefreshWeaponData();
}

void AWeaponBase::PreInitializeComponents()
{
	Super::PreInitializeComponents();

	RefreshWeaponData();
}

void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
}

void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Bring recoil to center
	RecoilOffset = FMath::Vector2DInterpTo(RecoilOffset, FVector2D::ZeroVector, DeltaTime, WeaponData.RecoveryRate);

	FireCooldown -= DeltaTime;
	if (FireCooldown < 0.f)
	{
		FireCooldown = 0.f;
	}
}

void AWeaponBase::LoadWeaponData(FDataTableRowHandle NewWeaponData)
{
	WeaponDataHandle = NewWeaponData;
	RefreshWeaponData();
}

void AWeaponBase::RefreshWeaponData()
{
	if (const FWeaponData* const Data = WeaponDataHandle.GetRow<FWeaponData>(TEXT("")))
	{
		WeaponData = *Data;
		Mesh->SetSkeletalMesh(WeaponData.Mesh);
		Mesh->SetAnimInstanceClass(WeaponData.GunAnimBlueprint);
		CurrentClip = WeaponData.ClipSize;
		CurrentAmmo = WeaponData.MaxAmmo - WeaponData.ClipSize;
	}
}

bool AWeaponBase::Fire(const FVector TargetLocation)
{
	if (FireCooldown > 0.f)
	{
		return false;
	}

	if (CurrentClip > 0)
	{
		// Adjust ammo
		--CurrentClip;

		// Fire bullet and deal damage
		FCollisionQueryParams Params = FCollisionQueryParams::DefaultQueryParam;
		Params.AddIgnoredActor(this);

		AActor* const ParentActor = GetAttachParentActor();
		check(ParentActor);

		Params.AddIgnoredActor(ParentActor);

		if (APawn* const ParentPawn = Cast<APawn>(ParentActor))
		{
			ParentPawn->AddControllerPitchInput(-WeaponData.Kick);
		}

		FHitResult Hit;
		if (GetWorld()->LineTraceSingleByChannel(
				Hit,
				GetMuzzleLocation(),
				TargetLocation,
				ECC_Bullet,
				Params))
		{
			if (AActor* const HitActor = Hit.GetActor())
			{
				FVector Dir = (Hit.ImpactPoint - GetMuzzleLocation()).GetSafeNormal();

				// Using Unreal's built-in damage system
				FPointDamageEvent DamageEvent(WeaponData.Damage, Hit, -Dir, UDamageType::StaticClass());
				HitActor->TakeDamage(WeaponData.Damage, DamageEvent, ParentActor->GetInstigatorController(), this);
			}
		}

		// Add recoil
		RecoilOffset += rand() % 2 ? FVector2D(WeaponData.BulletRecoil, -WeaponData.BulletRecoil) : FVector2D(-WeaponData.BulletRecoil, -WeaponData.BulletRecoil);
		if (RecoilOffset.Size() > WeaponData.MaxSpread)
		{
			RecoilOffset = RecoilOffset.GetSafeNormal() * WeaponData.MaxSpread;
		}

		OnWeaponFire.Broadcast();

		FireCooldown = 60.f / WeaponData.RateOfFire;
		ShotsFired++;

		return true;
	}

	return false;
}

void AWeaponBase::Reload(bool bAffectAmmo)
{
	if (CurrentAmmo > 0)
	{
		if (bAffectAmmo)
		{
			const uint8 AmmoNeeded = WeaponData.ClipSize - CurrentClip;
			const uint8 AmmoToReload = FMath::Min<uint8>(CurrentAmmo, AmmoNeeded);

			CurrentClip += AmmoToReload;
			CurrentAmmo -= AmmoToReload;
		}
		else
		{
			CurrentClip = WeaponData.ClipSize;
		}

		OnWeaponReload.Broadcast();
	}
}

FVector AWeaponBase::GetMuzzleLocation() const
{
	return GetMesh()->GetSocketLocation(MuzzleSocket);
}

void AWeaponBase::SetTriggerPulled(const bool Value)
{
	bTriggerPulled = Value;

	if (!Value)
	{
		ShotsFired = 0;
	}
}

void AWeaponBase::Interact(AActor* const Interactor)
{
	if (ABaseCharacter* const Player = Cast<ABaseCharacter>(Interactor))
	{
		AWeaponBase* EquippedWeapon = nullptr;
		if (HasWeaponEquipped(EquippedWeapon, Player))
		{
			EquippedWeapon->CurrentAmmo = FMath::Clamp<uint8>(EquippedWeapon->CurrentAmmo + WeaponData.ClipSize, 0, WeaponData.MaxAmmo);
			CurrentAmmo = 0;
			Super::Interact(Interactor);
			return;
		}
		Player->PickUpWeapon(this);
		Super::Interact(Interactor);
	}
}

FVector AWeaponBase::GetInteractableLocation() const
{
	return GetActorLocation();
}

bool AWeaponBase::IsInteractable(AActor* const Interactor) const
{
	bool bCanTakeAmmo = true;
	if (ABaseCharacter* const Player = Cast<ABaseCharacter>(Interactor))
	{
		AWeaponBase* EquippedWeapon = nullptr;
		if (HasWeaponEquipped(EquippedWeapon, Player))
		{
			bCanTakeAmmo = EquippedWeapon->CurrentAmmo < EquippedWeapon->WeaponData.MaxAmmo;
		}
	}
	return bCanTakeAmmo && GetAttachParentActor() == nullptr && CurrentAmmo > 0;
}

FName AWeaponBase::GetName(AActor* const Interactor) const
{
	if (ABaseCharacter* const Player = Cast<ABaseCharacter>(Interactor))
	{
		AWeaponBase* EquippedWeapon = nullptr;
		if (HasWeaponEquipped(EquippedWeapon, Player))
		{
			return TEXT("Ammo");
		}
	}
	return WeaponData.Name;
}

bool AWeaponBase::HasWeaponEquipped(AWeaponBase*& OutWeapon, ABaseCharacter* Character) const
{
	if (!Character)
	{
		return false;
	}

	if (Character->TryGetWeaponInSocket(OutWeapon, ABaseCharacter::EquippedWeaponSocket) && OutWeapon->WeaponDataHandle.RowName == WeaponDataHandle.RowName)
	{
		return true;
	}
	else if (Character->TryGetWeaponInSocket(OutWeapon, ABaseCharacter::PrimaryWeaponSocket) && OutWeapon->WeaponDataHandle.RowName == WeaponDataHandle.RowName)
	{
		return true;
	}
	else if (Character->TryGetWeaponInSocket(OutWeapon, ABaseCharacter::SecondaryWeaponSocket) && OutWeapon->WeaponDataHandle.RowName == WeaponDataHandle.RowName)
	{
		return true;
	}

	OutWeapon = nullptr;
	return false;
}

const FName AWeaponBase::MuzzleSocket = "MUZZLE_SLOT";
const FName AWeaponBase::LeftHandSocket = "LEFT_HAND_SLOT";

AWeaponBase::FAmmoData& AWeaponBase::FAmmoData::operator=(const uint8 NewValue)
{
	Value(NewValue);
	return *this;
}

AWeaponBase::FAmmoData& AWeaponBase::FAmmoData::operator+=(const uint8 NewValue)
{
	return *this = _Value + NewValue;
};

AWeaponBase::FAmmoData& AWeaponBase::FAmmoData::operator-=(const uint8 NewValue)
{
	return *this = _Value - NewValue;
};

AWeaponBase::FAmmoData& AWeaponBase::FAmmoData::operator++()
{
	return *this += 1;
};

AWeaponBase::FAmmoData& AWeaponBase::FAmmoData::operator--()
{
	return *this -= 1;
};
