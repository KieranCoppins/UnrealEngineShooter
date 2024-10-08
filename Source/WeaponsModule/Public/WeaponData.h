#pragma once

#include "CoreMinimal.h"
#include "WeaponFlags.h"
#include "WeaponSlot.h"

#include "WeaponData.generated.h"

USTRUCT(BlueprintType)
struct WEAPONSMODULE_API FWeaponData : public FTableRowBase
{
	GENERATED_BODY()

public:
	////////////////////////////////////////////////////////////////////////////
	// Meta data

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Meta")
	FName Name = NAME_None;

	////////////////////////////////////////////////////////////////////////////
	// Stats

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats")
	float Damage = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats")
	float RateOfFire = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats")
	float Range = 10000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats")
	float ReloadTime = 1.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats", meta = (Bitmask, BitmaskEnum = "/Script/WeaponsModule.EWeaponFlags"))
	uint8 Flags = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats")
	EWeaponSlot Slot = EWeaponSlot::PRIMARY;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats")
	int BurstCount = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats | Ammo")
	uint8 ClipSize = 10;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats | Ammo")
	uint8 MaxAmmo = 100;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats | Recoil")
	float BulletRecoil = 1.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats | Recoil")
	float MaxSpread = 10.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats | Recoil")
	float RecoveryRate = 1.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Stats | Recoil")
	float Kick = .5f;

	////////////////////////////////////////////////////////////////////////////
	// Visuals

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Visuals")
	USkeletalMesh* Mesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Visuals")
	TSubclassOf<UAnimInstance> AnimBlueprint;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Visuals")
	TSubclassOf<UAnimInstance> GunAnimBlueprint;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Visuals")
	UAnimMontage* FireMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Visuals")
	UAnimMontage* ReloadMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Visuals")
	UAnimMontage* EquipMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Visuals")
	UAnimMontage* GunFireMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Visuals")
	UAnimMontage* GunReloadMontage;

	////////////////////////////////////////////////////////////////////////////
	// Physics

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Physics")
	UPhysicsAsset* NormalPhysicsAsset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Physics")
	UPhysicsAsset* EquippedPhysicsAsset;

	////////////////////////////////////////////////////////////////////////////
	// UI

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | UI")
	TSubclassOf<class UUserWidget> AimingReticle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | UI")
	UTexture2D* BulletIcon;

	////////////////////////////////////////////////////////////////////////////
	// Input

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon | Input")
	UForceFeedbackEffect* ShootFeedback;
};