// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Volume.h"
#include "NavZone.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API ANavZone : public AVolume
{
	GENERATED_BODY()

public:
	int GetMinimumNpcs() const { return MinimumNpcs; }
	int GetMaximumNpcs() const { return MaximumNpcs; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditInstanceOnly, Category = "NavZone")
	int MinimumNpcs = 0;

	UPROPERTY(EditInstanceOnly, Category = "NavZone")
	int MaximumNpcs = 0;
};
