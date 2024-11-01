// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "MBTTask_AssignZones.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UMBTTask_AssignZones : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UMBTTask_AssignZones();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
