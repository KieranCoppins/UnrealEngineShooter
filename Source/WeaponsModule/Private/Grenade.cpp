// Fill out your copyright notice in the Description page of Project Settings.

#include "Grenade.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"

// Sets default values
AGrenade::AGrenade()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
	Mesh->SetSimulatePhysics(true);
}

void AGrenade::BeginPlay()
{
	Super::BeginPlay();

	check(Mesh);
	Mesh->OnComponentHit.AddDynamic(this, &AGrenade::OnGrenadeHit);
}

void AGrenade::Throw(const FVector& Velocity)
{
	check(Mesh);
	Mesh->SetPhysicsLinearVelocity(Velocity);
}

void AGrenade::Explode()
{
	TArray<AActor*> IgnoreActors;
	IgnoreActors.Add(this);

	UGameplayStatics::ApplyRadialDamageWithFalloff(
		GetWorld(),
		BaseDamage,
		MinimumDamage,
		GetActorLocation(),
		ExplosionInnerRadius,
		ExplosionOuterRadius,
		DamageFalloff, // Is used as the power exponent for the damage falloff curve
		nullptr,
		IgnoreActors,
		this,
		GetInstigatorController());

	if (ExplosionEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ExplosionEffect, GetActorLocation());
	}

	Destroy();
}

void AGrenade::OnGrenadeHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
	// Only reduce the velocity if it hits the flat floor. We still want to allow the player to bounce grenades off walls
	if (FVector::DotProduct(Hit.ImpactNormal, FVector(0, 0, 1)) > 0.8f)
	{
		Mesh->SetPhysicsLinearVelocity(Mesh->GetPhysicsLinearVelocity() * VelocityFalloff);
	}

	if (!ExplosionTimerHandle.IsValid())
	{
		GetWorldTimerManager().SetTimer(ExplosionTimerHandle, this, &AGrenade::Explode, ExplosionDelay, false);
	}
}
