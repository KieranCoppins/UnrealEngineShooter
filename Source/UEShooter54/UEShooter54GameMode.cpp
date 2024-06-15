// Copyright Epic Games, Inc. All Rights Reserved.

#include "UEShooter54GameMode.h"
#include "UEShooter54Character.h"
#include "UObject/ConstructorHelpers.h"

AUEShooter54GameMode::AUEShooter54GameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
