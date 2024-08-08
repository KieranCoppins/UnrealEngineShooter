// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_RequestZone.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTTask_RequestZone : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_RequestZone();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector ZoneBlackboardKey;
};
