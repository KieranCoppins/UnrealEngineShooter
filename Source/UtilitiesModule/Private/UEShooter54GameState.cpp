// Fill out your copyright notice in the Description page of Project Settings.

#include "UEShooter54GameState.h"

void AUEShooter54GameState::SetCombatMode(ECombatMode NewCombatMode)
{
	if (CombatMode != NewCombatMode)
	{
		CombatMode = NewCombatMode;
		OnCombatModeChanged.Broadcast(CombatMode);
	}
}
