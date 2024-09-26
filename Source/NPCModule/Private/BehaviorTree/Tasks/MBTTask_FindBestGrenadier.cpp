// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/MBTTask_FindBestGrenadier.h"
#include "NpcManager.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"

UMBTTask_FindBestGrenadier::UMBTTask_FindBestGrenadier()
{
	NodeName = TEXT("Find Best Grenadier");

	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UMBTTask_FindBestGrenadier, BlackboardKey), AActor::StaticClass());
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UMBTTask_FindBestGrenadier, BlackboardKey));
}

EBTNodeResult::Type UMBTTask_FindBestGrenadier::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ANpcManager* const			NpcManager = Cast<ANpcManager>(OwnerComp.GetOwner());
	UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent();
	check(NpcManager);
	check(BlackboardComponent);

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

	NpcManager->FindBestGrenadier(Location);
	return EBTNodeResult::Succeeded;
}
