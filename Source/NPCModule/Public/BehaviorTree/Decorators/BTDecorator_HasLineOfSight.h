// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_HasLineOfSight.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTDecorator_HasLineOfSight : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTDecorator_HasLineOfSight();

	virtual void	InitializeFromAsset(UBehaviorTree& Asset) override;
	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;
	virtual void	TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

protected:
	UPROPERTY(EditAnywhere, Category = FlowControl)
	bool bAbortOnLoSChange = true;

	UPROPERTY(EditAnywhere, Category = Blackboard)
	bool bUseStimulusLocation = false;

	UPROPERTY(EditAnywhere, Category = Blackboard, meta = (EditCondition = "bUseStimulusLocation==false", EditConditionHides))
	FBlackboardKeySelector TargetKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard|Stimulus", meta = (EditCondition = "bUseStimulusLocation", EditConditionHides))
	FBlackboardKeySelector StimulusContainerKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard|Stimulus", meta = (EditCondition = "bUseStimulusLocation", EditConditionHides))
	FBlackboardKeySelector StimulusTargetKey;

	bool HasLineOfSight(UBehaviorTreeComponent& OwnerComp) const;
};
