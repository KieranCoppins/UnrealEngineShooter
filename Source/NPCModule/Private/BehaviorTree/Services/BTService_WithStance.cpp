// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Services/BTService_WithStance.h"
#include "BaseNpcController.h"

UBTService_WithStance::UBTService_WithStance()
{
	INIT_SERVICE_NODE_NOTIFY_FLAGS();
	NodeName = TEXT("With Stance");
}

void UBTService_WithStance::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);
	check(Cast<ABaseNpcController>(OwnerComp.GetAIOwner()));
	Cast<ABaseNpcController>(OwnerComp.GetAIOwner())->SetCrouchOverride(CrouchState);
}

void UBTService_WithStance::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnCeaseRelevant(OwnerComp, NodeMemory);
	check(Cast<ABaseNpcController>(OwnerComp.GetAIOwner()));
	Cast<ABaseNpcController>(OwnerComp.GetAIOwner())->SetCrouchOverride(ECrouchState::None);
}

FString UBTService_WithStance::GetStaticDescription() const
{
	return FString::Printf(TEXT("Sets the crouch override to %s, sets to none on cease relevant"), *UEnum::GetValueAsString(CrouchState));
}
