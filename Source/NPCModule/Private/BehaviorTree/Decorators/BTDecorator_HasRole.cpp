// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/BTDecorator_HasRole.h"
#include "NpcManager.h"
#include "AIController.h"

UBTDecorator_HasRole::UBTDecorator_HasRole()
{
	INIT_DECORATOR_NODE_NOTIFY_FLAGS();
	NodeName = TEXT("Has Role");
}

bool UBTDecorator_HasRole::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	return HasRole(OwnerComp);
}

FString UBTDecorator_HasRole::GetStaticDescription() const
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
	return FString::Printf(TEXT("Has %s Role"), *RoleString);
}

void UBTDecorator_HasRole::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (HasRole(OwnerComp) == IsInversed())
	{
		OwnerComp.RequestExecution(this);
	}
}

bool UBTDecorator_HasRole::HasRole(UBehaviorTreeComponent& OwnerComp) const
{
	check(OwnerComp.GetOwner());
	check(Cast<AAIController>(OwnerComp.GetOwner()));
	check(ANpcManager::GetInstance());

	return ANpcManager::GetInstance()->NpcHasRole(*Cast<AAIController>(OwnerComp.GetOwner()), Role);
}
