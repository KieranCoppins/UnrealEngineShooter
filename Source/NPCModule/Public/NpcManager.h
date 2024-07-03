// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include <map>

#include "NpcManager.generated.h"

class AAIController;
class ANavZone;

UCLASS()
class NPCMODULE_API ANpcManager : public AActor
{
	GENERATED_BODY()

public:
	ANpcManager();
	~ANpcManager();

	void RegisterNavZone(ANavZone* const NavZone);
	void RegisterController(AAIController* const Controller);

	bool				   RequestZone(ANavZone& Zone, AAIController& Controller);
	bool				   ShuffleNpc(ANavZone& Zone, const bool bPushUp = true);
	TArray<AAIController*> GetNpcsInZone(ANavZone& Zone) const;
	void				   AssignNpcToZone(AAIController& Controller, ANavZone& Zone);
	ANavZone*			   GetZoneForNpc(AAIController& Controller) const;
	ANavZone*			   GetNpcAssignedZone(AAIController& Controller) const;

protected:
	virtual void PostInitializeComponents() override;

private:
	UFUNCTION()
	void OnControllerDestroyed(AActor* DestroyedActor);

	void RecalculateZoneAssignments(ANavZone& NavZone);

	TArray<ANavZone*>					NavZones;
	TArray<AAIController*>				NpcControllers;
	TArray<AAIController*>				RequestingControllers;
	std::map<AAIController*, ANavZone*> NpcZoneAssignment;

public:
	static ANpcManager* GetInstance() { return Instance; }

private:
	static ANpcManager* Instance;
};
