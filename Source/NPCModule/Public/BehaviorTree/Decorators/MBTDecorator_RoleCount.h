// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "NpcRole.h"
#include "MBTDecorator_RoleCount.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UMBTDecorator_RoleCount : public UBTDecorator
{
	GENERATED_BODY()

public:
	UMBTDecorator_RoleCount();

	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;

	UPROPERTY(EditAnywhere)
	ENpcRole Role;
};
