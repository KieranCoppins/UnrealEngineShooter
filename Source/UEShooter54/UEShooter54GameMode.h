// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UEShooter54GameMode.generated.h"

UCLASS(minimalapi)
class AUEShooter54GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AUEShooter54GameMode();

	virtual void StartPlay() override;
};
