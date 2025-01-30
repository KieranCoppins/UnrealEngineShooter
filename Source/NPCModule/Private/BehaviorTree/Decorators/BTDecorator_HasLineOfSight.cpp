// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/BTDecorator_HasLineOfSight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "SharedStimulus.h"
#include "BaseCharacter.h"

UBTDecorator_HasLineOfSight::UBTDecorator_HasLineOfSight()
{
	NodeName = TEXT("Line Of Sight");
	TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_HasLineOfSight, TargetKey), AActor::StaticClass());
	TargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_HasLineOfSight, TargetKey));

	StimulusContainerKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_HasLineOfSight, StimulusContainerKey), USharedStimulusContainer::StaticClass());
	StimulusTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_HasLineOfSight, StimulusTargetKey), AActor::StaticClass());
}

void UBTDecorator_HasLineOfSight::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	UBlackboardData* BBAsset = GetBlackboardAsset();
	if (BBAsset)
	{
		TargetKey.ResolveSelectedKey(*BBAsset);
		StimulusContainerKey.ResolveSelectedKey(*BBAsset);
		StimulusTargetKey.ResolveSelectedKey(*BBAsset);
	}
	else
	{
		UE_LOG(LogBehaviorTree, Warning, TEXT("Can't initialize %s due to missing blackboard data."), *GetName());
		TargetKey.InvalidateResolvedKey();
		StimulusContainerKey.InvalidateResolvedKey();
		StimulusTargetKey.InvalidateResolvedKey();
	}
}

bool UBTDecorator_HasLineOfSight::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	return HasLineOfSight(OwnerComp);
}

FString UBTDecorator_HasLineOfSight::GetStaticDescription() const
{
	return FString::Printf(
		TEXT("%s line of sight to %s%s%s"),
		IsInversed() ? TEXT("Does not have") : TEXT("Has"),
		bUseStimulusLocation ? *StimulusTargetKey.SelectedKeyName.ToString() : *TargetKey.SelectedKeyName.ToString(),
		bUseStimulusLocation ? TEXT(" stimulus.") : TEXT("."),
		bAbortOnLoSChange ? TEXT("\nAborts child execution if LoS changes.") : TEXT(""));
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
	const ABaseCharacter* const		  OwnerActor = Cast<ABaseCharacter>(OwnerComp.GetAIOwner()->GetPawn());

	if (ensureAlways(BlackboardComp) && ensureAlways(OwnerActor))
	{
		FVector		  TargetLocation = FVector::ZeroVector;
		const AActor* TargetActor = nullptr;
		if (bUseStimulusLocation)
		{
			if (USharedStimulusContainer* Container = Cast<USharedStimulusContainer>(BlackboardComp->GetValueAsObject(StimulusContainerKey.SelectedKeyName)))
			{
				if (const FSharedStimulus* Stimulus = Container->GetStimulus(Cast<AActor>(BlackboardComp->GetValueAsObject(StimulusTargetKey.SelectedKeyName))))
				{
					TargetLocation = Stimulus->GetLocation();
					TargetActor = Stimulus->GetStimulusActor();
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
		}
		else
		{
			if (TargetKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
			{
				TargetLocation = BlackboardComp->GetValueAsVector(TargetKey.SelectedKeyName);
			}
			else if (TargetKey.SelectedKeyType == UBlackboardKeyType_Object::StaticClass())
			{
				TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(TargetKey.SelectedKeyName));
				if (TargetActor)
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
		}

		FHitResult			  HitResult;
		FCollisionQueryParams CollisionParams = FCollisionQueryParams::DefaultQueryParam;
		CollisionParams.AddIgnoredActor(OwnerActor);

		FVector OwnerLocation = OwnerActor->GetAimLocation();

		// DrawDebugLine(GetWorld(), OwnerLocation, TargetLocation, FColor::Green, false, 1.f, 0, 1.f);

		if (GetWorld()->LineTraceSingleByChannel(HitResult, OwnerLocation, TargetLocation, ECC_Visibility, CollisionParams))
		{
			// If we hit the actor then we should count that as having line of sight
			return HitResult.GetActor() == TargetActor;
		}
		return true;
	}
	return false;
}
