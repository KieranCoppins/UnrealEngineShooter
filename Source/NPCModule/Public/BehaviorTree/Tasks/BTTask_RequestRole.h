// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"

#include "NpcRole.h"

#include "BTTask_RequestRole.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTTask_RequestRole : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_RequestRole();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual FString				GetStaticDescription() const override;

private:
	UPROPERTY(EditAnywhere)
	ENpcRole Role;

	UPROPERTY(EditAnywhere)
	bool bForceSuccess = false;
};
