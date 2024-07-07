// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/BTGetRandomLocation.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTGetRandomLocation::UBTGetRandomLocation()
{
	NodeName = TEXT("Get Random Location");
}

EBTNodeResult::Type UBTGetRandomLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (UNavigationSystemV1* const NavSystem = UNavigationSystemV1::GetCurrent(GetWorld()))
	{
		if (AActor* const OwnerActor = OwnerComp.GetOwner())
		{
			FNavLocation RandomLocation;
			if (NavSystem->GetRandomPointInNavigableRadius(OwnerActor->GetActorLocation(), Radius, RandomLocation))
			{
				OwnerComp.GetBlackboardComponent()->SetValueAsVector(TargetLocationKey.SelectedKeyName, RandomLocation.Location);
				return EBTNodeResult::Succeeded;
			}
		}
	}
	return EBTNodeResult::Failed;
}
