// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_Crouch.h"
#include "AIController.h"
#include "BaseCharacter.h"

UBTTask_Crouch::UBTTask_Crouch()
{
	NodeName = TEXT("Crouch");
}

EBTNodeResult::Type UBTTask_Crouch::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AAIController* const OwnerController = OwnerComp.GetAIOwner())
	{
		if (ABaseCharacter* const BaseCharacter = Cast<ABaseCharacter>(OwnerController->GetPawn()))
		{
			BaseCharacter->Crouch();
			return EBTNodeResult::Succeeded;
		}
	}

	return EBTNodeResult::Failed;
}
