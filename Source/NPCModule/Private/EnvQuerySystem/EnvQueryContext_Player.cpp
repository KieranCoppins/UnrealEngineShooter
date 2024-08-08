// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvQuerySystem/EnvQueryContext_Player.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"

void UEnvQueryContext_Player::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	if (const UWorld* const World = GEngine->GetWorldFromContextObject(QueryInstance.Owner.Get(), EGetWorldErrorMode::Assert))
	{
		const APlayerController* const PlayerController = World->GetFirstPlayerController();
		if (ensure(PlayerController))
		{
			APawn* const PlayerPawn = PlayerController->GetPawn();
			if (ensure(PlayerPawn))
			{
				UEnvQueryItemType_Actor::SetContextHelper(ContextData, PlayerPawn);
			}
		}
	}
}
