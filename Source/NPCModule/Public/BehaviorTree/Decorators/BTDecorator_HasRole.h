// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"

#include "NpcRole.h"

#include "BTDecorator_HasRole.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTDecorator_HasRole : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTDecorator_HasRole();

	virtual bool	CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;
	virtual void	TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
	UPROPERTY(EditAnywhere)
	ENpcRole Role = ENpcRole::None;

	bool HasRole(UBehaviorTreeComponent& OwnerComp) const;
};
