// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Services/BTService_Sprint.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "AIController.h"
#include "BaseCharacter.h"

UBTService_Sprint::UBTService_Sprint()
{
	NodeName = TEXT("Sprint");
	bNotifyBecomeRelevant = true;
	bNotifyCeaseRelevant = true;
}

void UBTService_Sprint::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);
	if (AAIController* const OwnerController = OwnerComp.GetAIOwner())
	{
		if (ABaseCharacter* const BaseCharacter = Cast<ABaseCharacter>(OwnerController->GetPawn()))
		{
			BaseCharacter->Sprint(true);
		}
	}
}

void UBTService_Sprint::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnCeaseRelevant(OwnerComp, NodeMemory);
	if (AAIController* const OwnerController = OwnerComp.GetAIOwner())
	{
		if (ABaseCharacter* const BaseCharacter = Cast<ABaseCharacter>(OwnerController->GetPawn()))
		{
			BaseCharacter->Sprint(false);
		}
	}
}
