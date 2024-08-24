// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_Aim.h"
#include "BaseNpcController.h"

UBTTask_Aim::UBTTask_Aim()
{
	NodeName = TEXT("Aim");
}

EBTNodeResult::Type UBTTask_Aim::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (ABaseNpcController* const NpcController = Cast<ABaseNpcController>(OwnerComp.GetAIOwner()))
	{
		NpcController->Aim(bAim);
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}

FString UBTTask_Aim::GetStaticDescription() const
{
	return bAim ? TEXT("Aim") : TEXT("Unaim");
}
