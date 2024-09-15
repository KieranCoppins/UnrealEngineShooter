// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvQuerySystem/EnvQueryContext_OtherNpcs.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"
#include "NpcManager.h"

void UEnvQueryContext_OtherNpcs::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	TArray<AActor*> Npcs = ANpcManager::GetInstance()->GetNpcs();

	if (AActor* SelfActor = Cast<AActor>(QueryInstance.Owner.Get()))
	{
		Npcs.Remove(SelfActor);
	}

	UEnvQueryItemType_Actor::SetContextHelper(ContextData, Npcs);
}
