// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerAnimationInstance.h"

void UPlayerAnimationInstance::NativeInitializeAnimation()
{
	// Call super so that any blueprint logic is executed
	Super::NativeInitializeAnimation();

	if (APawn* PawnOwner = TryGetPawnOwner())
	{
		if (ACharacter* Character = Cast<ACharacter>(PawnOwner))
		{
			MovementComponent = Character->GetCharacterMovement();
		}
	}

	if (MovementComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerAnimationInstance::NativeInitializeAnimation: MovementComponent is nullptr"));
		return;
	}
}

void UPlayerAnimationInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	// Call super so that any blueprint logic is executed
	Super::NativeUpdateAnimation(DeltaSeconds);

	UpdateMovement();
	CalculateAnimationState();
}

bool UPlayerAnimationInstance::IsCrouching()
{
	if (MovementComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerAnimationInstance::IsCrouching: MovementComponent is nullptr"));
		return false;
	}

	return MovementComponent->IsCrouching();
}

void UPlayerAnimationInstance::UpdateMovement()
{
	if (MovementComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerAnimationInstance::UpdateMovement: MovementComponent is nullptr"));
		return;
	}

	if (APawn* PawnOwner = TryGetPawnOwner())
	{
		if (MovementComponent->Velocity.Size() > 0.f)
		{
			// If we have stopped moving dont update to a 0 direction, keep our last direction
			MovementDirection = CalculateDirection(MovementComponent->Velocity, PawnOwner->GetActorRotation());
		}
		Speed = MovementComponent->Velocity.Size();
		MaxSpeed = MovementComponent->GetMaxSpeed();
		InputVector = PawnOwner->GetLastMovementInputVector().GetClampedToSize(0.f, 1.f);
		FacingDirection = CalculateDirection(FVector::ForwardVector, PawnOwner->GetControlRotation());
	}
}

void UPlayerAnimationInstance::CalculateAnimationState()
{
	if (MovementComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerAnimationInstance::CalculateAnimationState: MovementComponent is nullptr"));
		return;
	}

	PlayRate = Speed / FMath::Clamp(GetCurveValue(TEXT("Speed")), 50.f, 1000.f);

	// Compare our current acceleration with our current velocity, if we are trying to move backwards then go idle briefly to ease the transition
	if (FVector::DotProduct(MovementComponent->GetCurrentAcceleration().GetSafeNormal(), MovementComponent->Velocity.GetSafeNormal()) < 0.5f)
	{
		LocomotionState = ELocomotionState::Idle;
	}
	// We are accelerating in the direction we are moving
	else
	{
		// If we are moving and our max speed is greater than 300 then we are jogging
		if (Speed > 1.f && MaxSpeed > 300.f && InputVector.Size() > 0.5)
		{
			LocomotionState = ELocomotionState::Jog;
		}
		// If we are moving and our max speed is greater than 0 but less than 300 then we are walking
		else if (Speed > 1.f && MaxSpeed > 0.f && InputVector.Size() > 0.01)
		{
			LocomotionState = ELocomotionState::Walk;
		}
		// We are not moving
		else
		{
			LocomotionState = ELocomotionState::Idle;
		}
	}
}
