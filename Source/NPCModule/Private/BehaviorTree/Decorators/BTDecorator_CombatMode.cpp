// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/BTDecorator_CombatMode.h"
#include "UEShooter54GameState.h"
#include "Kismet/GameplayStatics.h"

UBTDecorator_CombatMode::UBTDecorator_CombatMode()
{
	NodeName = TEXT("Is In Combat Mode");
}

bool UBTDecorator_CombatMode::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AUEShooter54GameState* const GameState = Cast<AUEShooter54GameState>(UGameplayStatics::GetGameState(GetWorld()));
	if (ensureAlways(GameState))
	{
		return GameState->GetCombatMode() == CombatMode;
	}
	return false;
}

FString UBTDecorator_CombatMode::GetStaticDescription() const
{
	return FString::Printf(TEXT("Is %s In Combat Mode: %s"), IsInversed() ? TEXT("not") : TEXT(""), *UEnum::GetValueAsString(CombatMode));
}
