// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/BTDecorator_HasAssignedZone.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTDecorator_HasAssignedZone::UBTDecorator_HasAssignedZone()
{
	NodeName = TEXT("Has Assigned Zone");
}

bool UBTDecorator_HasAssignedZone::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	if (UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent())
	{
		return BlackboardComponent->GetValueAsObject(AssignedZoneBlackboardKey.SelectedKeyName) != nullptr;
	}

	return false;
}
