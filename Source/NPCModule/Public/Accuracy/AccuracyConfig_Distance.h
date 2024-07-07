// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Accuracy/AccuracyConfig.h"
#include "AccuracyConfig_Distance.generated.h"

/**
 * Calculates accuracy based on distance to target
 */
UCLASS()
class NPCMODULE_API UAccuracyConfig_Distance : public UAccuracyConfig
{
	GENERATED_BODY()

public:
	virtual float CalculateAccuracy() const override;

protected:
	UPROPERTY(EditAnywhere)
	UCurveFloat* DistanceToAccuracyCurve;
};
