// Fill out your copyright notice in the Description page of Project Settings.

#include "Accuracy/AccuracyConfig_TargetVelocity.h"
#include "BaseNpcController.h"
#include "GameFramework/CharacterMovementComponent.h"

float UAccuracyConfig_TargetVelocity::CalculateAccuracy() const
{
	check(VelocityToAccuracyCurve);
	check(OwnerComponent);

	if (AActor* const OwnerActor = OwnerComponent->GetOwner())
	{
		if (ABaseNpcController* const OwnerController = Cast<ABaseNpcController>(OwnerActor->GetInstigatorController()))
		{
			if (ACharacter* const TargetCharacter = Cast<ACharacter>(OwnerController->GetTarget()))
			{
				if (UCharacterMovementComponent* const TargetMovement = TargetCharacter->GetCharacterMovement())
				{
					return VelocityToAccuracyCurve->GetFloatValue(TargetMovement->Velocity.Size());
				}
			}
		}
	}
	return 0.0f;
}
