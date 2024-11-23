// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"

#include "NpcRole.h"

#include "BTService_WithRole.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTService_WithRole : public UBTService
{
	GENERATED_BODY()

public:
	UBTService_WithRole();

	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	virtual FString GetStaticDescription() const override;

private:
	/** The role to assign */
	UPROPERTY(EditAnywhere)
	ENpcRole Role = ENpcRole::None;

	/** If we should forcefully assign the role, it will take it from another */
	UPROPERTY(EditAnywhere)
	bool bForceSuccess = false;

	/** If this service should request the role on become relevant */
	UPROPERTY(EditAnywhere)
	bool bRequest = true;

	/** If this service should release the role on cease relevant */
	UPROPERTY(EditAnywhere)
	bool bRelease = true;
};
