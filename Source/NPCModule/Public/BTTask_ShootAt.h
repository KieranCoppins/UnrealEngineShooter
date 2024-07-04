// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_ShootAt.generated.h"

/**
 * Shoots once at the target location
 */
UCLASS()
class NPCMODULE_API UBTTask_ShootAt : public UBTTaskNode
{
	GENERATED_BODY()

	UBTTask_ShootAt();

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector LocationKey;
};
