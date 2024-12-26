#pragma once

#include "CoreMinimal.h"
#include "SharedStimulus.generated.h"

class ABaseNpcController;

UCLASS()
class NPCMODULE_API USharedStimulusContainer : public UObject
{
	GENERATED_BODY()

public:
	USharedStimulusContainer();

	TArray<FSharedStimulus>& Get() { return SharedStimuli; }

	void Add(const FSharedStimulus& Stimulus);

	/**
	 * Gets the stimulus who's actor matches the given actor.
	 * Returns nullptr if no stimulus exists for the actor.
	 */
	const FSharedStimulus* GetStimulus(AActor* Actor) const;

private:
	TArray<FSharedStimulus> SharedStimuli;
};

/**
 * A shared stimulus is a struct that holds information about a stimulus that was sensed by an AI.
 */
USTRUCT(BlueprintType)
struct NPCMODULE_API FSharedStimulus
{
	GENERATED_BODY()

public:
	FSharedStimulus()
		: Time(0.f) {}

	FSharedStimulus(ABaseNpcController* SensingNpc, AActor* TargetActor);

	/**
	 * Returns the location that the stimulus was sensed at.
	 */
	FVector GetLocation() const;

	/**
	 * Gets the age of the stimulus.
	 *
	 * Requires the Stimulus Actor to be valid. If the actor is not valid, the function will return -1.
	 */
	float GetAge() const;

	/**
	 * Returns true if the stimulus is valid.
	 */
	bool IsValid() const;

	/**
	 * Returns the distance the target currently is from its sensed location.
	 */
	float TargetDistanceFromStimulus() const;

	const AActor* GetStimulusActor() const { return StimulusActor; }

private:
	TObjectPtr<AActor>			   StimulusActor;
	TObjectPtr<ABaseNpcController> OwningNpc;

	FVector SensedLocation;
	float	Time = 0.f;

	friend USharedStimulusContainer;
};