// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_RequestZone.h"
#include "NavZone.h"
#include "NpcManager.h"
#include "BaseNpcController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_RequestZone::UBTTask_RequestZone()
{
	NodeName = TEXT("Request Zone");
}

EBTNodeResult::Type UBTTask_RequestZone::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (ANpcManager* const Manager = ANpcManager::GetInstance())
	{
		if (ABaseNpcController* const OwningController = Cast<ABaseNpcController>(OwnerComp.GetAIOwner()))
		{
			if (UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent())
			{
				if (ANavZone* Zone = Manager->GetZoneForNpc(*OwningController))
				{
					if (Manager->RequestZone(*Zone, *OwningController))
					{
						BlackboardComponent->SetValueAsObject(ZoneBlackboardKey.SelectedKeyName, Zone);
						return EBTNodeResult::Succeeded;
					}
				}
			}
		}
	}

	return EBTNodeResult::Failed;
}
