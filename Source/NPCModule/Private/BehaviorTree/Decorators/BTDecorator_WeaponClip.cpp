// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/BTDecorator_WeaponClip.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "WeaponBase.h"

UBTDecorator_WeaponClip::UBTDecorator_WeaponClip()
{
	NodeName = TEXT("Weapon Clip");
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_WeaponClip, BlackboardKey), AWeaponBase::StaticClass());
}

bool UBTDecorator_WeaponClip::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	check(OwnerComp.GetBlackboardComponent());

	if (const AWeaponBase* const Weapon = Cast<AWeaponBase>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(BlackboardKey.SelectedKeyName)))
	{
		return Weapon->GetCurrentClip() >= ClipThreshold;
	}

	return false;
}

FString UBTDecorator_WeaponClip::GetStaticDescription() const
{
	FString Op = IsInversed() ? TEXT("<") : TEXT(">=");
	return FString::Printf(TEXT("%s Clip %s %d"), *BlackboardKey.SelectedKeyName.ToString(), *Op, ClipThreshold);
}
