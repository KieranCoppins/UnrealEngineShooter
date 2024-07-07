// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_HasAssignedZone.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTDecorator_HasAssignedZone : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTDecorator_HasAssignedZone();

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;

	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector AssignedZoneBlackboardKey;
};
