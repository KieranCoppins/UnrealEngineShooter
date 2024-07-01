// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseNpcController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Perception/AIPerceptionComponent.h"
#include "NpcManager.h"

ABaseNpcController::ABaseNpcController()
{
	BrainComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("BehaviourTreeComponent"));
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComponent"));
}

void ABaseNpcController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (ANpcManager* Manager = ANpcManager::GetInstance())
	{
		Manager->RegisterController(this);
	}

	RunBehaviorTree(BehaviourTree);
}
