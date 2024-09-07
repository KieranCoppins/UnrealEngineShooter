// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "MBTDecorator_AliveCount.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UMBTDecorator_AliveCount : public UBTDecorator
{
	GENERATED_BODY()

public:
	UMBTDecorator_AliveCount();

	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;

	UPROPERTY(EditAnywhere)
	/** The minimum amount of NPCs that should be alive. Values less than 0 means no limit */
	int32 MinCount = 0;
	UPROPERTY(EditAnywhere)
	/** The maximum amount of NPCs that should be alive. Values less than 0 means no limit */
	int32 MaxCount = 0;
};
