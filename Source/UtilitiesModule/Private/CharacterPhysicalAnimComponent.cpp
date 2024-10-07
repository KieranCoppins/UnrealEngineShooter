// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterPhysicalAnimComponent.h"

UCharacterPhysicalAnimComponent::UCharacterPhysicalAnimComponent()
{
}

void UCharacterPhysicalAnimComponent::Impact(const FVector& Direction, const FName& BoneName)
{
	// If the player dies, the skeletal mesh here is null
	if (!GetSkeletalMesh())
	{
		return;
	}

	if (!bIsPhysicallyAnimating)
	{
		GetSkeletalMesh()->SetAllBodiesBelowSimulatePhysics(PhysicalAnimationStartBone, true);
		ApplyPhysicalAnimationProfileBelow(PhysicalAnimationStartBone, ImpactPhysicalAnimProfile);
		PhysicsBlendOutTimeline.PlayFromStart();
	}

	GetSkeletalMesh()->AddImpulse(Direction * ImpactStrength, BoneName, true);
}

void UCharacterPhysicalAnimComponent::SetHealthPercent(const float HealthPercent)
{
	// If the player dies, the skeletal mesh here is null
	if (!GetSkeletalMesh())
	{
		return;
	}

	if (HealthPercent <= HealthPercentInjuryThreshold)
	{
		GetSkeletalMesh()->SetAllBodiesBelowSimulatePhysics(PhysicalAnimationStartBone, true);
		ApplyPhysicalAnimationProfileBelow(PhysicalAnimationStartBone, InjuryPhysicalAnimProfile);
		SetStrengthMultiplyer(HealthPercent);
		bIsPhysicallyAnimating = true;
	}
	else
	{
		if (bIsPhysicallyAnimating && !PhysicsBlendOutTimeline.IsPlaying())
		{
			PhysicsBlendOutTimeline.PlayFromStart();
		}
	}
}

void UCharacterPhysicalAnimComponent::BeginPlay()
{
	Super::BeginPlay();

	FOnTimelineFloat TimelineCallback;
	TimelineCallback.BindUFunction(this, FName("PhysicsBlendOutTimelineCallback"));
	PhysicsBlendOutTimeline.AddInterpFloat(PhysicsBlendOutCurve, TimelineCallback);
}

void UCharacterPhysicalAnimComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	PhysicsBlendOutTimeline.TickTimeline(DeltaTime);
}

void UCharacterPhysicalAnimComponent::PhysicsBlendOutTimelineCallback(float Value)
{
	// If the player dies, the skeletal mesh here is null
	if (!GetSkeletalMesh())
	{
		return;
	}

	GetSkeletalMesh()->SetAllBodiesBelowPhysicsBlendWeight(PhysicalAnimationStartBone, Value);

	if (Value <= 0.0f)
	{
		GetSkeletalMesh()->SetAllBodiesBelowSimulatePhysics(PhysicalAnimationStartBone, false);
		bIsPhysicallyAnimating = false;
	}
}
