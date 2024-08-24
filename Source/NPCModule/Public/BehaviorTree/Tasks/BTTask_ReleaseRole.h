// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"

#include "NpcRole.h"

#include "BTTask_ReleaseRole.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTTask_ReleaseRole : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_ReleaseRole();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual FString				GetStaticDescription() const override;

private:
	UPROPERTY(EditAnywhere)
	ENpcRole Role;
};
