// Fill out your copyright notice in the Description page of Project Settings.

#include "NpcManager.h"
#include "NavZone.h"
#include "EnvironmentQuery/EnvQuery.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "UEShooter54GameState.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"

// Sets default values
ANpcManager::ANpcManager()
{
	PrimaryActorTick.bCanEverTick = true;

	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
	SetRootComponent(ArrowComponent);

	BrainComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("BehaviourTreeComponent"));

	TimeSinceLastGrenadierKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ANpcManager, TimeSinceLastGrenadierKey));
	PlayerGeneralLocation.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ANpcManager, PlayerGeneralLocation));
	TimePlayerStationary.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ANpcManager, TimePlayerStationary));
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

		// Order NavZones by combat direction
		NavZones.Sort([this](const ANavZone& A, const ANavZone& B) {
			const FVector CombatVector = GetCombatVector();
			const float	  DotA = FVector::DotProduct(A.GetActorLocation() - GetActorLocation(), CombatVector);
			const float	  DotB = FVector::DotProduct(B.GetActorLocation() - GetActorLocation(), CombatVector);
			return DotA < DotB;
		});
	}
}

void ANpcManager::RegisterController(ABaseNpcController* const Controller)
{
	if (Controller)
	{
		UE_LOG(LogTemp, Display, TEXT("Registering Controller %s"), *Controller->GetName());
		NpcControllers.Add(TTuple<ABaseNpcController*, NpcControllerData>(Controller, NpcControllerData()));
		Controller->OnDestroyed.AddDynamic(this, &ANpcManager::OnControllerDestroyed);
	}
}

void ANpcManager::BeginPlay()
{
	Super::BeginPlay();

	if (BehaviourTree)
	{
		RunBehaviourTree(BehaviourTree);
	}
}

void ANpcManager::Tick(float DeltaTime)
{
	// Not happy checking this on tick, perhaps we can think of a good event to handle when to look for a flanker
	Super::Tick(DeltaTime);
	check(Blackboard);

	if (AUEShooter54GameState* const GameState = Cast<AUEShooter54GameState>(UGameplayStatics::GetGameState(GetWorld())))
	{
		if (GameState->GetCombatMode() == ECombatMode::Combat)
		{
			CombatTimer += DeltaTime;
		}
	}

	Blackboard->SetValueAsFloat(TimeSinceLastGrenadierKey.SelectedKeyName, Blackboard->GetValueAsFloat(TimeSinceLastGrenadierKey.SelectedKeyName) + DeltaTime);

	if (CombatTimer > 0)
	{
		// Track players location - as a single player game we can assume the first player controller is the player
		if (APlayerController* const PlayerController = GetWorld()->GetFirstPlayerController())
		{
			if (APawn* PlayerCharacter = PlayerController->GetPawn())
			{
				const FVector PlayerLocation = PlayerCharacter->GetActorLocation();

				if (FVector::Dist(PlayerLocation, Blackboard->GetValueAsVector(PlayerGeneralLocation.SelectedKeyName)) > StationaryPlayerRange)
				{
					Blackboard->SetValueAsVector(PlayerGeneralLocation.SelectedKeyName, PlayerLocation);
					Blackboard->SetValueAsFloat(TimePlayerStationary.SelectedKeyName, 0);
				}
				else
				{
					Blackboard->SetValueAsFloat(TimePlayerStationary.SelectedKeyName, Blackboard->GetValueAsFloat(TimePlayerStationary.SelectedKeyName) + DeltaTime);
				}
			}
		}
	}
	Blackboard->SetValueAsFloat(TimePlayerStationary.SelectedKeyName, Blackboard->GetValueAsFloat(TimePlayerStationary.SelectedKeyName) + DeltaTime);
}

FVector ANpcManager::GetCombatVector() const
{
	return GetActorForwardVector();
}

TArray<ABaseNpcController*> ANpcManager::GetNpcControllers() const
{
	TArray<ABaseNpcController*> Controllers;
	for (auto& Controller : NpcControllers)
	{
		Controllers.Add(Controller.Key);
	}
	return Controllers;
}

