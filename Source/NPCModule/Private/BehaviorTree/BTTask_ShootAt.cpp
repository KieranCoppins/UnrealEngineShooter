// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/BTTask_ShootAt.h"
#include "BaseNpcController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "Accuracy/NpcAccuracyComponent.h"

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
				if (const UNpcAccuracyComponent* const AccuracyComponent = NpcController->GetAccuracyComponent())
				{
					if (APawn* const PossessedPawn = NpcController->GetPawn())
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

						FVector2D RandomCirclePoint = FMath::RandPointInCircle(AccuracyComponent->GetAccuracy());
						FVector	  TargetDirection = (Location - PossessedPawn->GetActorLocation()).GetSafeNormal();

						// Transform RandomCirclePoint so that it's in the same plane as the target direction
						FVector TransformedPoint = FVector(TargetDirection.X * RandomCirclePoint.X, TargetDirection.Y * RandomCirclePoint.X, RandomCirclePoint.Y);
						TransformedPoint = TransformedPoint.RotateAngleAxis(90.f, FVector::UpVector);

						// Overshoot our shot by 50 units to account for character depth
						if (NpcController->ShootAt(Location + (TargetDirection * 50.f) + TransformedPoint))
						{
							return EBTNodeResult::Succeeded;
						}
					}
				}
			}
		}
	}
	return EBTNodeResult::Failed;
}
