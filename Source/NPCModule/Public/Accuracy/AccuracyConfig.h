// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

#include "NpcAccuracyComponent.h"

#include "AccuracyConfig.generated.h"

/**
 *
 */
UCLASS(abstract, EditInlineNew)
class NPCMODULE_API UAccuracyConfig : public UObject
{
	GENERATED_BODY()

public:
	/** Calculates the accuracy radius for this particular config. */
	virtual float CalculateAccuracy() const PURE_VIRTUAL(UAccuracyConfig::CalculateAccuracy, return 1.0f;);
	virtual void  InitializeConfig(UNpcAccuracyComponent* const Component) { OwnerComponent = Component; }

	float GetWeight() const { return Weight; }

protected:
	UPROPERTY(EditAnywhere)
	float Weight = 1.0f;

	UNpcAccuracyComponent* OwnerComponent;
};
