// Fill out your copyright notice in the Description page of Project Settings.

#include "NpcManager.h"
#include "NavZone.h"
#include "AIController.h"
#include "EnvironmentQuery/EnvQuery.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "UEShooter54GameState.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ANpcManager::ANpcManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

ANpcManager::~ANpcManager()
{
	if (Instance == this)
	{
		Instance = nullptr;
	}
}

void ANpcManager::RegisterNavZone(ANavZone* const NavZone)
{
	if (NavZone)
	{
		UE_LOG(LogTemp, Display, TEXT("Registering NavZone %s"), *NavZone->GetName());
		NavZones.Add(NavZone);
	}
}

void ANpcManager::RegisterController(AAIController* const Controller)
{
	if (Controller)
	{
		UE_LOG(LogTemp, Display, TEXT("Registering Controller %s"), *Controller->GetName());
		NpcControllers.Add(Controller);
	}
}

void ANpcManager::Tick(float DeltaTime)
{
	// Not happy checking this on tick, perhaps we can think of a good event to handle when to look for a flanker
	Super::Tick(DeltaTime);

	if (AUEShooter54GameState* const GameState = Cast<AUEShooter54GameState>(UGameplayStatics::GetGameState(GetWorld())))
	{
		if (GameState->GetCombatMode() == ECombatMode::Combat)
		{
			CombatTimer += DeltaTime;
		}
	}

	if (CombatTimer >= TimeInCombatBeforeFlanking && NpcControllers.Num() >= MinNpcsToFindFlanker && GetNpcRoleCount(ENpcRole::Flanker) < RoleLimits[ENpcRole::Flanker])
	{
		FindBestFlanker();
	}
}

bool ANpcManager::RequestZone(ANavZone& Zone, AAIController& Controller)
{
	RequestingControllers.Add(&Controller);
	const int	NpcsInZone = GetNpcsInZone(Zone).Num();
	const int32 ZoneIndex = NavZones.Find(&Zone);

	if (NpcsInZone < Zone.GetMinimumNpcs())
	{
		AssignNpcToZone(Controller, Zone);
		return true;
	}

	for (auto& OtherNavZone : NavZones)
	{
		// Ensure all other zones have at least their minimum number of NPCs
		if (OtherNavZone != nullptr && OtherNavZone != &Zone)
		{
			const int	NpcsInOtherZone = GetNpcsInZone(*OtherNavZone).Num();
			const int32 OtherZoneIndex = NavZones.Find(OtherNavZone);

			if (NpcsInOtherZone < OtherNavZone->GetMinimumNpcs())
			{
				// Shuffle direction depends on whether the other zone is before or after the current zone
				if (ShuffleNpc(Zone, OtherZoneIndex > ZoneIndex))
				{
					AssignNpcToZone(Controller, Zone);
					return true;
				}
			}
		}
	}

	if (NpcsInZone >= Zone.GetMaximumNpcs())
	{
		if (ShuffleNpc(Zone, true))
		{
			AssignNpcToZone(Controller, Zone);
			return true;
		}
		if (ShuffleNpc(Zone, false))
		{
			AssignNpcToZone(Controller, Zone);
			return true;
		}
	}
	else
	{
		AssignNpcToZone(Controller, Zone);
		return true;
	}

	RequestingControllers.Remove(&Controller);
	return false;
}

bool ANpcManager::ShuffleNpc(ANavZone& Zone, const bool bPushUp)
{
	const int32			   ZoneIndex = NavZones.Find(&Zone);
	TArray<AAIController*> NpcsInZone = GetNpcsInZone(Zone);
	if (NpcsInZone.Num() == 0)
	{
		return false;
	}

	TArray<AAIController*> AvailableNpcs;
	for (AAIController* Npc : NpcsInZone)
	{
		if (!RequestingControllers.Contains(Npc))
		{
			AvailableNpcs.Add(Npc);
		}
	}

	if (AvailableNpcs.Num() == 0)
	{
		return false;
	}

	AAIController* NpcToMove = AvailableNpcs[FMath::RandRange(0, AvailableNpcs.Num() - 1)];
	const int32	   NextDirection = bPushUp ? 1 : -1;
	const int32	   NextZoneIndex = ZoneIndex + NextDirection;
	if (NextZoneIndex < 0 || NextZoneIndex >= NavZones.Num())
	{
		return false;
	}

	return RequestZone(*NavZones[NextZoneIndex], *NpcToMove);
}

void ANpcManager::AssignNpcToZone(AAIController& Controller, ANavZone& Zone)
{
	NpcZoneAssignment[&Controller] = &Zone;
	RequestingControllers.Remove(&Controller);
	Controller.OnDestroyed.AddDynamic(this, &ANpcManager::OnControllerDestroyed);
}

TArray<AAIController*> ANpcManager::GetNpcsInZone(ANavZone& Zone) const
{
	TArray<AAIController*> NpcsInZone;

	for (auto& Npc : NpcZoneAssignment)
	{
		if (Npc.Value == &Zone)
		{
			if (Npc.Key != nullptr)
			{
				NpcsInZone.Add(Npc.Key);
			}
		}
	}

	return NpcsInZone;
}

ANavZone* ANpcManager::GetZoneForNpc(AAIController& Controller) const
{
	ANavZone* ClosestZone = nullptr;

	if (APawn* const Pawn = Controller.GetPawn())
	{
		const FVector Location = Pawn->GetActorLocation();
		float		  ShortestDistance = 999999.f;

		for (auto& Zone : NavZones)
		{
			if (Zone)
			{
				const float Distance = FVector::Dist(Location, Zone->GetActorLocation());
				if (Distance < ShortestDistance)
				{
					ClosestZone = Zone;
					ShortestDistance = Distance;
				}
			}
		}
	}

	return ClosestZone;
}

