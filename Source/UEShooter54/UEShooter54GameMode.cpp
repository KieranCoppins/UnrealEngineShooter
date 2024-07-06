// Copyright Epic Games, Inc. All Rights Reserved.

#include "UEShooter54GameMode.h"
#include "UEShooter54Character.h"
#include "NpcSettings.h"
#include "GenericTeamAgentInterface.h"
#include "UObject/ConstructorHelpers.h"

AUEShooter54GameMode::AUEShooter54GameMode()
{
}

void AUEShooter54GameMode::StartPlay()
{
	Super::StartPlay();

	FGenericTeamId::SetAttitudeSolver(&UNpcSettings::GetAttitude);
}
