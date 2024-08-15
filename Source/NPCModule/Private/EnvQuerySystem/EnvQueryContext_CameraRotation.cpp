// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvQuerySystem/EnvQueryContext_CameraRotation.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Direction.h"

void UEnvQueryContext_CameraRotation::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	if (const UWorld* const World = GEngine->GetWorldFromContextObject(QueryInstance.Owner.Get(), EGetWorldErrorMode::Assert))
	{
		const APlayerController* const PlayerController = World->GetFirstPlayerController();
		if (ensure(PlayerController))
		{
			TObjectPtr<APlayerCameraManager> CameraManager = PlayerController->PlayerCameraManager;
			if (ensure(CameraManager))
			{
				UEnvQueryItemType_Direction::SetContextHelper(ContextData, CameraManager->GetCameraRotation().Vector());
			}
		}
	}
}
