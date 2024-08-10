// Fill out your copyright notice in the Description page of Project Settings.

#include "VisibilityNavModifierComponent.h"
#include "BaseCharacter.h"
#include "BasePlayerController.h"
#include "Camera/CameraComponent.h"
#include "AI/Navigation/NavigationRelevantData.h"

void UVisibilityNavModifierComponent::CalculateBounds() const
{
	const ABasePlayerController* const OwningController = Cast<ABasePlayerController>(GetOwner());
	check(OwningController);

	const ABaseCharacter* const PossessedCharacter = Cast<ABaseCharacter>(OwningController->GetPawn());
	check(PossessedCharacter);

	Bounds = FBox(PossessedCharacter->GetActorLocation(), PossessedCharacter->GetActorLocation()).ExpandBy(FVector(10000, 10000, 1000));
}

void UVisibilityNavModifierComponent::GetNavigationData(FNavigationRelevantData& Data) const
{
	const ABasePlayerController* const OwningController = Cast<ABasePlayerController>(GetOwner());
	check(OwningController);
	check(OwningController->PlayerCameraManager);

	const FVector CameraLocation = OwningController->PlayerCameraManager->GetCameraLocation();

	TArray<FVector> Hull;
	Hull.SetNum(6);
	int32 ViewportSizeX, ViewportSizeY;
	OwningController->GetViewportSize(ViewportSizeX, ViewportSizeY);

	const float VerticalMidPoint = ViewportSizeY / 2.f;
	const float SampleStep = static_cast<float>(ViewportSizeX) / Samples;
	FVector		PreviousHit;

	for (int32 i = 0; i < Samples; i++)
	{
		FVector Start, Direction;
		OwningController->DeprojectScreenPositionToWorld(i * SampleStep, VerticalMidPoint, Start, Direction);

		// We only want to project in the XY plane - too many considerations for full 3d visibility detection currently
		Direction.Z = 0;
		Direction.Normalize();

		const FVector End = Start + (Direction * 10000);
		FVector		  EndHit;

		FHitResult			  HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(OwningController->GetPawn());

		if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECollisionChannel::ECC_Visibility, Params))
		{
			EndHit = FVector(HitResult.ImpactPoint.X, HitResult.ImpactPoint.Y, -500);
		}
		else
		{
			EndHit = FVector(End.X, End.Y, -500);
		}

		if (i > 0)
		{
			Hull.Reset(6);

			Hull.Add(PreviousHit);
			Hull.Add(EndHit);
			Hull.Add(CameraLocation + FVector(0, 0, -500));

			Hull.Add(PreviousHit + FVector(0, 0, 1000));
			Hull.Add(EndHit + FVector(0, 0, 1000));
			Hull.Add(CameraLocation + FVector(0, 0, 500));

			const FAreaNavModifier NavModifier(Hull, ENavigationCoordSystem::Type::Unreal, FTransform::Identity, AreaClass);
			Data.Modifiers.Add(NavModifier);
		}

		PreviousHit = EndHit;
	}
}
