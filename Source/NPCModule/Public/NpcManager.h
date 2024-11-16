// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnvironmentQuery/EnvQuery.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "NpcRole.h"
#include "Components/ArrowComponent.h"
#include "BehaviorTree/BlackboardAssetProvider.h"
#include "BaseNpcController.h"

#include "NpcManager.generated.h"

class ANavZone;
class UBehaviorTree;

struct NpcControllerData
{
	ANavZone* Zone = nullptr;
	uint8	  Roles = 0;
};

UCLASS()
class NPCMODULE_API ANpcManager : public AActor, public IBlackboardAssetProvider
{
	GENERATED_BODY()

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Generic

public:
	ANpcManager();
	~ANpcManager();

	void RegisterNavZone(ANavZone* const NavZone);
	void RegisterController(ABaseNpcController* const Controller);

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	FVector GetCombatVector() const;

	TArray<ABaseNpcController*> GetNpcControllers() const;
	TArray<AActor*>				GetNpcs() const;

	static ANpcManager* GetInstance() { return Instance; }

protected:
	virtual void PostInitializeComponents() override;

private:
	UFUNCTION()
	void OnControllerDestroyed(AActor* DestroyedActor);

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UArrowComponent> ArrowComponent;

	UPROPERTY(EditAnywhere, Category = "Blackboard|Player")
	FBlackboardKeySelector TimePlayerStationary;

	/**
	 * Stores a general location of the player that gets updated if
	 * the player moves further than StationaryPlayerRange
	 */
	UPROPERTY(EditAnywhere, Category = "Blackboard|Player")
	FBlackboardKeySelector PlayerGeneralLocation;

	UPROPERTY(EditAnywhere, Category = "Configuration")
	float StationaryPlayerRange = 300.f;

	TMap<ABaseNpcController*, NpcControllerData> NpcControllers;

	static ANpcManager* Instance;

	float CombatTimer = 0;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Blackboard
public:
	/** Mimics the same functionality as AIController::RunBehaviourTree */
	bool RunBehaviourTree(UBehaviorTree* BTAsset);

protected:
	UPROPERTY(BlueprintReadWrite, Category = AI, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UBrainComponent> BrainComponent;

	UPROPERTY(BlueprintReadOnly, Category = AI, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UBlackboardComponent> Blackboard;

	UPROPERTY(EditAnywhere, Category = AI, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UBehaviorTree> BehaviourTree;

private:
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector EnemyTargetActorKey;

	/** Mimics the same functionality as AIController::UseBlackboard */
	bool UseBlackboard(UBlackboardData* BlackboardAsset, UBlackboardComponent*& BlackboardComponent);

	/** Mimics the same functionality as AIController::InitializeBlackboard */
	bool InitializeBlackboard(UBlackboardComponent& BlackboardComp, UBlackboardData& BlackboardAsset);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// IBlackboardAssetProvider Impl

private:
	virtual UBlackboardData* GetBlackboardAsset() const override;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Zone Management

public:
	bool						RequestZone(ANavZone& Zone, ABaseNpcController& Controller);
	bool						ShuffleNpc(ANavZone& Zone, const bool bPushUp = true);
	TArray<ABaseNpcController*> GetNpcsInZone(ANavZone& Zone) const;
	void						AssignNpcToZone(ABaseNpcController& Controller, ANavZone& Zone);
	ANavZone*					GetZoneForNpc(ABaseNpcController& Controller) const;
	ANavZone*					GetNpcAssignedZone(const ABaseNpcController& Controller) const;
	TArray<ABaseNpcController*> GetUnassignedNpcs() const;

private:
	void RecalculateZoneAssignments(ANavZone& NavZone);

	TArray<ANavZone*>			NavZones;
	TArray<ABaseNpcController*> RequestingControllers;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Role Management

public:
	bool   NpcHasRole(ABaseNpcController& Controller, const ENpcRole NpcRole) const;
	void   RequestRole(ABaseNpcController& Controller, const ENpcRole NpcRole, bool bForceSuccess = false);
	void   ReleaseRole(ABaseNpcController& Controller, const ENpcRole NpcRole);
	uint32 GetNpcRoleCount(const ENpcRole NpcRole) const;
	bool   RoleInLimits(const ENpcRole NpcRole) const;
	int32  GetNpcCount() const;

	/** Finds the best flanker and assigns the role to them. Happens asynchronously due to needing EQS results. */
	void FindBestFlanker();

	/** Finds the best pusher and assigns the role to them. */
	void FindBestPusher();

	/** Finds the NPC with the shortest grenade throw time to the target location */
	void FindBestGrenadier(const FVector& TargetLocation);

private:
	/**
	 * Directly applies the role to the controller whilst still respecting the limits provided.
	 * If role is already at limit, it will be replaced.
	 */
	void ForceRole(ABaseNpcController& Controller, const ENpcRole NpcRole);

	/**
	 * Every controller runs this query to determine the best flanker.
	 * The controller with the highest score will be assigned the Flanker role.
	 */
	UPROPERTY(EditAnywhere, Category = "Role Management")
	TObjectPtr<class UEnvQuery> FlankingQuery;

	/**
	 * When assigning roles, the manager will respect these limits.
	 */
	UPROPERTY(EditAnywhere, Category = "Role Management")
	TMap<ENpcRole, uint32> RoleLimits;

	/**
	 * The minimum number of NPCs required to be alive for a flanker to be assigned.
	 */
	UPROPERTY(EditAnywhere, Category = "Role Management")
	uint8 MinNpcsToFindFlanker = 3;

	/**
	 * The amount of time combat has been active before a flanker is assigned.
	 */
	UPROPERTY(EditAnywhere, Category = "Role Management")
	float TimeInCombatBeforeFlanking = 5;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TimeSinceLastGrenadierKey;

	bool bFindingFlanker = false;
};
