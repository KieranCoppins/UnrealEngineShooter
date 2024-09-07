// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "MBTTask_FIndPusher.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UMBTTask_FIndPusher : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UMBTTask_FIndPusher();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
