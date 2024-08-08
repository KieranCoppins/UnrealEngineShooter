// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_GetNextLocationInPath.h"
#include "BaseCharacter.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/SplineComponent.h"

UBTTask_GetNextLocationInPath::UBTTask_GetNextLocationInPath()
{
	NodeName = TEXT("Get Next Location In Path");
}

EBTNodeResult::Type UBTTask_GetNextLocationInPath::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	FBTGetNextLocationInPathMemory* Memory = CastInstanceNodeMemory<FBTGetNextLocationInPathMemory>(NodeMemory);
	if (const AAIController* const OwningController = OwnerComp.GetAIOwner())
	{
		if (const ABaseCharacter* const PossessedCharacter = Cast<ABaseCharacter>(OwningController->GetPawn()))
		{
			if (UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent())
			{
				if (const USplineComponent* const AgentPath = PossessedCharacter->GetPathSpline())
				{
					FVector PathLocation = AgentPath->GetLocationAtSplinePoint(Memory->CurrentPathIndex, ESplineCoordinateSpace::World);
					BlackboardComponent->SetValueAsVector(LocationSaveKey.SelectedKeyName, PathLocation);
					if (AgentPath->IsClosedLoop())
					{
						Memory->CurrentPathIndex = (Memory->CurrentPathIndex + 1) % AgentPath->GetNumberOfSplinePoints();
					}
					else
					{
						if (Memory->bIsForward)
						{
							Memory->CurrentPathIndex++;
							if (Memory->CurrentPathIndex >= AgentPath->GetNumberOfSplinePoints())
							{
								Memory->CurrentPathIndex = AgentPath->GetNumberOfSplinePoints() - 1;
								Memory->bIsForward = false;
							}
						}
						else
						{
							Memory->CurrentPathIndex--;
							if (Memory->CurrentPathIndex <= 0)
							{
								Memory->CurrentPathIndex = 0;
								Memory->bIsForward = true;
							}
						}
					}
					return EBTNodeResult::Succeeded;
				}
			}
		}
	}
	return EBTNodeResult::Failed;
}

void UBTTask_GetNextLocationInPath::InitializeMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryInit::Type InitType) const
{
	InitializeNodeMemory<FBTGetNextLocationInPathMemory>(NodeMemory, InitType);
}

void UBTTask_GetNextLocationInPath::CleanupMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryClear::Type CleanupMode) const
{
	CleanupNodeMemory<FBTGetNextLocationInPathMemory>(NodeMemory, CleanupMode);
}
