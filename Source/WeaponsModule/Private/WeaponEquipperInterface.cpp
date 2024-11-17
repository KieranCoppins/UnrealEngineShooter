// Fill out your copyright notice in the Description page of Project Settings.

#include "WeaponEquipperInterface.h"

// Add default functionality here for any IWeaponEquipperInterface functions that are not pure virtual.

void IWeaponEquipperInterface::PickUpWeapon(AWeaponBase* const Weapon)
{
}

bool IWeaponEquipperInterface::HasWeaponEquipped(AWeaponBase*& OutWeapon, const AWeaponBase& Weapon) const
{
	return false;
}
