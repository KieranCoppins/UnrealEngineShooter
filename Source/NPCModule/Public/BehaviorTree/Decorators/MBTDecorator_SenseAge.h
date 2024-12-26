// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"
#include "MBTDecorator_SenseAge.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UMBTDecorator_SenseAge : public UBTDecorator_BlackboardBase
{
	GENERATED_BODY()

public:
	UMBTDecorator_SenseAge();

	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;

protected:
	/** The stimulus target actor whose stimulus we want to get the age of. For example, the player */
	UPROPERTY(EditAnywhere, Category = Blackboard)
	FBlackboardKeySelector StimulusActorKey;

	UPROPERTY(EditAnywhere, Category = "Sense Age")
	/** The minimum age the sense should be. Values less than 0 means no limit */
	float MinAge = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Sense Age")
	/** The maximum age the sense should be. Values less than 0 means no limit */
	float MaxAge = 0.0f;
};
