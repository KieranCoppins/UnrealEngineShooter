// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_Sprint.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTService_Sprint : public UBTService
{
	GENERATED_BODY()

public:
	UBTService_Sprint();

	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
