	// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"

#include "LocomotionState.h"

#include "PlayerAnimationInstance.generated.h"


/**
 * The animation instance for the player character
 */
UCLASS()
class PLAYERMODULE_API UPlayerAnimationInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	// Called once on animation initialisation
	void NativeInitializeAnimation() override;

	// Called once per frame
	void NativeUpdateAnimation(float DeltaSeconds) override;
	
private:
	//////////////////////////////////////////////////////////////////////////
	/// Components
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UCharacterMovementComponent* MovementComponent = nullptr;

	//////////////////////////////////////////////////////////////////////////
	/// Movement
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	bool bRightFootUp = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	bool bLeftFootUp = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float Speed = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float MaxSpeed = 0.0f;

	/// <summary>
	/// The direction of movement relative to the character's rotation
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float MovementDirection = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	ELocomotionState LocomotionState = ELocomotionState::Idle;

	/// <summary>
	/// The direction of input relative to the character's rotation
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	FVector InputVector = FVector::ZeroVector;

	/// <summary>
	/// The global direction the controller is facing
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float FacingDirection = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true", BlueprintThreadSafe = "true"), BlueprintGetter = IsCrouching)
	bool bIsCrouching = false;

	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (BlueprintThreadSafe = "true"))
	bool IsCrouching();

	//////////////////////////////////////////////////////////////////////////
	/// Animation
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Animation", meta = (AllowPrivateAccess = "true"))
	float PlayRate = 1.0f;

	void UpdateMovement();

	void CalculateAnimationState();
};
