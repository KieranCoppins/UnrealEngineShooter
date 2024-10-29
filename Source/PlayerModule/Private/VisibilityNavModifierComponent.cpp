// Fill out your copyright notice in the Description page of Project Settings.

#include "VisibilityNavModifierComponent.h"
#include "BaseCharacter.h"
#include "BasePlayerController.h"
#include "Camera/CameraComponent.h"
#include "AI/Navigation/NavigationRelevantData.h"
#include "NavigationSystem.h"
#include "NavMesh/RecastNavMesh.h"

void UVisibilityNavModifierComponent::CalculateBounds() const
{
	const ABasePlayerController* const OwningController = Cast<ABasePlayerController>(GetOwner());
	check(OwningController);

	const ABaseCharacter* const PossessedCharacter = Cast<ABaseCharacter>(OwningController->GetPawn());
	if (PossessedCharacter)
	{
		Bounds = FBox(PossessedCharacter->GetActorLocation(), PossessedCharacter->GetActorLocation()).ExpandBy(FVector(10000, 10000, 1000));
	}
	else
	{
		// We have died
		Bounds = FBox(FVector::ZeroVector, FVector::ZeroVector);
	}
}

void UVisibilityNavModifierComponent::GetNavigationData(FNavigationRelevantData& Data) const
{
	const ABasePlayerController* const OwningController = Cast<ABasePlayerController>(GetOwner());
	check(OwningController);
	check(OwningController->PlayerCameraManager);

	if (!OwningController->GetPawn())
	{
		// The controller may still be alive but the pawn has been destroyed
		return;
	}

	FVector CameraLocation = OwningController->PlayerCameraManager->GetCameraLocation();

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	check(NavSys);

	/*
	//////////////////////////////////////////////////////////////////////////
	// NavMesh Intersection Implementation - 14ms on game thread?! Shocking

	FVector		  CameraForward = OwningController->PlayerCameraManager->GetCameraRotation().Vector();
	CameraForward.Z = 0;
	CameraForward.Normalize();

	FVector CameraRight = CameraForward.RotateAngleAxis(90, FVector::UpVector);

	const float FieldOfView = OwningController->PlayerCameraManager->GetFOVAngle() / 2.f;

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	check(NavSys);

	const ARecastNavMesh* RecastNavMesh = Cast<ARecastNavMesh>(NavSys->GetDefaultNavDataInstance(FNavigationSystem::DontCreate));
	check(RecastNavMesh);


	FNavLocation	   NavLocation;
	TArray<NavNodeRef> NavPolys;
	const FVector	   QueryExtent(10000, 10000, 500);

	NavSys->ProjectPointToNavigation(OwningController->PlayerCameraManager->GetCameraLocation(), NavLocation, QueryExtent, RecastNavMesh);
	RecastNavMesh->GetPolysWithinPathingDistance(NavLocation.Location, 10000, NavPolys);

	TArray<FNavigationWallEdge> Edges;

	for (const NavNodeRef& Poly : NavPolys)
	{
		FVector Center;
		RecastNavMesh->GetPolyCenter(Poly, Center);

		FVector DirectionToCenter = (Center - CameraLocation).GetSafeNormal();
		DirectionToCenter.Z = 0;
		DirectionToCenter.Normalize();
		float DotProduct = FVector::DotProduct(DirectionToCenter, CameraForward);

		// Calculate angle between the camera forward and the direction to the vertex
		float Angle = FMath::Acos(DotProduct);

		if (Angle * (180 / PI) <= FieldOfView)
		{
			TArray<FNavigationWallEdge> WallEdges;
			// Search for walls within the poly and just outside
			if (RecastNavMesh->FindEdges(Poly, Center, RecastNavMesh->TileSizeUU + 100.f, FSharedConstNavQueryFilter(), WallEdges))
			{
				for (FNavigationWallEdge& WallEdge : WallEdges)
				{
					float StartDotProduct = FVector::DotProduct(WallEdge.Start, CameraForward);
					float EndDotProduct = FVector::DotProduct(WallEdge.End, CameraForward);

					float StartAngle = FMath::Acos(StartDotProduct);
					float EndAngle = FMath::Acos(EndDotProduct);

					if (StartAngle * (180 / PI) <= FieldOfView)
					{
						Edges.Add(WallEdge);
					}

					if (EndAngle * (180 / PI) <= FieldOfView)
					{
						Edges.Add(WallEdge);
					}
				}
			}
		}
	}

	TArray<FVector> Vertices;
	const float		EdgeDistThreshold = 0.1f;

	for (const FNavigationWallEdge& HostEdge : Edges)
	{
		int32 StartIntersections = 0;
		int32 EndIntersections = 0;

		for (const FNavigationWallEdge& TestEdge : Edges)
		{
			if (FVector::DistSquaredXY(HostEdge.Start, TestEdge.Start) < EdgeDistThreshold || FVector::DistSquaredXY(HostEdge.Start, TestEdge.End) < EdgeDistThreshold || FVector::DistSquaredXY(HostEdge.End, TestEdge.Start) < EdgeDistThreshold || FVector::DistSquaredXY(HostEdge.End, TestEdge.End) < EdgeDistThreshold)
			{
				continue;
			}

			FVector Intersection;
			if (FMath::SegmentIntersection2D(HostEdge.Start, CameraLocation, TestEdge.Start, TestEdge.End, Intersection))
			{
				StartIntersections++;
			}

			if (FMath::SegmentIntersection2D(HostEdge.End, CameraLocation, TestEdge.Start, TestEdge.End, Intersection))
			{
				EndIntersections++;
			}
		}

		if (StartIntersections == 0)
		{
			Vertices.Add(HostEdge.Start);
		}

		if (EndIntersections == 0)
		{
			Vertices.Add(HostEdge.End);
		}
	}

	Vertices.Sort([&CameraRight](const FVector& A, const FVector& B) {
		return FVector::DotProduct(A, CameraRight) < FVector::DotProduct(B, CameraRight);
	});

	TArray<FVector> Hull;
	Hull.SetNum(6);

	for (int32 i = 0; i < Vertices.Num() - 1; i++)
	{
		const FVector& Start = Vertices[i];
		const FVector& End = Vertices[(i + 1)];

		Hull.Reset(6);

		Hull.EmplaceAt(0, Start);
		Hull.EmplaceAt(1, End);
		Hull.EmplaceAt(2, CameraLocation + FVector(0, 0, -500));

		Hull.EmplaceAt(3, Start + FVector(0, 0, 1000));
		Hull.EmplaceAt(4, End + FVector(0, 0, 1000));
		Hull.EmplaceAt(5, CameraLocation + FVector(0, 0, 500));

		const FAreaNavModifier NavModifier(Hull, ENavigationCoordSystem::Type::Unreal, FTransform::Identity, AreaClass);
		Data.Modifiers.Add(NavModifier);
	}
	*/

	//////////////////////////////////////////////////////////////////////////
	// RAYCAST IMPLEMENTATION - 2.8ms on game thread with 90 rays

	TArray<FVector> NearHull;
	NearHull.SetNum(3);

	TArray<FVector> FarHull;
	FarHull.SetNum(4);

	int32 ViewportSizeX, ViewportSizeY;
	OwningController->GetViewportSize(ViewportSizeX, ViewportSizeY);

	const float VerticalMidPoint = ViewportSizeY / 2.f;
	const float SampleStep = static_cast<float>(ViewportSizeX) / Samples;
	FVector		PreviousFarHit, PreviousNearHit;

	FNavLocation CameraProjectedNavLocation;
	if (NavSys->ProjectPointToNavigation(OwningController->GetPawn()->GetActorLocation(), CameraProjectedNavLocation))
	{
		CameraLocation.Z = CameraProjectedNavLocation.Location.Z;
	}

	for (int32 i = 0; i < Samples; i++)
	{
		FVector Start, FarDirection;
		OwningController->DeprojectScreenPositionToWorld(i * SampleStep, VerticalMidPoint, Start, FarDirection);

		Start.Z = OwningController->GetPawn()->GetActorLocation().Z + 50.f;

		// We only want to project in the XY plane - too many considerations for full 3d visibility detection currently
		FarDirection.Z = 0;
		FarDirection.Normalize();

		const FVector NearDirection = FarDirection.RotateAngleAxis(-2.5, FVector::CrossProduct(FarDirection, FVector::UpVector));

		const FVector FarEnd = Start + (FarDirection * 10000);
		const FVector NearEnd = Start + (NearDirection * 10000);
		FVector		  EndFarHit, EndNearHit;

		FHitResult			  HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(OwningController->GetPawn());

		if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, FarEnd, ECollisionChannel::ECC_Visibility, Params))
		{
			EndFarHit = HitResult.ImpactPoint;
		}
		else
		{
			EndFarHit = FarEnd;
		}

		if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, NearEnd, ECollisionChannel::ECC_Visibility, Params))
		{
			EndNearHit = HitResult.ImpactPoint;
		}
		else
		{
			// If this happens we must be looking off the edge of the world
			EndNearHit = EndFarHit;
		}

		EndNearHit.Z = CameraLocation.Z;
		EndFarHit.Z = CameraLocation.Z;

		if (i > 0)
		{
			NearHull[0] = PreviousNearHit;
			NearHull[1] = EndNearHit;
			NearHull[2] = CameraLocation;

			const FAreaNavModifier NearNavModifier(NearHull, ENavigationCoordSystem::Type::Unreal, FTransform::Identity, NearAreaClass);
			Data.Modifiers.Add(NearNavModifier);

			FarHull[0] = PreviousNearHit;
			FarHull[1] = EndNearHit;
			FarHull[2] = EndFarHit;
			FarHull[3] = PreviousFarHit;

			const FAreaNavModifier FarNavModifier(FarHull, ENavigationCoordSystem::Type::Unreal, FTransform::Identity, AreaClass);
			Data.Modifiers.Add(FarNavModifier);
		}

		PreviousFarHit = EndFarHit;
		PreviousNearHit = EndNearHit;
	}
}

void UVisibilityNavModifierComponent::BeginPlay()
{
	Super::BeginPlay();

	ABasePlayerController* const OwningController = Cast<ABasePlayerController>(GetOwner());
	check(OwningController);

	OwningController->GetOnNewPawnNotifier().AddUFunction(this, "OnPossessedPawnChanged");
}

void UVisibilityNavModifierComponent::OnPossessedPawnChanged(APawn* NewPawn)
{
	// If the controller is no longer possessing a pawn, we should not be relevant
	SetNavigationRelevancy(NewPawn != nullptr && NewPawn->IsValidLowLevel());
}
