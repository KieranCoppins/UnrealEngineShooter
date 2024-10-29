// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvQuerySystem/EnvQueryContext_Player.h"
#include "EnvQuerySystem/EnvQueryItemType_ActorEyes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Point.h"
#include "EnvironmentQuery/EnvQueryTypes.h"

void UEnvQueryContext_Player::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	static FVector CachedLocation;
	if (const UWorld* const World = GEngine->GetWorldFromContextObject(QueryInstance.Owner.Get(), EGetWorldErrorMode::Assert))
	{
		const APlayerController* const PlayerController = World->GetFirstPlayerController();
		if (PlayerController)
		{
			APawn* const PlayerPawn = PlayerController->GetPawn();
			if (PlayerPawn)
			{
				UEnvQueryItemType_ActorEyes::SetContextHelper(ContextData, PlayerPawn);
				CachedLocation = PlayerPawn->GetActorLocation();
				return;
			}
		}
	}
	UEnvQueryItemType_Point::SetContextHelper(ContextData, CachedLocation);
}
