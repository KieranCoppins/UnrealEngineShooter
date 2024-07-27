// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Accuracy/AccuracyConfig.h"
#include "AccuracyConfig_TargetVelocity.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UAccuracyConfig_TargetVelocity : public UAccuracyConfig
{
	GENERATED_BODY()

public:
	virtual float CalculateAccuracy() const override;

protected:
	UPROPERTY(EditAnywhere)
	UCurveFloat* VelocityToAccuracyCurve;
};
