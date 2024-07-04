// Fill out your copyright notice in the Description page of Project Settings.

#include "BTTask_ShootAt.h"
#include "BaseNpcController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_ShootAt::UBTTask_ShootAt()
{
	NodeName = TEXT("Shoot At");
}

EBTNodeResult::Type UBTTask_ShootAt::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AAIController* const OwningController = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent())
		{
			if (ABaseNpcController* const NpcController = Cast<ABaseNpcController>(OwningController))
			{
				if (NpcController->ShootAt(BlackboardComponent->GetValueAsVector(LocationKey.SelectedKeyName)))
				{
					return EBTNodeResult::Succeeded;
				}
			}
		}
	}
	return EBTNodeResult::Failed;
}
