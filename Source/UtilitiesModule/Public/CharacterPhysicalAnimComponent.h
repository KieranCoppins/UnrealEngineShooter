// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "Components/TimelineComponent.h"
#include "CharacterPhysicalAnimComponent.generated.h"

/**
 *
 */
UCLASS()
class UTILITIESMODULE_API UCharacterPhysicalAnimComponent : public UPhysicalAnimationComponent
{
	GENERATED_BODY()

public:
	UCharacterPhysicalAnimComponent();

	UFUNCTION(BlueprintCallable, Category = "Impact")
	void Impact(const FVector& Direction, const FName& BoneName);

	/** Sets the health percent, should be a normalized value */
	UFUNCTION(BlueprintCallable, Category = "Injury")
	void SetHealthPercent(const float HealthPercent);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UFUNCTION()
	void PhysicsBlendOutTimelineCallback(float Value);

	UPROPERTY(EditDefaultsOnly, Category = "Physical Animation")
	UCurveFloat* PhysicsBlendOutCurve = nullptr;

	/** The bone to start simulating impacts from, includes self */
	UPROPERTY(EditDefaultsOnly, Category = "Physical Animation")
	FName PhysicalAnimationStartBone = NAME_None;

	/** The name of the physical animation profile to apply to PhysicalAnimationStartBone and below */
	UPROPERTY(EditDefaultsOnly, Category = "Impact")
	FName ImpactPhysicalAnimProfile = NAME_None;

	UPROPERTY(EditDefaultsOnly, Category = "Impact")
	float ImpactStrength = 1000.0f;

	/** The name of the physical animation profile to apply to PhysicalAnimationStartBone and below */
	UPROPERTY(EditDefaultsOnly, Category = "Injury")
	FName InjuryPhysicalAnimProfile = NAME_None;

	UPROPERTY(EditDefaultsOnly, Category = "Injury")
	float HealthPercentInjuryThreshold = 0.5f;

	FTimeline PhysicsBlendOutTimeline;
	bool	  bIsPhysicallyAnimating = false;
};
