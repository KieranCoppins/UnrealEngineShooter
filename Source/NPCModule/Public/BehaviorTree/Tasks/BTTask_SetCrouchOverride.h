// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "CrouchState.h"
#include "BTTask_SetCrouchOverride.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTTask_SetCrouchOverride : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_SetCrouchOverride();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere)
	ECrouchState CrouchState;
};
