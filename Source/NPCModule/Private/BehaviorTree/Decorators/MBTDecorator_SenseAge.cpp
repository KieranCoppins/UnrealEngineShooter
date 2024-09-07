// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/MBTDecorator_SenseAge.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISense_Sight.h"

UMBTDecorator_SenseAge::UMBTDecorator_SenseAge()
{
	NodeName = TEXT("Sight Sense Age");
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UMBTDecorator_SenseAge, BlackboardKey), AActor::StaticClass());
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UMBTDecorator_SenseAge, LastPerceptionComponentSensedKey), UAIPerceptionComponent::StaticClass());
}

bool UMBTDecorator_SenseAge::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AActor* const TargetActor = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(BlackboardKey.SelectedKeyName));
	if (TargetActor)
	{
		UAIPerceptionComponent* const PerceptionComponent = Cast<UAIPerceptionComponent>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(LastPerceptionComponentSensedKey.SelectedKeyName));
		if (PerceptionComponent)
		{
			const FActorPerceptionInfo* Info = PerceptionComponent->GetActorInfo(*TargetActor);
			FAISenseID					SightId = UAISense_Sight::GetSenseID<UAISense_Sight>();
			if (Info && Info->HasKnownStimulusOfSense(SightId))
			{
				const float Age = Info->LastSensedStimuli[SightId].GetAge();
				const bool	bMinPassed = MinAge < 0.0f || Age >= MinAge;
				const bool	bMaxPassed = MaxAge < 0.0f || Age <= MaxAge;
				return bMinPassed && bMaxPassed;
			}
		}
		else
		{
			UE_LOG(LogBehaviorTree, Warning, TEXT("Sight Sense Age decorator wants to use perception component from blackboard key %s, but blackboard value is not an AIPerceptionComponent"), *LastPerceptionComponentSensedKey.SelectedKeyName.ToString());
		}
	}
	return false;
}

FString UMBTDecorator_SenseAge::GetStaticDescription() const
{
	return FString::Printf(TEXT("If the sight sense age for target actor %s is %s >= %f and <= %f"), *BlackboardKey.SelectedKeyName.ToString(), IsInversed() ? TEXT("not") : TEXT(""), MinAge, MaxAge);
}
