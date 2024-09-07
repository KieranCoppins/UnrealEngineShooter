// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"
#include "BTDecorator_HasLineOfSight.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTDecorator_HasLineOfSight : public UBTDecorator_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTDecorator_HasLineOfSight();

	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;
	virtual void	TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, Category = FlowControl)
	bool bAbortOnLoSChange = true;

private:
	bool HasLineOfSight(UBehaviorTreeComponent& OwnerComp) const;
};
