// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/MBTTask_FindBestFlanker.h"
#include "NpcManager.h"

UMBTTask_FindBestFlanker::UMBTTask_FindBestFlanker()
{
	NodeName = "Find & Assign Flanker";
}

EBTNodeResult::Type UMBTTask_FindBestFlanker::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ANpcManager* const NpcManager = Cast<ANpcManager>(OwnerComp.GetOwner());
	check(NpcManager);

	NpcManager->FindBestFlanker();
	return EBTNodeResult::Succeeded;
}
