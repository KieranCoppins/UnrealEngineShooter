// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/BTDecorator_PerceptionHasSight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISense_Sight.h"
#include "AIController.h"
#include "GameFramework/Character.h"

UBTDecorator_PerceptionHasSight::UBTDecorator_PerceptionHasSight()
{
	NodeName = TEXT("Perception has Line of Sight");
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_PerceptionHasSight, BlackboardKey), AActor::StaticClass());
}

bool UBTDecorator_PerceptionHasSight::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	check(OwnerComp.GetAIOwner());
	check(OwnerComp.GetBlackboardComponent());

	const UAIPerceptionComponent* const PerceptionComponent = OwnerComp.GetAIOwner()->GetPerceptionComponent();
	if (ensureAlways(PerceptionComponent))
	{
		const AActor* Target = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(BlackboardKey.SelectedKeyName));
		if (ensureAlways(Target))
		{
			const FActorPerceptionInfo* Info = PerceptionComponent->GetActorInfo(*Target);
			if (Info && Info->HasKnownStimulusOfSense(UAISense_Sight::GetSenseID<UAISense_Sight>()))
			{
				const ACharacter* const OwnerActor = Cast<ACharacter>(OwnerComp.GetAIOwner()->GetPawn());
				FHitResult				HitResult;
				FCollisionQueryParams	CollisionParams = FCollisionQueryParams::DefaultQueryParam;
				CollisionParams.AddIgnoredActor(OwnerComp.GetAIOwner()->GetPawn());

				FVector OwnerLocation = OwnerActor->GetActorLocation();
				OwnerLocation.Z += OwnerActor->GetDefaultHalfHeight() / 2.f;
				if (GetWorld()->LineTraceSingleByChannel(HitResult, OwnerLocation, Info->GetLastStimulusLocation(), ECC_Visibility, CollisionParams))
				{
					if (HitResult.GetActor() == Target)
					{
						return true;
					}
				}
				else
				{
					return true;
				}
			}
		}
	}

	return false;
}

FString UBTDecorator_PerceptionHasSight::GetStaticDescription() const
{
	return FString::Printf(TEXT("If the AI Controller's perception component's\nsight config %s line of sight to %s"), IsInversed() ? TEXT("has no") : TEXT("has"), *BlackboardKey.SelectedKeyName.ToString());
}

void UBTDecorator_PerceptionHasSight::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (CalculateRawConditionValue(OwnerComp, NodeMemory) == IsInversed())
	{
		OwnerComp.RequestExecution(this);
	}
}
