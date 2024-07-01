// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataProviders/AIDataProvider.h"
#include "EnvironmentQuery/Generators/EnvQueryGenerator_ProjectedPoints.h"
#include "EnvQueryGenerator_NavZone.generated.h"

/**
 * Generates a grid of points within a nav zone
 */
UCLASS(meta = (DisplayName = "Points: Nav Zone"))
class NPCMODULE_API UEnvQueryGenerator_NavZone : public UEnvQueryGenerator_ProjectedPoints
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, Category = Generator)
	FAIDataProviderFloatValue SpaceBetween;

	virtual void GenerateItems(FEnvQueryInstance& QueryInstance) const override;
};
