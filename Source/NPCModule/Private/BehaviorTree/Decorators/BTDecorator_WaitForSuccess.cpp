// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Decorators/BTDecorator_WaitForSuccess.h"
#include "BehaviorTree/BTCompositeNode.h"

UBTDecorator_WaitForSuccess::UBTDecorator_WaitForSuccess()
{
	NodeName = TEXT("Wait For Success");
	WaitForTime = 5.f;

	INIT_DECORATOR_NODE_NOTIFY_FLAGS();

	bAllowAbortNone = false;
	bAllowAbortLowerPri = false;
	bAllowAbortChildNodes = false;
}

FString UBTDecorator_WaitForSuccess::GetStaticDescription() const
{
	return FString::Printf(TEXT("Wait %.1fs seconds for task to succeed"), WaitForTime);
}

void UBTDecorator_WaitForSuccess::InitializeMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryInit::Type InitType) const
{
	InitializeNodeMemory<FBTWaitForSuccessDecoratorMemory>(NodeMemory, InitType);
}

void UBTDecorator_WaitForSuccess::CleanupMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryClear::Type CleanupType) const
{
	CleanupNodeMemory<FBTWaitForSuccessDecoratorMemory>(NodeMemory, CleanupType);
}

void UBTDecorator_WaitForSuccess::OnNodeActivation(FBehaviorTreeSearchData& SearchData)
{
	FBTWaitForSuccessDecoratorMemory* DecoratorMemory = GetNodeMemory<FBTWaitForSuccessDecoratorMemory>(SearchData);
	FBTCompositeMemory*				  ParentMemory = GetParentNode()->GetNodeMemory<FBTCompositeMemory>(SearchData);

	if (ParentMemory->CurrentChild != ChildIndex)
	{
		DecoratorMemory->TimeStarted = GetWorld()->GetTimeSeconds();
	}
}

void UBTDecorator_WaitForSuccess::OnNodeDeactivation(FBehaviorTreeSearchData& SearchData, EBTNodeResult::Type NodeResult)
{
	FBTWaitForSuccessDecoratorMemory* DecoratorMemory = GetNodeMemory<FBTWaitForSuccessDecoratorMemory>(SearchData);

	// protect from truly infinite loop within single search
	if (SearchData.SearchId != DecoratorMemory->SearchId)
	{
		// Check if we still have time to wait and if the node has succeeded
		if ((
				WaitForTime < 0.f || DecoratorMemory->TimeStarted + WaitForTime > GetWorld()->GetTimeSeconds())
			&& NodeResult != EBTNodeResult::Succeeded)
		{
			GetParentNode()->SetChildOverride(SearchData, ChildIndex);
		}
	}

	DecoratorMemory->SearchId = SearchData.SearchId;
}
