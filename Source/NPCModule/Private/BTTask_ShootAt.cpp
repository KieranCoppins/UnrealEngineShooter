// Fill out your copyright notice in the Description page of Project Settings.

#include "BTTask_ShootAt.h"
#include "BaseNpcController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"

UBTTask_ShootAt::UBTTask_ShootAt()
{
	NodeName = TEXT("Shoot At");

	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_ShootAt, BlackboardKey), AActor::StaticClass());
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_ShootAt, BlackboardKey));
}

EBTNodeResult::Type UBTTask_ShootAt::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AAIController* const OwningController = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent())
		{
			if (ABaseNpcController* const NpcController = Cast<ABaseNpcController>(OwningController))
			{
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

				if (NpcController->ShootAt(Location))
				{
					return EBTNodeResult::Succeeded;
				}
			}
		}
	}
	return EBTNodeResult::Failed;
}
