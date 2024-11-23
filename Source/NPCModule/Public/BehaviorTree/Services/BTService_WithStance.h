// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "CrouchState.h"
#include "BTService_WithStance.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTService_WithStance : public UBTService
{
	GENERATED_BODY()

public:
	UBTService_WithStance();

	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	virtual FString GetStaticDescription() const override;

private:
	UPROPERTY(EditAnywhere)
	ECrouchState CrouchState = ECrouchState::None;
};
