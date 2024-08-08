// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "CombatMode.h"
#include "UEShooter54GameState.generated.h"

/**
 *
 */
UCLASS()
class UTILITIESMODULE_API AUEShooter54GameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	void		SetCombatMode(ECombatMode NewCombatMode) { CombatMode = NewCombatMode; }
	ECombatMode GetCombatMode() const { return CombatMode; }

private:
	UPROPERTY()
	ECombatMode CombatMode;
};
