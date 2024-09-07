// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/MBTDecorator_AliveCount.h"
#include "NpcManager.h"

UMBTDecorator_AliveCount::UMBTDecorator_AliveCount()
{
	NodeName = TEXT("Npcs Alive Count");
}

bool UMBTDecorator_AliveCount::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	const ANpcManager* const NpcManager = Cast<ANpcManager>(OwnerComp.GetOwner());
	check(NpcManager);

	const int32 AliveCount = NpcManager->GetNpcCount();
	bool		bPassMin = MinCount < 0 || AliveCount >= MinCount;
	bool		bPassMax = MaxCount < 0 || AliveCount <= MaxCount;

	return bPassMin && bPassMax;
}

FString UMBTDecorator_AliveCount::GetStaticDescription() const
{
	return FString::Printf(TEXT("Checks if Npcs alive are %s >= %d & <= %d"), IsInversed() ? TEXT("not") : TEXT(""), MinCount, MaxCount);
}
