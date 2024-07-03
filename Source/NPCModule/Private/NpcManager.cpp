// Fill out your copyright notice in the Description page of Project Settings.

#include "NpcManager.h"
#include "NavZone.h"
#include "AIController.h"

// Sets default values
ANpcManager::ANpcManager()
{
	PrimaryActorTick.bCanEverTick = false;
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
		if (Npc.second == &Zone)
		{
			if (Npc.first != nullptr)
			{
				NpcsInZone.Add(Npc.first);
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
	if (NpcZoneAssignment.contains(&Controller))
	{
		return NpcZoneAssignment.at(&Controller);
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

		if (NpcZoneAssignment.find(Controller) != NpcZoneAssignment.end())
		{
			NpcZoneAssignment.erase(Controller);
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

ANpcManager* ANpcManager::Instance;