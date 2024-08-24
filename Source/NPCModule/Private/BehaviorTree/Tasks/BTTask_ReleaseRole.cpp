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
	check(Cast<AAIController>(OwnerComp.GetOwner()));
	check(ANpcManager::GetInstance());

	ANpcManager::GetInstance()->ReleaseRole(*Cast<AAIController>(OwnerComp.GetOwner()), Role);

	return EBTNodeResult::Succeeded;
}

FString UBTTask_ReleaseRole::GetStaticDescription() const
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
	return FString::Printf(TEXT("Release %s Role"), *RoleString);
}
