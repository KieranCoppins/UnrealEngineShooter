// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"
#include "EnvQueryItemType_ActorEyes.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UEnvQueryItemType_ActorEyes : public UEnvQueryItemType_Actor
{
	GENERATED_BODY()

public:
	static void SetContextHelper(FEnvQueryContextData& ContextData, const AActor* SingleActor);
	static void SetContextHelper(FEnvQueryContextData& ContextData, const TArray<const AActor*>& MultipleActors);
	static void SetContextHelper(FEnvQueryContextData& ContextData, const TArray<AActor*>& MultipleActors);

	virtual FVector	 GetItemLocation(const uint8* RawData) const override;
	virtual FRotator GetItemRotation(const uint8* RawData) const override;
};
