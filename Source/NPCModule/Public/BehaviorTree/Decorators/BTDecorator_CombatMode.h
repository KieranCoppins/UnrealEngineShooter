// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "CombatMode.h"
#include "BTDecorator_CombatMode.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTDecorator_CombatMode : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTDecorator_CombatMode();

	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;

	UPROPERTY(EditAnywhere)
	ECombatMode CombatMode;
};