TArray<AActor*> ANpcManager::GetNpcs() const
{
	TArray<AActor*> Npcs;
	for (auto& Controller : NpcControllers)
	{
		if (Controller.Key)
		{
			Npcs.Add(Controller.Key->GetPawn());
		}
	}
	return Npcs;
}

bool ANpcManager::UseBlackboard(UBlackboardData* BlackboardAsset, UBlackboardComponent*& BlackboardComponent)
{
	if (BlackboardAsset == nullptr)
	{
		UE_VLOG(this, LogBehaviorTree, Log, TEXT("UseBlackboard: trying to use NULL Blackboard asset. Ignoring"));
		return false;
	}

	bool bSuccess = true;
	Blackboard = FindComponentByClass<UBlackboardComponent>();

	if (Blackboard == nullptr)
	{
		Blackboard = NewObject<UBlackboardComponent>(this, TEXT("BlackboardComponent"));
		REDIRECT_OBJECT_TO_VLOG(Blackboard, this);
		if (Blackboard != nullptr)
		{
			InitializeBlackboard(*Blackboard, *BlackboardAsset);
			Blackboard->RegisterComponent();
		}
	}
	else if (Blackboard->GetBlackboardAsset() == nullptr)
	{
		InitializeBlackboard(*Blackboard, *BlackboardAsset);
	}
	else if (Blackboard->GetBlackboardAsset() != BlackboardAsset)
	{
		// @todo this behavior should be opt-out-able.
		UE_VLOG(this, LogBehaviorTree, Log, TEXT("UseBlackboard: requested blackboard %s while already has %s instantiated. Forcing new BB."), *GetNameSafe(BlackboardAsset), *GetNameSafe(Blackboard->GetBlackboardAsset()));
		InitializeBlackboard(*Blackboard, *BlackboardAsset);
	}

	BlackboardComponent = Blackboard;

	return bSuccess;
}

bool ANpcManager::InitializeBlackboard(UBlackboardComponent& BlackboardComp, UBlackboardData& BlackboardAsset)
{
	check(BlackboardComp.GetOwner() == this);

	if (BlackboardComp.InitializeBlackboard(BlackboardAsset))
	{
		// find the "self" key and set it to our pawn
		const FBlackboard::FKey SelfKey = BlackboardAsset.GetKeyID(FBlackboard::KeySelf);
		if (SelfKey != FBlackboard::InvalidKey)
		{
			BlackboardComp.SetValue<UBlackboardKeyType_Object>(SelfKey, this);
		}
		return true;
	}
	return false;
}

UBlackboardData* ANpcManager::GetBlackboardAsset() const
{
	if (BehaviourTree && BehaviourTree->BlackboardAsset)
	{
		return BehaviourTree->BlackboardAsset;
	}

	return nullptr;
}

bool ANpcManager::RequestZone(ANavZone& Zone, ABaseNpcController& Controller)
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
	const int32					ZoneIndex = NavZones.Find(&Zone);
	TArray<ABaseNpcController*> NpcsInZone = GetNpcsInZone(Zone);
	if (NpcsInZone.Num() == 0)
	{
		return false;
	}

	TArray<ABaseNpcController*> AvailableNpcs;
	for (ABaseNpcController* Npc : NpcsInZone)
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

	ABaseNpcController* NpcToMove = AvailableNpcs[FMath::RandRange(0, AvailableNpcs.Num() - 1)];
	const int32			NextDirection = bPushUp ? 1 : -1;
	const int32			NextZoneIndex = ZoneIndex + NextDirection;
	if (NextZoneIndex < 0 || NextZoneIndex >= NavZones.Num())
	{
		return false;
	}

	return RequestZone(*NavZones[NextZoneIndex], *NpcToMove);
}

void ANpcManager::AssignNpcToZone(ABaseNpcController& Controller, ANavZone& Zone)
{
	NpcControllers[&Controller].Zone = &Zone;
	RequestingControllers.Remove(&Controller);
}

