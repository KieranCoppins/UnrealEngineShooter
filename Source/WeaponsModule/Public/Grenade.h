// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraSystem.h"
#include "Grenade.generated.h"

UCLASS()
class WEAPONSMODULE_API AGrenade : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGrenade();

	virtual void BeginPlay() override;

	void Throw(const FVector& Velocity);
	void Explode();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Mesh, meta = (AllowPrivateAccess = "true"))
	class UStaticMeshComponent* Mesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Damage, meta = (AllowPrivate))
	float BaseDamage = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Damage, meta = (AllowPrivate))
	float MinimumDamage = 20.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Damage, meta = (AllowPrivate))
	float DamageFalloff = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage|Radius", meta = (AllowPrivate))
	float ExplosionInnerRadius = 150.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage|Radius", meta = (AllowPrivate))
	float ExplosionOuterRadius = 400.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Damage, meta = (AllowPrivate))
	float ExplosionDelay = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visual Effects", meta = (AllowPrivate))
	UNiagaraSystem* ExplosionEffect;

	/**
	 * Multiplies the velocity by this value when the grenade hits a horizontal surface (Does not affect vertical surfaces like walls)
	 *
	 * Values larger than 1 will result in an increase in velocity per bounce.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Physics)
	float VelocityFalloff = 0.7f;

private:
	UFUNCTION()
	void OnGrenadeHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

	FTimerHandle ExplosionTimerHandle;
};
