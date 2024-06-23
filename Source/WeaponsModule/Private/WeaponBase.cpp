#include "WeaponBase.h"
#include "Engine/DamageEvents.h"
#include "CollisionChannels.h"

AWeaponBase::AWeaponBase()
{
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	Mesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
	Mesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
}

void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();

	if (WeaponDataTable)
	{
		if (const FWeaponData* const Data = WeaponDataTable->FindRow<FWeaponData>(WeaponName, TEXT("")))
		{
			WeaponData = *Data;
			Mesh->SetSkeletalMesh(WeaponData.Mesh);
			CurrentAmmo = WeaponData.ClipSize;
		}
	}
}

void AWeaponBase::Fire(const FVector TargetLocation)
{
	if (CurrentAmmo > 0)
	{
		--CurrentAmmo;

		DrawDebugLine(GetWorld(), GetMuzzleLocation(), TargetLocation, FColor::Magenta, false, 10.f);

		FCollisionQueryParams Params = FCollisionQueryParams::DefaultQueryParam;
		Params.AddIgnoredActor(this);
		Params.AddIgnoredActor(GetAttachParentActor());

		FHitResult Hit;
		if (GetWorld()->LineTraceSingleByChannel(
			Hit, 
			GetMuzzleLocation(), 
			TargetLocation, 
			ECC_Bullet,
			Params))
		{
			DrawDebugBox(GetWorld(), Hit.ImpactPoint, FVector(5.f), FColor::Red, false, 10.f);

			if (AActor* const HitActor = Hit.GetActor())
			{
				UE_LOG(LogTemp, Display, TEXT("HitActor: %s"), *HitActor->GetName());

				FVector Dir = (Hit.ImpactPoint - GetMuzzleLocation()).GetSafeNormal();

				// Using Unreal's built-in damage system
				FPointDamageEvent DamageEvent(WeaponData.Damage, Hit, -Dir, UDamageType::StaticClass());
				HitActor->TakeDamage(WeaponData.Damage, DamageEvent, GetInstigatorController(), this);
			}
		}	
	}
}

FVector AWeaponBase::GetMuzzleLocation() const
{
	return GetMesh()->GetSocketLocation(MuzzleSocket);
}

const FName AWeaponBase::MuzzleSocket = "MUZZLE_SLOT";
