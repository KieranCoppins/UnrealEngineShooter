// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_ThrowGrenade.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTTask_ThrowGrenade : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

	UBTTask_ThrowGrenade();

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
