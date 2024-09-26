// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_ReleaseRole.h"
#include "NpcManager.h"
#include "AIController.h"

UBTTask_ReleaseRole::UBTTask_ReleaseRole()
{
	NodeName = TEXT("Release Role");
}

EBTNodeResult::Type UBTTask_ReleaseRole::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	check(OwnerComp.GetOwner());
	check(Cast<ABaseNpcController>(OwnerComp.GetOwner()));
	check(ANpcManager::GetInstance());

	ANpcManager::GetInstance()->ReleaseRole(*Cast<ABaseNpcController>(OwnerComp.GetOwner()), Role);

	return EBTNodeResult::Succeeded;
}

FString UBTTask_ReleaseRole::GetStaticDescription() const
{
	return FString::Printf(TEXT("Release %s Role"), *UEnum::GetValueAsString(Role));
}
