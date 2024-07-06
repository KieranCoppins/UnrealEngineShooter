// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "GenericTeamAgentInterface.h"
#include "GameTeam.h"

#include "NpcSettings.generated.h"

/**
 *
 */
UCLASS(Config = Game, DefaultConfig)
class NPCMODULE_API UNpcSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UNpcSettings(const FObjectInitializer& ObjectInitializer);

	static const UNpcSettings* Get();

	UFUNCTION(BlueprintPure, Category = "Artificial Intelligence")
	static ETeamAttitude::Type GetAttitude(FGenericTeamId TeamA, FGenericTeamId TeamB);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Config, Category = "Artificial Intelligence")
	TArray<FTeamAttitude> TeamAttitudes;
};
