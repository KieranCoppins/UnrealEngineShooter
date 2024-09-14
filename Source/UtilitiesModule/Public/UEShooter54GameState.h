// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "CombatMode.h"
#include "UEShooter54GameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombatModeChanged, ECombatMode, NewCombatMode);

/**
 *
 */
UCLASS()
class UTILITIESMODULE_API AUEShooter54GameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetCombatMode(ECombatMode NewCombatMode);

	UFUNCTION(BlueprintCallable)
	ECombatMode GetCombatMode() const { return CombatMode; }

	UPROPERTY(BlueprintAssignable)
	FOnCombatModeChanged OnCombatModeChanged;

private:
	UPROPERTY()
	ECombatMode CombatMode;
};
