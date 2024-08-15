// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvQuerySystem/EnvQueryContext_Camera.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Point.h"

void UEnvQueryContext_Camera::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	if (const UWorld* const World = GEngine->GetWorldFromContextObject(QueryInstance.Owner.Get(), EGetWorldErrorMode::Assert))
	{
		const APlayerController* const PlayerController = World->GetFirstPlayerController();
		if (ensure(PlayerController))
		{
			TObjectPtr<APlayerCameraManager> CameraManager = PlayerController->PlayerCameraManager;
			if (ensure(CameraManager))
			{

				UEnvQueryItemType_Point::SetContextHelper(ContextData, CameraManager->GetCameraLocation());
			}
		}
	}
}