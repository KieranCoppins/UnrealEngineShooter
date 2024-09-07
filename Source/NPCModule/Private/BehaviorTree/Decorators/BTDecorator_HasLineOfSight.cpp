// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/BTDecorator_HasLineOfSight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "AIController.h"
#include "GameFramework/Character.h"

UBTDecorator_HasLineOfSight::UBTDecorator_HasLineOfSight()
{
	INIT_DECORATOR_NODE_NOTIFY_FLAGS();

	NodeName = TEXT("Line Of Sight");
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_HasLineOfSight, BlackboardKey), AActor::StaticClass());
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_HasLineOfSight, BlackboardKey));
}

bool UBTDecorator_HasLineOfSight::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	return HasLineOfSight(OwnerComp);
}

FString UBTDecorator_HasLineOfSight::GetStaticDescription() const
{
	return FString::Printf(TEXT("%s line of sight to %s"), IsInversed() ? TEXT("Does not have") : TEXT("Has"), *BlackboardKey.SelectedKeyName.ToString());
}

void UBTDecorator_HasLineOfSight::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (bAbortOnLoSChange && HasLineOfSight(OwnerComp) == IsInversed())
	{
		OwnerComp.RequestExecution(this);
	}
}

bool UBTDecorator_HasLineOfSight::HasLineOfSight(UBehaviorTreeComponent& OwnerComp) const
{
	check(OwnerComp.GetAIOwner());

	const UBlackboardComponent* const BlackboardComp = OwnerComp.GetBlackboardComponent();
	const ACharacter* const			  OwnerActor = Cast<ACharacter>(OwnerComp.GetAIOwner()->GetPawn());

	if (ensureAlways(BlackboardComp) && ensureAlways(OwnerActor))
	{
		FVector		  TargetLocation = FVector::ZeroVector;
		const AActor* TargetActor = nullptr;
		if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
		{
			TargetLocation = BlackboardComp->GetValueAsVector(BlackboardKey.SelectedKeyName);
		}
		else if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Object::StaticClass())
		{
			TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(BlackboardKey.SelectedKeyName));
			if (ensureAlways(TargetActor))
			{
				FRotator Rotation;
				TargetActor->GetActorEyesViewPoint(TargetLocation, Rotation);
			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}

		FHitResult			  HitResult;
		FCollisionQueryParams CollisionParams = FCollisionQueryParams::DefaultQueryParam;
		CollisionParams.AddIgnoredActor(OwnerActor);

		FVector OwnerLocation = OwnerActor->GetActorLocation();
		OwnerLocation.Z += OwnerActor->GetDefaultHalfHeight() / 2.f;

		if (GetWorld()->LineTraceSingleByChannel(HitResult, OwnerLocation, TargetLocation, ECC_Visibility, CollisionParams))
		{
			// If we hit the actor then we should count that as having line of sight
			if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Object::StaticClass() && HitResult.GetActor() == TargetActor)
			{
				if (HitResult.GetActor() == TargetActor)
				{
					return true;
				}
			}
			return false;
		}
		return true;
	}
	return false;
}
