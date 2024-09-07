// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/MBTTask_FIndPusher.h"
#include "NpcManager.h"

UMBTTask_FIndPusher::UMBTTask_FIndPusher()
{
	NodeName = "Find & Assign Pusher";
}

EBTNodeResult::Type UMBTTask_FIndPusher::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ANpcManager* const NpcManager = Cast<ANpcManager>(OwnerComp.GetOwner());
	check(NpcManager);

	NpcManager->FindBestPusher();
	return EBTNodeResult::Succeeded;
}
