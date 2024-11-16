// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BaseCharacter.h"
#include "GameTeam.h"
#include "CrouchState.h"
#include "Accuracy/NpcAccuracyComponent.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardAssetProvider.h"

#include "BaseNpcController.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API ABaseNpcController : public AAIController, public IBlackboardAssetProvider
{
	GENERATED_BODY()

public:
	ABaseNpcController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void UpdateControlRotation(float DeltaTime, bool bUpdatePawn) override;

	virtual void		   SetGenericTeamId(const FGenericTeamId& NewTeamID) override;
	virtual FGenericTeamId GetGenericTeamId() const override { return uint8(TeamId); }

	const UNpcAccuracyComponent* GetAccuracyComponent() const { return AccuracyComponent; }

	AActor* GetTarget() const;

	//////////////////////////////////////////////////////////////////////////
	// Controls

	bool ShootAt(const FVector& Location);
	bool Reload();
	bool ThrowGrenade(const FVector& TargetLocation);

	void Aim(bool bAim);
	void SetCrouchOverride(const ECrouchState CrouchState);

	bool  CalculateGrenadeVelocityToHitLocation(FVector& OutVelocity, const FVector& TargetLocation) const;
	float CalculateGrenadeThrowTime(const FVector& TargetLocation) const;

private:
	//////////////////////////////////////////////////////////////////////////
	// Events

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	UFUNCTION()
	void OnWeaponEquipped(AWeaponBase* Weapon);

	UFUNCTION()
	void OnWeaponUnEquipped(AWeaponBase* Weapon);

	UFUNCTION()
	void OnPossessedPawnMoved();

	//////////////////////////////////////////////////////////////////////////
	// Components

	UPROPERTY(EditDefaultsOnly, Category = "NPC")
	class UBehaviorTree* BehaviourTree;

	UPROPERTY(EditDefaultsOnly, Category = "NPC")
	UNpcAccuracyComponent* AccuracyComponent;

	//////////////////////////////////////////////////////////////////////////
	// Blackboard Keys

	UPROPERTY(EditAnywhere, Category = "NPC|Blackboard")
	FBlackboardKeySelector EnemyTargetActorKey;

	UPROPERTY(EditAnywhere, Category = "NPC|Blackboard")
	FBlackboardKeySelector EquippedWeaponKey;

	UPROPERTY(EditAnywhere, Category = "NPC|Blackboard")
	FBlackboardKeySelector LastPerceptionComponentThatSensedKey;

	//////////////////////////////////////////////////////////////////////////
	// Properties

	UPROPERTY(EditAnywhere, Category = "NPC")
	EGameTeam TeamId;

	UPROPERTY(EditAnywhere, Category = "Grenade")
	float GrenadeThrowForce = 1000.f;

	//////////////////////////////////////////////////////////////////////////
	// IBlackboardAssetProvider Impl

	virtual UBlackboardData* GetBlackboardAsset() const override;

//////////////////////////////////////////////////////////////////////////
// IVisualLoggerDebugSnapshotInterface Impl
#if ENABLE_VISUAL_LOG
	void GrabDebugSnapshot(FVisualLogEntry* Snapshot) const;
#endif
	void SetTarget(AActor* const Actor);

	ABaseCharacter* ControlledCharacter;
	ECrouchState	CrouchOverride = ECrouchState::None;
};
