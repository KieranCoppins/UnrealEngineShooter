// Fill out your copyright notice in the Description page of Project Settings.

#include "BasePlayerAnimInstance.h"
#include "AIController.h"

void FBasePlayerAnimInstanceProxy::InitializeObjects(UAnimInstance* InAnimInstance)
{
	Super::InitializeObjects(InAnimInstance);

	if (InAnimInstance)
	{
		if (APawn* PawnOwner = InAnimInstance->TryGetPawnOwner())
		{
			OwningPawn = PawnOwner;
			if (ABaseCharacter* Character = Cast<ABaseCharacter>(PawnOwner))
			{
				PlayerCharacter = Character;
				MovementComponent = Character->GetCharacterMovement();
			}
		}
	}
}

void FBasePlayerAnimInstanceProxy::PreUpdate(UAnimInstance* InAnimInstance, float DeltaSeconds)
{
	Super::PreUpdate(InAnimInstance, DeltaSeconds);
	if (MovementComponent == nullptr || OwningPawn == nullptr || InAnimInstance == nullptr)
	{
		return;
	}

	// Update State Data
	bInCombat = PlayerCharacter->IsInCombat();

	// Update Movement Data
	Speed = MovementComponent->Velocity.Size();
	MaxSpeed = MovementComponent->GetMaxSpeed();
	InputVector = OwningPawn->GetLastMovementInputVector().GetClampedToSize(0.f, 1.f);
	bCrouching = MovementComponent->IsCrouching();
	bIsAiming = PlayerCharacter->IsAiming();
	bShoulderSwapped = PlayerCharacter->IsShoulderSwapped();

	// Calculate Locomotion States
	float BasePlayRate = Speed / FMath::Clamp(InAnimInstance->GetCurveValue(TEXT("Speed")), 50.f, 1000.f);
	PlayRate = FMath::Clamp(BasePlayRate, MinPlayRate, MaxPlayRate);
	StrideScale = BasePlayRate / PlayRate;

	// Calculate the location of our character
	DisplacementLastFrame = (OwningPawn->GetActorLocation() - WorldLocation).Size();
	WorldLocation = OwningPawn->GetActorLocation();

	// TODO: Rather than the aim rotation be the control rotation. Calculate the rotation needed for the gun to point at the crosshair
	// We cannot assume that the aimoffset rotation means that the gun is pointing in that rotation
	// For example, if the aim offset is 90 degrees left, the gun might be pointing 83 degrees left.
	// We need to over/under correct the aim offset to make the gun point in the right direction

	// Get our base aim rotation and convert it to local space
	LocalAimRotation = (OwningPawn->GetControlRotation() + OwningPawn->GetActorRotation().GetInverse());
	LocalAimRotation = FRotator(
		FMath::UnwindDegrees(LocalAimRotation.Pitch),
		FMath::UnwindDegrees(LocalAimRotation.Yaw),
		FMath::UnwindDegrees(LocalAimRotation.Roll));

	// Compare our current acceleration with our current velocity, if we are trying to move backwards then go idle briefly to ease the transition
	if (FVector::DotProduct(MovementComponent->GetCurrentAcceleration().GetSafeNormal(), MovementComponent->Velocity.GetSafeNormal()) < 0.5f)
	{
		LocomotionState = ELocomotionState::Idle;
	}
	else
	{
		if (Speed > 1.f && MaxSpeed >= 400.f && InputVector.Size() > 0.5f)
		{
			LocomotionState = ELocomotionState::Sprint;
		}
		else if (Speed > 1.f && MaxSpeed >= 250.f && InputVector.Size() > 0.5f)
		{
			LocomotionState = ELocomotionState::Jog;
		}
		else if (Speed > 1.f && MaxSpeed > 0.f && InputVector.Size() > 0.01f)
		{
			LocomotionState = ELocomotionState::Walk;
		}
		else
		{
			LocomotionState = ELocomotionState::Idle;
		}
	}

	// A thread safe way to check if we are moving, if we try to do this check in blueprint it will no longer use fast path - we are cacheing this value here
	bIsMoving = LocomotionState != ELocomotionState::Idle;

	if (auto SkeletonMesh = InAnimInstance->GetSkelMeshComponent())
	{
		GlobalMovementVector = SkeletonMesh->GetComponentRotation().UnrotateVector(MovementComponent->Velocity.GetSafeNormal());
	}

	if (MovementComponent->Velocity.Size() > 0.1f)
	{
		MovementDirection = InAnimInstance->CalculateDirection(MovementComponent->Velocity, OwningPawn->GetActorRotation());

		if (MovementDirection <= 60.f && MovementDirection >= -60.f)
		{
			CardinalDirection = EAnimCardinalDirection::Forward;
		}
		else if (MovementDirection >= 120.f || MovementDirection <= -120.f)
		{
			CardinalDirection = EAnimCardinalDirection::Backward;
		}
		else if (MovementDirection > 60.f && MovementDirection < 120.f)
		{
			CardinalDirection = EAnimCardinalDirection::Right;
		}
		else if (MovementDirection < -60.f && MovementDirection > -120.f)
		{
			CardinalDirection = EAnimCardinalDirection::Left;
		}

		float OrientationAngleMod = 0;
		switch (CardinalDirection)
		{
			case EAnimCardinalDirection::Right:
				OrientationAngleMod = 90.f;
				break;
			case EAnimCardinalDirection::Backward:
				OrientationAngleMod = 180.f;
				break;
			case EAnimCardinalDirection::Left:
				OrientationAngleMod = -90.f;
				break;
			default:
				OrientationAngleMod = 0;
				break;
		}

		OrientationAngle = MovementDirection - OrientationAngleMod;
	}

	if (PlayerCharacter->GetController())
	{
		bIsAIControlled = PlayerCharacter->GetController()->IsA<AAIController>();

		if (AWeaponBase* const Weapon = PlayerCharacter->GetWeaponInSocket(ABaseCharacter::EquippedWeaponSocket))
		{
			if (USkeletalMeshComponent* const WeaponMesh = Weapon->GetMesh())
			{
				if (USkeletalMeshComponent* const CharacterMesh = PlayerCharacter->GetMesh())
				{
					LeftHandWeaponIKEffectorLocation = WeaponMesh->GetSocketLocation(AWeaponBase::LeftHandSocket);
				}
			}

			// TODO:
			// This is okay, it does point the gun in the correct direction
			// We have to be particular as to when this is enabled. Currently a lot of movement looks broken
			// Because it is trying to keep the gun facing the correct direction
			// We need a better way to toggle this and I dont want to have to make a curve in every anim when we should toggle it
			if (APlayerController* const PlayerController = Cast<APlayerController>(PlayerCharacter->GetController()))
			{
				int32 ViewportX, ViewportY;
				PlayerController->GetViewportSize(ViewportX, ViewportY);
				FVector2D ViewportCenter(ViewportX / 2, ViewportY / 2);
				FVector2D AimScreenSpace = ViewportCenter + Weapon->GetRecoilOffset();
				FVector	  BulletWorldLocation, BulletWorldDirection;
				PlayerController->DeprojectScreenPositionToWorld(AimScreenSpace.X, AimScreenSpace.Y, BulletWorldLocation, BulletWorldDirection);

				BulletWorldDirection = BulletWorldDirection.RotateAngleAxis(180, FVector::ZAxisVector);

				WeaponEffectorRotator = BulletWorldDirection.Rotation();
				WeaponEffectorRotator.Pitch *= -1;
			}
			else if (AAIController* const AIController = Cast<AAIController>(PlayerCharacter->GetController()))
			{
				FVector BulletWorldDirection = PlayerCharacter->GetControlRotation().Vector().RotateAngleAxis(180, FVector::ZAxisVector);

				WeaponEffectorRotator = BulletWorldDirection.Rotation();
				WeaponEffectorRotator.Pitch *= -1;
			}
		}
	}
}

void FBasePlayerAnimInstanceProxy::Update(float DeltaSeconds)
{
	Super::Update(DeltaSeconds);
}

UBasePlayerAnimInstance::UBasePlayerAnimInstance(const FObjectInitializer& ObjectInitializer)
	: UAnimInstance(ObjectInitializer)
{
}
