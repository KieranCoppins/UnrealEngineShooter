// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_GetNextLocationInPath.generated.h"

struct FBTGetNextLocationInPathMemory
{
	uint8 CurrentPathIndex = 0;
	bool  bIsForward = true;
};

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTTask_GetNextLocationInPath : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_GetNextLocationInPath();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual uint16				GetInstanceMemorySize() const override { return sizeof(FBTGetNextLocationInPathMemory); }
	virtual void				InitializeMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryInit::Type InitType) const override;
	virtual void				CleanupMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryClear::Type CleanupMode) const override;

protected:
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector LocationSaveKey;
};
