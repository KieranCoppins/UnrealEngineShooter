// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_RequestRole.h"
#include "NpcManager.h"
#include "BaseNpcController.h"

UBTTask_RequestRole::UBTTask_RequestRole()
{
	NodeName = TEXT("Request Role");
}

EBTNodeResult::Type UBTTask_RequestRole::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	check(OwnerComp.GetOwner());
	check(Cast<ABaseNpcController>(OwnerComp.GetOwner()));
	check(ANpcManager::GetInstance());

	ANpcManager::GetInstance()->RequestRole(*Cast<ABaseNpcController>(OwnerComp.GetOwner()), Role, bForceSuccess);

	return EBTNodeResult::Succeeded;
}

FString UBTTask_RequestRole::GetStaticDescription() const
{
	FString RoleString = "None";
	switch (Role)
	{
		case ENpcRole::Pusher:
			RoleString = "Pusher";
			break;
		case ENpcRole::Flanker:
			RoleString = "Flanker";
			break;
		case ENpcRole::Shooter:
			RoleString = "Shooter";
			break;
	}
	return FString::Printf(TEXT("Request %s Role"), *RoleString);
}
