// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_ShootAt.h"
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
	ABaseNpcController* const	NpcController = Cast<ABaseNpcController>(OwnerComp.GetAIOwner());
	UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent();

	if (ensureAlways(NpcController) && ensureAlways(BlackboardComponent))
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
				if (ACharacter* const Character = Cast<ACharacter>(LocationActor))
				{
					// We should target center mass of the character skeleton, on metahumans this is spine_05 bone
					check(Character->GetMesh());
					Location = Character->GetMesh()->GetBoneLocation(TEXT("spine_05"));
				}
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
	return EBTNodeResult::Failed;
}
