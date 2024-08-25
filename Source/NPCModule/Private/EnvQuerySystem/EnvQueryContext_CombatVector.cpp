// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvQuerySystem/EnvQueryContext_CombatVector.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Direction.h"
#include "NpcManager.h"

void UEnvQueryContext_CombatVector::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	check(ANpcManager::GetInstance());
	UEnvQueryItemType_Direction::SetContextHelper(ContextData, ANpcManager::GetInstance()->GetCombatVector());
}
