// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_Uncrouch.h"
#include "AIController.h"
#include "BaseCharacter.h"

UBTTask_Uncrouch::UBTTask_Uncrouch()
{
	NodeName = TEXT("Uncrouch");
}

EBTNodeResult::Type UBTTask_Uncrouch::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AAIController* const OwnerController = OwnerComp.GetAIOwner())
	{
		if (ABaseCharacter* const BaseCharacter = Cast<ABaseCharacter>(OwnerController->GetPawn()))
		{
			BaseCharacter->UnCrouch();
			return EBTNodeResult::Succeeded;
		}
	}

	return EBTNodeResult::Failed;
}
