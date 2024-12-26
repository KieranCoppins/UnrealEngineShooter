// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseNpcController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Perception/AIPerceptionComponent.h"
#include "NpcManager.h"
#include "CustomNavArea.h"
#include "Perception/AISense_Sight.h"
#include "AI/Navigation/NavigationRelevantData.h"
#include "NavigationSystem.h"
#include "NavMesh/RecastNavMesh.h"
#include "Kismet/GameplayStatics.h"
#include "NavZone.h"
#include "NPCModule.h"
#include "Components/BrushComponent.h"

ABaseNpcController::ABaseNpcController()
{
	BrainComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("BehaviourTreeComponent"));
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComponent"));
	AccuracyComponent = CreateDefaultSubobject<UNpcAccuracyComponent>(TEXT("AccuracyComponent"));

	EquippedWeaponKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ABaseNpcController, EquippedWeaponKey), AWeaponBase::StaticClass());
	EnemyTargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ABaseNpcController, EnemyTargetActorKey), AActor::StaticClass());
	SharedStimuliKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ABaseNpcController, SharedStimuliKey), USharedStimulusContainer::StaticClass());
}

void ABaseNpcController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (ANpcManager* Manager = ANpcManager::GetInstance())
	{
		Manager->RegisterController(this);
	}

	if (ABaseCharacter* PossessedCharacter = Cast<ABaseCharacter>(InPawn))
	{
		ControlledCharacter = PossessedCharacter;

		// Subscribe to character events
		PossessedCharacter->OnWeaponEquip.AddDynamic(this, &ABaseNpcController::OnWeaponEquipped);
		PossessedCharacter->OnWeaponHoster.AddDynamic(this, &ABaseNpcController::OnWeaponUnEquipped);
		PossessedCharacter->OnWeaponDrop.AddDynamic(this, &ABaseNpcController::OnWeaponUnEquipped);

		PossessedCharacter->GetRootComponent()->TransformUpdated.AddUFunction(this, FName("OnPossessedPawnMoved"));
	}

	if (PerceptionComponent)
	{
		PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ABaseNpcController::OnTargetPerceptionUpdated);
	}

	RunBehaviorTree(BehaviourTree);

	if (Blackboard)
	{
		if (!Blackboard->GetValueAsObject(SharedStimuliKey.SelectedKeyName))
		{
			Blackboard->SetValueAsObject(SharedStimuliKey.SelectedKeyName, NewObject<USharedStimulusContainer>());
		}
	}
}

void ABaseNpcController::OnUnPossess()
{
	if (ControlledCharacter)
	{
		ControlledCharacter->GetRootComponent()->TransformUpdated.RemoveAll(this);
	}

	Super::OnUnPossess();
	Destroy();
}

void ABaseNpcController::UpdateControlRotation(float DeltaTime, bool bUpdatePawn)
{
	// Using Unreal's base impl but removing the pitch check, if I set focal point using a vector, I want it to look at the vector!
	APawn* const MyPawn = GetPawn();
	if (MyPawn)
	{
		FRotator NewControlRotation = GetControlRotation();

		// Look toward focus
		const FVector FocalPoint = GetFocalPoint();
		if (FAISystem::IsValidLocation(FocalPoint))
		{
			NewControlRotation = (FocalPoint - MyPawn->GetPawnViewLocation()).Rotation();
		}
		else if (bSetControlRotationFromPawnOrientation)
		{
			NewControlRotation = MyPawn->GetActorRotation();
		}

		SetControlRotation(NewControlRotation);

		if (bUpdatePawn)
		{
			const FRotator CurrentPawnRotation = MyPawn->GetActorRotation();

			if (CurrentPawnRotation.Equals(NewControlRotation, 1e-3f) == false)
			{
				MyPawn->FaceRotation(NewControlRotation, DeltaTime);
			}
		}
	}
}

void ABaseNpcController::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	TeamId = (EGameTeam)NewTeamID.GetId();
}

bool ABaseNpcController::ShootAt(const FVector& Location)
{
	if (ensureAlways(ControlledCharacter) && ensureAlways(AccuracyComponent))
	{
		const FVector2D RandomCirclePoint = FMath::RandPointInCircle(AccuracyComponent->GetAccuracy());
		const FVector	TargetDirection = (Location - ControlledCharacter->GetActorLocation()).GetSafeNormal();

		// Transform RandomCirclePoint so that it's in the same plane as the target direction
		FVector TransformedPoint = FVector(TargetDirection.X * RandomCirclePoint.X, TargetDirection.Y * RandomCirclePoint.X, RandomCirclePoint.Y);
		TransformedPoint = TransformedPoint.RotateAngleAxis(90.f, FVector::UpVector);

		// Shoot past the location to account for character depth
		return ControlledCharacter->Shoot(Location + (TargetDirection * 50.f) + TransformedPoint);
	}
	return false;
}

