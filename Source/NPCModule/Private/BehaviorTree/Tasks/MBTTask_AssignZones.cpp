// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/MBTTask_AssignZones.h"
#include "NpcManager.h"

UMBTTask_AssignZones::UMBTTask_AssignZones()
{
	NodeName = "Assign Zones";
}

EBTNodeResult::Type UMBTTask_AssignZones::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ANpcManager* const NpcManager = Cast<ANpcManager>(OwnerComp.GetOwner());
	check(NpcManager);

	EBTNodeResult::Type Result = EBTNodeResult::Failed;

	TArray<ABaseNpcController*> Controllers = NpcManager->GetUnassignedNpcs();
	if (Controllers.Num() > 0)
	{
		Result = EBTNodeResult::Succeeded;
	}

	for (ABaseNpcController* Controller : Controllers)
	{
		check(Controller);

		if (ANavZone* Zone = NpcManager->GetZoneForNpc(*Controller))
		{
			NpcManager->RequestZone(*Zone, *Controller);
		}
		else
		{
			Result = EBTNodeResult::Failed;
		}
	}

	return Result;
}
