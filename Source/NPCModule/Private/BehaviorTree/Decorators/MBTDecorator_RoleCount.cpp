// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/MBTDecorator_RoleCount.h"
#include "NpcManager.h"

UMBTDecorator_RoleCount::UMBTDecorator_RoleCount()
{
	NodeName = TEXT("Role Count");
}

bool UMBTDecorator_RoleCount::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	const ANpcManager* const NpcManager = Cast<ANpcManager>(OwnerComp.GetOwner());
	check(NpcManager);

	return NpcManager->RoleInLimits(Role);
}

FString UMBTDecorator_RoleCount::GetStaticDescription() const
{
	return FString::Printf(TEXT("Check if the %s role is %s in its limits"), *UEnum::GetValueAsString(Role), IsInversed() ? TEXT("not") : TEXT(""));
}
