// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NavModifierComponent.h"
#include "VisibilityNavModifierComponent.generated.h"

/**
 *
 */
UCLASS(Blueprintable, Meta = (BlueprintSpawnableComponent), hidecategories = (Variable, Tags, Cooking, Collision))
class PLAYERMODULE_API UVisibilityNavModifierComponent : public UNavModifierComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Navigation", Meta = (UIMin = "2", ClampMin = "2"))
	int32 Samples = 30;

	UPROPERTY(EditAnywhere, Category = "Navigation")
	TSubclassOf<UNavAreaBase> NearAreaClass;

	int32 TraceCounter = 0;

	virtual void CalculateBounds() const override;
	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnPossessedPawnChanged(APawn* NewPawn);
};
