// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Controller.h"
#include "ActorDamageComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnDeathSignature, AActor* const);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDamageTakenSignature, AActor*, DamageCauser);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHealthChanged);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PLAYERMODULE_API UActorDamageComponent : public UActorComponent
{
	GENERATED_BODY()

	struct FHealth
	{
	public:
		FHealth() = delete;
		FHealth(UActorDamageComponent* const Owner)
			: _Value(0), Owner(Owner)
		{
			check(Owner);
		};

		void Value(const float NewValue)
		{
			check(Owner);
			_Value = NewValue;
			Owner->OnHealthChanged.Broadcast();
		};
		float Value() const { return _Value; };

		FHealth& operator=(const float NewValue)
		{
			Value(NewValue);
			return *this;
		}

		FHealth& operator+=(const float NewValue) { return *this = _Value + NewValue; }
		FHealth& operator-=(const float NewValue) { return *this = _Value - NewValue; }
		FHealth& operator++() { return *this = _Value + 1.f; }
		FHealth& operator--() { return *this = _Value - 1.f; }

		operator float() const { return _Value; };

	private:
		float						 _Value = 0;
		UActorDamageComponent* const Owner;
	};

public:
	// Sets default values for this component's properties
	UActorDamageComponent();

	FOnDeathSignature OnDeath;

	UPROPERTY(BlueprintAssignable)
	FOnDamageTakenSignature OnDamageTaken;

	UPROPERTY(BlueprintAssignable)
	FOnHealthChanged OnHealthChanged;

	UFUNCTION(BlueprintCallable)
	float GetActualHealth() const { return ActualHealth; }

	UFUNCTION(BlueprintCallable)
	float GetHealth() const { return Health; }

	UPROPERTY(EditDefaultsOnly, Category = "Health|Regeneration")
	bool bCanRegenerateHealth = false;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UFUNCTION()
	void TakeAnyDamage(AActor* const DamagedActor, float Damage, const UDamageType* const DamageType, AController* const InstigatedBy, AActor* const DamageCauser);

	UFUNCTION()
	void TakePointDamage(AActor* const DamagedActor, float Damage, AController* const InstigatedBy, FVector HitLocation, UPrimitiveComponent* const FHitComponent, FName BoneName, FVector ShotFromDirection, const UDamageType* const DamageType, AActor* const DamageCauser);

	UFUNCTION()
	void TakeRadialDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, FVector Origin, const FHitResult& HitInfo, class AController* InstigatedBy, AActor* DamageCauser);

	/** Returns the death actor instance if one is set */
	AActor* Die(AActor* const DeathSource);

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float Health = 100.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Death")
	TSubclassOf<AActor> DeathActor;

	UPROPERTY(EditDefaultsOnly, Category = "Health|Regeneration", meta = (EditCondition = "bCanRegenerateHealth"))
	float RegenerationRate = 10.f;

	UPROPERTY(EditDefaultsOnly, Category = "Health|Regeneration", meta = (EditCondition = "bCanRegenerateHealth"))
	float RegenerationDelay = 3.f;

	FHealth ActualHealth = FHealth(this);
	float	TimeSinceLastDamaged = 0.f;

	friend struct FHealth;
};