bool ABaseNpcController::Reload()
{
	if (ensureAlways(ControlledCharacter))
	{
		return ControlledCharacter->Reload();
	}
	return false;
}

void ABaseNpcController::Aim(bool bAim)
{
	if (ensureAlways(ControlledCharacter))
	{
		ControlledCharacter->Aim(bAim);
	}
}

void ABaseNpcController::SetCrouchOverride(const ECrouchState CrouchState)
{
	CrouchOverride = CrouchState;
	switch (CrouchState)
	{
		case ECrouchState::Crouching:
			ControlledCharacter->Crouch();
			break;
		case ECrouchState::Standing:
			ControlledCharacter->UnCrouch();
			break;
	}
}

bool ABaseNpcController::ThrowGrenade(const FVector& TargetLocation)
{
	if (ensureAlways(ControlledCharacter))
	{
		FVector GrenadeVelocity;
		if (CalculateGrenadeVelocityToHitLocation(GrenadeVelocity, TargetLocation))
		{

			ControlledCharacter->ThrowGrenade(GrenadeVelocity);
			return true;
		}
	}
	return false;
}

bool ABaseNpcController::CalculateGrenadeVelocityToHitLocation(FVector& OutVelocity, const FVector& TargetLocation) const
{
	if (ensureAlways(ControlledCharacter))
	{
		const FVector Direction = TargetLocation - ControlledCharacter->GetGrenadeThrowFromLocation();
		const float	  Gravity = GetWorld()->GetGravityZ();

		const float Time = CalculateGrenadeThrowTime(TargetLocation);

		if (Time < 0)
		{
			return false;
		}

		// Calculate the final direction multiplied by our constant muzzle velocity
		OutVelocity = ((Direction * 2 - FVector(0, 0, Gravity) * (Time * Time)) / (2 * GrenadeThrowForce * Time)) * GrenadeThrowForce;

		return true;
	}

	return false;
}

float ABaseNpcController::CalculateGrenadeThrowTime(const FVector& TargetLocation) const
{
	if (ensureAlways(ControlledCharacter))
	{
		const FVector Direction = TargetLocation - ControlledCharacter->GetGrenadeThrowFromLocation();
		const float	  Gravity = GetWorld()->GetGravityZ();

		const float A = Gravity * Gravity;
		const float B = -4 * (FVector::DotProduct(FVector(0, 0, Gravity), Direction) + GrenadeThrowForce * GrenadeThrowForce);
		const float C = Direction.SizeSquared();

		// Check for no real solutions
		const float Exponent = B * B - 4 * A * C;
		if (Exponent < 0)
		{
			return -1.f;
		}

		// Calculate the two solutions for this quadratic equation
		const float Time0 = FMath::Sqrt((-B + FMath::Sqrt(Exponent)) / (2 * A));
		const float Time1 = FMath::Sqrt((-B - FMath::Sqrt(Exponent)) / (2 * A));

		const FVector Velocity0 = ((Direction * 2 - FVector(0, 0, Gravity) * (Time0 * Time0)) / (2 * GrenadeThrowForce * Time0)) * GrenadeThrowForce;
		const FVector Velocity1 = ((Direction * 2 - FVector(0, 0, Gravity) * (Time1 * Time1)) / (2 * GrenadeThrowForce * Time1)) * GrenadeThrowForce;

		// Setup params
		const float DistanceError = 200.f;

		FPredictProjectilePathParams Params;
		FPredictProjectilePathResult Result;
		Params.StartLocation = ControlledCharacter->GetGrenadeThrowFromLocation();
		Params.SimFrequency = 15.f;
		Params.MaxSimTime = 5.f;
		Params.bTraceWithCollision = true;
		Params.bTraceWithChannel = true;
		Params.TraceChannel = ECC_Visibility;
		Params.ProjectileRadius = 8.f;

		// Check if Velocity0 will hit the target via ray trace
		if (Time0 > 0)
		{
			Params.LaunchVelocity = Velocity0;
			UGameplayStatics::PredictProjectilePath(GetWorld(), Params, Result);

			if (FVector::Dist(Result.LastTraceDestination.Location, TargetLocation) < DistanceError)
			{
				return Time0;
			}
		}

		// Check if Velocity1 will hit the target via ray trace
		if (Time1 > 0)
		{
			Result.Reset();
			Params.LaunchVelocity = Velocity1;
			UGameplayStatics::PredictProjectilePath(GetWorld(), Params, Result);

			if (FVector::Dist(Result.LastTraceDestination.Location, TargetLocation) < DistanceError)
			{
				return Time1;
			}
		}
	}
	return -1.f;
}

