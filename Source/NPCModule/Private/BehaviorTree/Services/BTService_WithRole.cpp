// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Services/BTService_WithRole.h"
#include "NpcManager.h"
#include "AIController.h"

UBTService_WithRole::UBTService_WithRole()
{
	INIT_SERVICE_NODE_NOTIFY_FLAGS();
	NodeName = TEXT("With Role");
}

void UBTService_WithRole::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);

	check(OwnerComp.GetOwner());
	check(Cast<ABaseNpcController>(OwnerComp.GetOwner()));
	check(ANpcManager::GetInstance());

	ANpcManager::GetInstance()->RequestRole(*Cast<ABaseNpcController>(OwnerComp.GetOwner()), Role, bForceSuccess);
}

void UBTService_WithRole::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnCeaseRelevant(OwnerComp, NodeMemory);

	check(OwnerComp.GetOwner());
	check(Cast<ABaseNpcController>(OwnerComp.GetOwner()));
	check(ANpcManager::GetInstance());

	ANpcManager::GetInstance()->ReleaseRole(*Cast<ABaseNpcController>(OwnerComp.GetOwner()), Role);
}

FString UBTService_WithRole::GetStaticDescription() const
{
	return FString::Printf(TEXT("Requests and releases %s Role whilst the tree is active"), *UEnum::GetValueAsString(Role));
}
