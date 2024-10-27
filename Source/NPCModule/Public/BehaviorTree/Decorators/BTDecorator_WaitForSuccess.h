// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_WaitForSuccess.generated.h"

struct FBTWaitForSuccessDecoratorMemory
{
	int32  SearchId;
	double TimeStarted;
};

/**
 *
 */
UCLASS()
class NPCMODULE_API UBTDecorator_WaitForSuccess : public UBTDecorator
{
	GENERATED_BODY()

	UBTDecorator_WaitForSuccess();

	UPROPERTY(EditAnywhere, Category = Decorator)
	float WaitForTime;

	virtual FString GetStaticDescription() const override;

protected:
	// Memory
	virtual uint16 GetInstanceMemorySize() const override { return sizeof(FBTWaitForSuccessDecoratorMemory); }
	virtual void   InitializeMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryInit::Type InitType) const override;
	virtual void   CleanupMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryClear::Type CleanupType) const override;

	virtual void OnNodeActivation(FBehaviorTreeSearchData& SearchData) override;
	virtual void OnNodeDeactivation(FBehaviorTreeSearchData& SearchData, EBTNodeResult::Type NodeResult) override;
};
