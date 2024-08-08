// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/BTDecorator_WeaponAmmo.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "WeaponBase.h"

UBTDecorator_WeaponAmmo::UBTDecorator_WeaponAmmo()
{
	NodeName = TEXT("Weapon Ammo");
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_WeaponAmmo, BlackboardKey), AWeaponBase::StaticClass());
}

bool UBTDecorator_WeaponAmmo::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	check(OwnerComp.GetBlackboardComponent());

	if (const AWeaponBase* const Weapon = Cast<AWeaponBase>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(BlackboardKey.SelectedKeyName)))
	{
		return Weapon->GetCurrentAmmo() >= AmmoThreshold;
	}

	return false;
}

FString UBTDecorator_WeaponAmmo::GetStaticDescription() const
{
	FString Op = IsInversed() ? TEXT("<") : TEXT(">=");
	return FString::Printf(TEXT("%s Ammo %s %d"), *BlackboardKey.SelectedKeyName.ToString(), *Op, AmmoThreshold);
}
