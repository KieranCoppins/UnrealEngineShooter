// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_SetCrouchOverride.h"
#include "BaseNpcController.h"

UBTTask_SetCrouchOverride::UBTTask_SetCrouchOverride()
{
	NodeName = TEXT("Set Crouch Override");
}

EBTNodeResult::Type UBTTask_SetCrouchOverride::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (ABaseNpcController* const NpcController = Cast<ABaseNpcController>(OwnerComp.GetAIOwner()))
	{
		NpcController->SetCrouchOverride(CrouchState);
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}
