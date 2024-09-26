// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_ThrowGrenade.h"
#include "BaseNpcController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"

UBTTask_ThrowGrenade::UBTTask_ThrowGrenade()
{
	NodeName = TEXT("Throw Grenade");

	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_ThrowGrenade, BlackboardKey), AActor::StaticClass());
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_ThrowGrenade, BlackboardKey));
}

EBTNodeResult::Type UBTTask_ThrowGrenade::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ABaseNpcController* const	NpcController = Cast<ABaseNpcController>(OwnerComp.GetAIOwner());
	UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent();
	check(NpcController);
	check(BlackboardComponent);
	check(NpcController->GetPawn());

	FVector Location;
	if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
	{
		Location = BlackboardComponent->GetValueAsVector(BlackboardKey.SelectedKeyName);
	}
	else if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Object::StaticClass())
	{
		if (AActor* const LocationActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
		{
			Location = LocationActor->GetActorLocation();
		}
		else
		{
			return EBTNodeResult::Failed;
		}
	}
	else
	{
		return EBTNodeResult::Failed;
	}

	// Throw the grenade a touch further than the target location to account for any cover the target might be behind
	const FVector Direction = (Location - NpcController->GetPawn()->GetActorLocation()).GetSafeNormal();
	Location += Direction * 120.0f;

	if (NpcController->ThrowGrenade(Location))
	{
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}
