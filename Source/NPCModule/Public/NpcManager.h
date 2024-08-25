// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnvironmentQuery/EnvQuery.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "NpcRole.h"
#include "Components/ArrowComponent.h"

#include "NpcManager.generated.h"

class AAIController;
class ANavZone;

struct NpcControllerData
{
	ANavZone* Zone = nullptr;
	uint8	  Roles = 0;
};

UCLASS()
class NPCMODULE_API ANpcManager : public AActor
{
	GENERATED_BODY()

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Generic

public:
	ANpcManager();
	~ANpcManager();

	void RegisterNavZone(ANavZone* const NavZone);
	void RegisterController(AAIController* const Controller);

	virtual void Tick(float DeltaTime) override;

	FVector GetCombatVector() const;

	static ANpcManager* GetInstance() { return Instance; }

protected:
	virtual void PostInitializeComponents() override;

private:
	UFUNCTION()
	void OnControllerDestroyed(AActor* DestroyedActor);

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UArrowComponent> ArrowComponent;

	TMap<AAIController*, NpcControllerData> NpcControllers;

	static ANpcManager* Instance;

	float CombatTimer = 0;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Zone Management

public:
	bool				   RequestZone(ANavZone& Zone, AAIController& Controller);
	bool				   ShuffleNpc(ANavZone& Zone, const bool bPushUp = true);
	TArray<AAIController*> GetNpcsInZone(ANavZone& Zone) const;
	void				   AssignNpcToZone(AAIController& Controller, ANavZone& Zone);
	ANavZone*			   GetZoneForNpc(AAIController& Controller) const;
	ANavZone*			   GetNpcAssignedZone(AAIController& Controller) const;

private:
	void RecalculateZoneAssignments(ANavZone& NavZone);

	TArray<ANavZone*>	   NavZones;
	TArray<AAIController*> RequestingControllers;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Role Management

public:
	bool   NpcHasRole(AAIController& Controller, const ENpcRole NpcRole) const;
	void   RequestRole(AAIController& Controller, const ENpcRole NpcRole);
	void   ReleaseRole(AAIController& Controller, const ENpcRole NpcRole);
	uint32 GetNpcRoleCount(const ENpcRole NpcRole) const;

	/** Finds the best flanker and assigns the role to them. Happens asynchronously due to needing EQS results. */
	void FindBestFlanker();

private:
	/**
	 * Directly applies the role to the controller whilst still respecting the limits provided.
	 * If role is already at limit, it will be replaced.
	 */
	void ForceRole(AAIController& Controller, const ENpcRole NpcRole);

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

	bool bFindingFlanker = false;
};
