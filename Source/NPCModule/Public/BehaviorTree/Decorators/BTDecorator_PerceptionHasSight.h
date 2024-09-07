// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"
#include "BTDecorator_PerceptionHasSight.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTDecorator_PerceptionHasSight : public UBTDecorator_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTDecorator_PerceptionHasSight();

	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;
	virtual void	TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
