// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_Uncrouch.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTTask_Uncrouch : public UBTTaskNode
{
	GENERATED_BODY()

	UBTTask_Uncrouch();

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