TArray<ABaseNpcController*> ANpcManager::GetNpcsInZone(ANavZone& Zone) const
{
	TArray<ABaseNpcController*> NpcsInZone;

	for (auto& Npc : NpcControllers)
	{
		if (Npc.Value.Zone == &Zone)
		{
			if (Npc.Key != nullptr)
			{
				NpcsInZone.Add(Npc.Key);
			}
		}
	}

	return NpcsInZone;
}

ANavZone* ANpcManager::GetZoneForNpc(ABaseNpcController& Controller) const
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

ANavZone* ANpcManager::GetNpcAssignedZone(const ABaseNpcController& Controller) const
{
	if (NpcControllers.Contains(&Controller))
	{
		return NpcControllers[&Controller].Zone;
	}
	return nullptr;
}

TArray<ABaseNpcController*> ANpcManager::GetUnassignedNpcs() const
{
	TArray<ABaseNpcController*> UnassignedNpcs;

	for (auto& Npc : NpcControllers)
	{
		if (Npc.Value.Zone == nullptr)
		{
			UnassignedNpcs.Add(Npc.Key);
		}
	}

	return UnassignedNpcs;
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

bool ANpcManager::RunBehaviourTree(UBehaviorTree* BTAsset)
{
	// @todo: find BrainComponent and see if it's BehaviorTreeComponent
	// Also check if BTAsset requires BlackBoardComponent, and if so
	// check if BB type is accepted by BTAsset.
	// Spawn BehaviorTreeComponent if none present.
	// Spawn BlackBoardComponent if none present, but fail if one is present but is not of compatible class
	if (BTAsset == NULL)
	{
		UE_VLOG(this, LogBehaviorTree, Warning, TEXT("RunBehaviorTree: Unable to run NULL behavior tree"));
		return false;
	}

	bool bSuccess = true;

	// see if need a blackboard component at all
	UBlackboardComponent* BlackboardComp = Blackboard;
	if (BTAsset->BlackboardAsset && (Blackboard == nullptr || Blackboard->IsCompatibleWith(BTAsset->BlackboardAsset) == false))
	{
		bSuccess = UseBlackboard(BTAsset->BlackboardAsset, BlackboardComp);
	}

	if (bSuccess)
	{
		UBehaviorTreeComponent* BTComp = Cast<UBehaviorTreeComponent>(BrainComponent);
		if (BTComp == NULL)
		{
			UE_VLOG(this, LogBehaviorTree, Log, TEXT("RunBehaviorTree: spawning BehaviorTreeComponent.."));

			BTComp = NewObject<UBehaviorTreeComponent>(this, TEXT("BTComponent"));
			BTComp->RegisterComponent();
			REDIRECT_OBJECT_TO_VLOG(BTComp, this);
		}

		// make sure BrainComponent points at the newly created BT component
		BrainComponent = BTComp;

		check(BTComp != NULL);
		BTComp->StartTree(*BTAsset, EBTExecutionMode::Looped);
	}

	return bSuccess;
}

void ANpcManager::OnControllerDestroyed(AActor* DestroyedActor)
{
	if (ABaseNpcController* const Controller = Cast<ABaseNpcController>(DestroyedActor))
	{
		if (NpcControllers.Contains(Controller))
		{
			NpcControllerData Data = NpcControllers[Controller];
			NpcControllers.Remove(Controller);
			if (Data.Zone)
			{
				RecalculateZoneAssignments(*Data.Zone);
			}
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

bool ANpcManager::NpcHasRole(ABaseNpcController& Controller, const ENpcRole NpcRole) const
{
	if (NpcControllers.Contains(&Controller))
	{
		return NpcControllers[&Controller].Roles & (uint8)NpcRole;
	}

	return false;
}

void ANpcManager::RequestRole(ABaseNpcController& Controller, const ENpcRole NpcRole, bool bForceSuccess)
{
	if (!bForceSuccess && GetNpcRoleCount(NpcRole) >= RoleLimits[NpcRole])
	{
		return;
	}

	ForceRole(Controller, NpcRole);
}

void ANpcManager::ReleaseRole(ABaseNpcController& Controller, const ENpcRole NpcRole)
{
	if (NpcControllers.Contains(&Controller))
	{
		NpcControllers[&Controller].Roles &= ~(uint8)NpcRole;
	}
}

uint32 ANpcManager::GetNpcRoleCount(const ENpcRole NpcRole) const
{
	uint32 Count = 0;

	for (auto& Npc : NpcControllers)
	{
		if (Npc.Value.Roles & (uint8)NpcRole)
		{
			++Count;
		}
	}

	return Count;
}

bool ANpcManager::RoleInLimits(const ENpcRole NpcRole) const
{
	return GetNpcRoleCount(NpcRole) < RoleLimits[NpcRole];
}

int32 ANpcManager::GetNpcCount() const
{
	return NpcControllers.Num();
}

void ANpcManager::FindBestFlanker()
{
	TSharedRef<float>				BestScore = MakeShared<float>(0);
	TSharedRef<int32>				QueriesCompleted = MakeShared<int32>(0);
	TSharedRef<ABaseNpcController*> BestController = MakeShared<ABaseNpcController*>(nullptr);
	if (!bFindingFlanker && FlankingQuery)
	{
		bFindingFlanker = true;
		for (auto& Controller : NpcControllers)
		{
			if (Controller.Key->GetPawn())
			{
				TSharedRef<ABaseNpcController*> ControllerRef = MakeShared<ABaseNpcController*>(Controller.Key);
				FEnvQueryRequest				FlankingRequest(FlankingQuery, Controller.Key->GetPawn());
				FQueryFinishedSignature			QueryFinishedDelegate;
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

void ANpcManager::FindBestPusher()
{
	// The best pusher is one that:
	// - Is closest to the target
	// - Not a flanker

	const AActor* const TargetActor = Cast<AActor>(Blackboard->GetValueAsObject(EnemyTargetActorKey.SelectedKeyName));
	if (!TargetActor)
	{
		return;
	}

	ABaseNpcController* BestController = nullptr;
	float				BestDistance = 999999.f;

	for (auto& Controller : NpcControllers)
	{
		check(Controller.Key);
		check(Controller.Key->GetPawn());

		if (Controller.Key->GetPawn() && !NpcHasRole(*Controller.Key, ENpcRole::Flanker))
		{
			const float Distance = FVector::Dist(Controller.Key->GetPawn()->GetActorLocation(), TargetActor->GetActorLocation());
			if (Distance < BestDistance)
			{
				BestDistance = Distance;
				BestController = Controller.Key;
			}
		}
	}

	if (BestController)
	{
		ForceRole(*BestController, ENpcRole::Pusher);
	}
}

void ANpcManager::FindBestGrenadier(const FVector& TargetLocation)
{
	float				BestTime = -1.f;
	ABaseNpcController* BestController = nullptr;
	for (auto& Npc : NpcControllers)
	{
		if (Npc.Key)
		{
			const float ThrowTime = Npc.Key->CalculateGrenadeThrowTime(TargetLocation);
			if ((BestTime < 0 || ThrowTime < BestTime) && ThrowTime > 0)
			{
				BestTime = ThrowTime;
				BestController = Npc.Key;
			}
		}
	}

	if (BestController)
	{
		ForceRole(*BestController, ENpcRole::Grenadier);
		Blackboard->SetValueAsFloat(TimeSinceLastGrenadierKey.SelectedKeyName, 0);
	}
}

void ANpcManager::ForceRole(ABaseNpcController& Controller, const ENpcRole NpcRole)
{
	if (GetNpcRoleCount(NpcRole) >= RoleLimits[NpcRole])
	{
		// Release the role from the first NPC with the role
		for (auto& Npc : NpcControllers)
		{
			if (Npc.Key && NpcHasRole(*Npc.Key, NpcRole))
			{
				ReleaseRole(*Npc.Key, NpcRole);
				break;
			}
		}
	}

	NpcControllers[&Controller].Roles |= (uint8)NpcRole;
}

ANpcManager* ANpcManager::Instance;