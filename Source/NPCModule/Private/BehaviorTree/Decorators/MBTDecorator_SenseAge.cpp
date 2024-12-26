// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/MBTDecorator_SenseAge.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISense_Sight.h"
#include "SharedStimulus.h"

UMBTDecorator_SenseAge::UMBTDecorator_SenseAge()
{
	NodeName = TEXT("Sense Age");
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UMBTDecorator_SenseAge, BlackboardKey), USharedStimulusContainer::StaticClass());
	StimulusActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UMBTDecorator_SenseAge, StimulusActorKey), AActor::StaticClass());
}

bool UMBTDecorator_SenseAge::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	check(OwnerComp.GetBlackboardComponent());

	if (USharedStimulusContainer* Container = Cast<USharedStimulusContainer>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(BlackboardKey.SelectedKeyName)))
	{
		if (const FSharedStimulus* Stimulus = Container->GetStimulus(Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(StimulusActorKey.SelectedKeyName))))
		{
			const float Age = Stimulus->GetAge();
			return (MinAge < 0.0f || Age >= MinAge) && (MaxAge < 0.0f || Age <= MaxAge);
		}
	}

	return false;
}

FString UMBTDecorator_SenseAge::GetStaticDescription() const
{
	return FString::Printf(TEXT("If %s stimuli age is %s >= %f and <= %f"), *StimulusActorKey.SelectedKeyName.ToString(), IsInversed() ? TEXT("not") : TEXT(""), MinAge, MaxAge);
}