ANavZone* ANpcManager::GetNpcAssignedZone(AAIController& Controller) const
{
	if (NpcZoneAssignment.Contains(&Controller))
	{
		return NpcZoneAssignment[&Controller];
	}
	return nullptr;
}

void ANpcManager::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (Instance == nullptr)
	{
		Instance = this;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("More than one Npc Manager exists in the level!"));
	}
}

void ANpcManager::OnControllerDestroyed(AActor* DestroyedActor)
{
	if (AAIController* const Controller = Cast<AAIController>(DestroyedActor))
	{
		ANavZone* const AssignedZone = NpcZoneAssignment[Controller];

		if (NpcZoneAssignment.Contains(Controller))
		{
			NpcZoneAssignment.Remove(Controller);
		}

		if (NpcRoles.Contains(Controller))
		{
			NpcRoles.Remove(Controller);
		}

		if (AssignedZone)
		{
			RecalculateZoneAssignments(*AssignedZone);
		}
	}
}

void ANpcManager::RecalculateZoneAssignments(ANavZone& NavZone)
{
	const int	NpcsInZone = GetNpcsInZone(NavZone).Num();
	const int32 CurrentZoneIndex = NavZones.Find(&NavZone);

	if (NpcsInZone < NavZone.GetMinimumNpcs())
	{
		for (int i = NavZones.Num() - 1; i >= 0; --i)
		{
			if (ANavZone* const OtherNavZone = NavZones[i])
			{
				if (OtherNavZone != &NavZone)
				{
					const int NpcsInOtherZone = GetNpcsInZone(*OtherNavZone).Num();
					if (NpcsInOtherZone > OtherNavZone->GetMinimumNpcs())
					{
						if (ShuffleNpc(*OtherNavZone, i < CurrentZoneIndex))
						{
							return;
						}
					}
				}
			}
		}
	}
}

bool ANpcManager::NpcHasRole(AAIController& Controller, const ENpcRole NpcRole) const
{
	if (NpcRoles.Contains(&Controller))
	{
		return NpcRoles[&Controller] & (uint8)NpcRole;
	}

	return false;
}

void ANpcManager::RequestRole(AAIController& Controller, const ENpcRole NpcRole)
{
	if (GetNpcRoleCount(NpcRole) >= RoleLimits[NpcRole])
	{
		return;
	}

	ForceRole(Controller, NpcRole);
}

void ANpcManager::ReleaseRole(AAIController& Controller, const ENpcRole NpcRole)
{
	if (NpcRoles.Contains(&Controller))
	{
		NpcRoles[&Controller] &= ~(uint8)NpcRole;
	}
}

uint32 ANpcManager::GetNpcRoleCount(const ENpcRole NpcRole) const
{
	uint32 Count = 0;

	for (auto& Npc : NpcRoles)
	{
		if (Npc.Value & (uint8)NpcRole)
		{
			++Count;
		}
	}

	return Count;
}

void ANpcManager::FindBestFlanker()
{
	TSharedRef<float>		   BestScore = MakeShared<float>(0);
	TSharedRef<int32>		   QueriesCompleted = MakeShared<int32>(0);
	TSharedRef<AAIController*> BestController = MakeShared<AAIController*>(nullptr);
	if (!bFindingFlanker && FlankingQuery)
	{
		UE_LOG(LogTemp, Display, TEXT("Finding Flanker"));

		bFindingFlanker = true;
		for (AAIController* Controller : NpcControllers)
		{
			if (Controller->GetPawn())
			{
				TSharedRef<AAIController*> ControllerRef = MakeShared<AAIController*>(Controller);
				FEnvQueryRequest		   FlankingRequest(FlankingQuery, Controller->GetPawn());
				FQueryFinishedSignature	   QueryFinishedDelegate;
				QueryFinishedDelegate.BindLambda([this, BestScore, QueriesCompleted, BestController, ControllerRef](TSharedPtr<FEnvQueryResult> QueryResult) mutable {
					++(*QueriesCompleted);

					if (QueryResult)
					{
						const float Score = QueryResult->GetItemScore(0);
						if (Score > *BestScore)
						{
							*BestScore = Score;
							*BestController = *ControllerRef;
						}
					}

					if (*QueriesCompleted >= NpcControllers.Num())
					{
						if (*BestController)
						{
							ForceRole(**BestController, ENpcRole::Flanker);
						}

						bFindingFlanker = false;
					}
				});

				FlankingRequest.Execute(EEnvQueryRunMode::Type::SingleResult, QueryFinishedDelegate);
			}
			else
			{
				// Incase we have controllers that don't have a pawn
				++(*QueriesCompleted);
			}
		}
	}
}

void ANpcManager::ForceRole(AAIController& Controller, const ENpcRole NpcRole)
{
	if (GetNpcRoleCount(NpcRole) >= RoleLimits[NpcRole])
	{
		// Release the role from the first NPC with the role
		for (auto& Npc : NpcRoles)
		{
			if (Npc.Key && NpcHasRole(*Npc.Key, NpcRole))
			{
				ReleaseRole(*Npc.Key, NpcRole);
				break;
			}
		}
	}

	if (NpcRoles.Contains(&Controller))
	{
		NpcRoles[&Controller] |= (uint8)NpcRole;
	}
	else
	{
		NpcRoles.Add(&Controller, (uint8)NpcRole);
	}
}

ANpcManager* ANpcManager::Instance;