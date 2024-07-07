// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTGetRandomLocation.generated.h"

UCLASS()
class NPCMODULE_API UBTGetRandomLocation : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTGetRandomLocation();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector TargetLocationKey;

	UPROPERTY(EditAnywhere)
	float Radius = 1000;
};
