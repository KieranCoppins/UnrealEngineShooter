// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WeaponBase.h"
#include "WeaponEquipperInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, NotBlueprintable)
class UWeaponEquipperInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 *
 */
class WEAPONSMODULE_API IWeaponEquipperInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	virtual void PickUpWeapon(AWeaponBase* const Weapon);

	/** Checks if the weapon provided is equipped, if it is, provides a reference to the weapon equipped. */
	virtual bool HasWeaponEquipped(AWeaponBase*& OutWeapon, const AWeaponBase& Weapon) const;
};
