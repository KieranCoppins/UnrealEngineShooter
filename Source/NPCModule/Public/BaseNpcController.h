// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BaseCharacter.h"
#include "GameTeam.h"
#include "Accuracy/NpcAccuracyComponent.h"

#include "BehaviorTree/BlackboardComponent.h"

#include "BaseNpcController.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API ABaseNpcController : public AAIController
{
	GENERATED_BODY()

public:
	ABaseNpcController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void UpdateControlRotation(float DeltaTime, bool bUpdatePawn) override;

	virtual void		   SetGenericTeamId(const FGenericTeamId& NewTeamID) override;
	virtual FGenericTeamId GetGenericTeamId() const override { return uint8(TeamId); }

	bool ShootAt(const FVector& Location);

	const UNpcAccuracyComponent* GetAccuracyComponent() const { return AccuracyComponent; }

	AActor* GetTarget() const;

private:
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	void SetTarget(AActor* const Actor);

	UPROPERTY(EditDefaultsOnly, Category = "NPC")
	class UBehaviorTree* BehaviourTree;

	UPROPERTY(EditDefaultsOnly, Category = "NPC")
	UNpcAccuracyComponent* AccuracyComponent;

	UPROPERTY(EditAnywhere, Category = "NPC")
	EGameTeam TeamId;

	ABaseCharacter* ControlledCharacter;
};
