// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimInstanceProxy.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"

#include "LocomotionState.h"
#include "AnimCardinalDirection.h"
#include "BaseCharacter.h"

#include "BasePlayerAnimInstance.generated.h"

USTRUCT(BlueprintType)
struct FBasePlayerAnimInstanceProxy : public FAnimInstanceProxy
{
	GENERATED_BODY()

	virtual void InitializeObjects(UAnimInstance* InAnimInstance) override;

	virtual void PreUpdate(UAnimInstance* InAnimInstance, float DeltaSeconds) override;

	virtual void Update(float DeltaSeconds) override;

public:
	//////////////////////////////////////////////////////////////////////////
	// State Data
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	ELocomotionState LocomotionState = ELocomotionState::Idle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	EAnimCardinalDirection CardinalDirection = EAnimCardinalDirection::Forward;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bInCombat = false;

	//////////////////////////////////////////////////////////////////////////
	// Movement Data
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float Speed = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float MaxSpeed = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float MovementDirection = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float OrientationAngle = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	FVector InputVector = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bCrouching = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsMoving = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	FVector GlobalMovementVector = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float DisplacementLastFrame = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	FVector WorldLocation = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	FRotator LocalAimRotation = FRotator::ZeroRotator;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsAiming = false;

	//////////////////////////////////////////////////////////////////////////
	// Animation Data
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
	float PlayRate = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	float MinPlayRate = .5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	float MaxPlayRate = 2.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
	float StrideScale = 1.0f;

	//////////////////////////////////////////////////////////////////////////
	// Inverse Kinematics Data
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK")
	FVector LeftHandWeaponIKEffectorLocation = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK")
	FRotator WeaponEffectorRotator = FRotator::ZeroRotator;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK")
	bool bShoulderSwapped = false;

	//////////////////////////////////////////////////////////////////////////
	// Player Data
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player Data")
	bool bIsAIControlled = false;

private:
	const APawn*					   OwningPawn;
	const UCharacterMovementComponent* MovementComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player Data", meta = (AllowPrivateAccess = "true"))
	const ABaseCharacter* PlayerCharacter;
};

/**
 * The base animation instance for the player
 */
UCLASS(Transient, Blueprintable)
class PLAYERMODULE_API UBasePlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	UBasePlayerAnimInstance(const FObjectInitializer& ObjectInitializer);

public:
	virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override { return &Proxy; }
	virtual void				DestroyAnimInstanceProxy(FAnimInstanceProxy* InProxy) override {}

private:
	UPROPERTY(Transient, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	FBasePlayerAnimInstanceProxy Proxy;

	friend struct FBasePlayerAnimInstanceProxy;
};