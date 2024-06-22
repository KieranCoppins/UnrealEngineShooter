#include "WeaponBase.h"

AWeaponBase::AWeaponBase()
{
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	Mesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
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
		}
	}
}
