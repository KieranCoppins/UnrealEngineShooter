// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"
#include "BTDecorator_WeaponAmmo.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTDecorator_WeaponAmmo : public UBTDecorator_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTDecorator_WeaponAmmo();

	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;

	UPROPERTY(EditAnywhere)
	int AmmoThreshold = 1;
};
