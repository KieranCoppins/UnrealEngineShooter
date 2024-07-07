// Fill out your copyright notice in the Description page of Project Settings.

#include "Accuracy/AccuracyConfig_Distance.h"
#include "BaseNpcController.h"

float UAccuracyConfig_Distance::CalculateAccuracy() const
{
	ensure(DistanceToAccuracyCurve);
	ensure(OwnerComponent);
	if (AActor* const OwnerActor = OwnerComponent->GetOwner())
	{
		if (ABaseNpcController* const OwnerController = Cast<ABaseNpcController>(OwnerActor->GetInstigatorController()))
		{
			if (AActor* const TargetActor = OwnerController->GetTarget())
			{
				float DistanceToTarget = FVector::Distance(
					OwnerActor->GetActorLocation(),
					TargetActor->GetActorLocation());

				UE_LOG(LogTemp, Display, TEXT("Distance to target: %f"), DistanceToTarget);
				return DistanceToAccuracyCurve->GetFloatValue(DistanceToTarget);
			}
		}
	}
	return 0.f;
}