AActor* ABaseNpcController::GetTarget() const
{
	if (Blackboard)
	{
		return Cast<AActor>(Blackboard->GetValueAsObject(EnemyTargetActorKey.SelectedKeyName));
	}
	return nullptr;
}

const FSharedStimulus* ABaseNpcController::GetLatestStimulusData(AActor* Actor) const
{
	if (Blackboard)
	{
		if (USharedStimulusContainer* Container = Cast<USharedStimulusContainer>(Blackboard->GetValueAsObject(SharedStimuliKey.SelectedKeyName)))
		{
			return Container->GetStimulus(Actor);
		}
	}
	return nullptr;
}

void ABaseNpcController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor)
	{
		return;
	}

	if (Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			if (Blackboard)
			{
				if (USharedStimulusContainer* Container = Cast<USharedStimulusContainer>(Blackboard->GetValueAsObject(SharedStimuliKey.SelectedKeyName)))
				{
					Container->Add(FSharedStimulus(this, Actor));
				}

				// If we don't already have a target, set one.
				if (!GetTarget())
				{
					Blackboard->SetValueAsObject(EnemyTargetActorKey.SelectedKeyName, Actor);
				}
			}
		}
	}
}

void ABaseNpcController::OnWeaponEquipped(AWeaponBase* Weapon)
{
	if (Blackboard)
	{
		Blackboard->SetValueAsObject(EquippedWeaponKey.SelectedKeyName, Weapon);
	}
}

void ABaseNpcController::OnWeaponUnEquipped(AWeaponBase* Weapon)
{
	if (Blackboard)
	{
		Blackboard->SetValueAsObject(EquippedWeaponKey.SelectedKeyName, nullptr);
	}
}

void ABaseNpcController::OnPossessedPawnMoved()
{
	if (CrouchOverride == ECrouchState::None)
	{
		check(ControlledCharacter);

		const FNavAgentProperties& NavProperties = GetNavAgentPropertiesRef();

		const UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
		check(NavSys);

		const ARecastNavMesh* RecastNavMesh = Cast<ARecastNavMesh>(NavSys->GetNavDataForProps(NavProperties));

		// Sometimes recast nav mesh is null if we exit PIE
		if (!ensure(RecastNavMesh))
		{
			return;
		}

		NavNodeRef	  NavPoly = RecastNavMesh->FindNearestPoly(ControlledCharacter->GetActorLocation(), NavProperties.GetExtent());
		uint32		  AreaId = RecastNavMesh->GetPolyAreaID(NavPoly);
		const UClass* AreaClass = RecastNavMesh->GetAreaClass(AreaId);

		if (AreaClass)
		{
			if (const UCustomNavArea* NavArea = Cast<UCustomNavArea>(AreaClass->GetDefaultObject()))
			{
				switch (NavArea->CrouchState)
				{
					case ECrouchState::Crouching:
						ControlledCharacter->Crouch();
						break;
					case ECrouchState::Standing:
						ControlledCharacter->UnCrouch();
						break;
				}
			}
			else
			{
				// We are default area, we should stand
				ControlledCharacter->UnCrouch();
			}
		}
	}
}

UBlackboardData* ABaseNpcController::GetBlackboardAsset() const
{
	if (BehaviourTree && BehaviourTree->BlackboardAsset)
	{
		return BehaviourTree->BlackboardAsset;
	}

	return nullptr;
}

#if ENABLE_VISUAL_LOG
void ABaseNpcController::GrabDebugSnapshot(FVisualLogEntry* Snapshot) const
{
	IVisualLoggerDebugSnapshotInterface::GrabDebugSnapshot(Snapshot);

	if (ANavZone* AssignedZone = ANpcManager::GetInstance()->GetNpcAssignedZone(*this))
	{
		if (ControlledCharacter)
		{
			FBox AABB = AssignedZone->GetBounds().GetBox();
			Snapshot->AddArrow(ControlledCharacter->GetActorLocation(), AssignedZone->GetActorLocation(), "LogNpc", ELogVerbosity::Verbose, FColor::Green);
			Snapshot->AddBox(AABB, FTransform::Identity.ToMatrixNoScale(), "LogNpc", ELogVerbosity::Verbose, FColor::Green, TEXT("Assigned Zone"));
		}
	}
}
#endif

void ABaseNpcController::SetTarget(AActor* const Actor)
{
	if (Blackboard)
	{
		Blackboard->SetValueAsObject(EnemyTargetActorKey.SelectedKeyName, Actor);
	}
}
