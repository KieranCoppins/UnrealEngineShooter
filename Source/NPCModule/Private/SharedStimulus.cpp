#include "SharedStimulus.h"
#include "Kismet/GameplayStatics.h"

FSharedStimulus::FSharedStimulus(ABaseNpcController* SensingNpc, AActor* TargetActor)
{
	if (!ensureAlways(TargetActor) || !ensureAlways(SensingNpc))
	{
		return;
	}

	StimulusActor = TargetActor;
	OwningNpc = SensingNpc;
	Time = UGameplayStatics::GetTimeSeconds(TargetActor->GetWorld());
	FRotator Rotation;
	TargetActor->GetActorEyesViewPoint(SensedLocation, Rotation);
}

FVector FSharedStimulus::GetLocation() const
{
	return SensedLocation;
}

float FSharedStimulus::GetAge() const
{
	if (StimulusActor)
	{
		return UGameplayStatics::GetTimeSeconds(StimulusActor->GetWorld()) - Time;
	}

	return -1.f;
}

bool FSharedStimulus::IsValid() const
{
	// No implicit conversion to bool for TObjectPtr<T>?
	if (StimulusActor)
	{
		return true;
	}
	return false;
}

float FSharedStimulus::TargetDistanceFromStimulus() const
{
	return FVector::Distance(StimulusActor->GetActorLocation(), SensedLocation);
}

USharedStimulusContainer::USharedStimulusContainer()
{
	SharedStimuli = TArray<FSharedStimulus>();
}

void USharedStimulusContainer::Add(const FSharedStimulus& Stimulus)
{
	for (auto& SharedStimulus : SharedStimuli)
	{
		if (SharedStimulus.StimulusActor == Stimulus.StimulusActor)
		{
			SharedStimulus = Stimulus;
			return;
		}
	}

	SharedStimuli.Add(Stimulus);
}

const FSharedStimulus* USharedStimulusContainer::GetStimulus(AActor* Actor) const
{
	for (const FSharedStimulus& Stimulus : SharedStimuli)
	{
		if (Stimulus.StimulusActor == Actor)
		{
			return &Stimulus;
		}
	}
	return nullptr;
}
