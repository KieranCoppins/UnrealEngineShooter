// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Services/BTService_Aim.h"
#include "BaseNpcController.h"

UBTService_Aim::UBTService_Aim()
{
	INIT_SERVICE_NODE_NOTIFY_FLAGS();
	NodeName = TEXT("Aim");
}

void UBTService_Aim::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);
	check(Cast<ABaseNpcController>(OwnerComp.GetAIOwner()));
	Cast<ABaseNpcController>(OwnerComp.GetAIOwner())->Aim(true);
}

void UBTService_Aim::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnCeaseRelevant(OwnerComp, NodeMemory);
	check(Cast<ABaseNpcController>(OwnerComp.GetAIOwner()));
	Cast<ABaseNpcController>(OwnerComp.GetAIOwner())->Aim(false);
}

FString UBTService_Aim::GetStaticDescription() const
{
	return FString(TEXT("Whilst relevant, makes the AI aim."));
}
