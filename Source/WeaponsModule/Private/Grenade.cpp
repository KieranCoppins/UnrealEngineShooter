// Fill out your copyright notice in the Description page of Project Settings.

#include "Grenade.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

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
	UE_LOG(LogTemp, Display, TEXT("Grenade exploded!"));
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
}

void AGrenade::OnGrenadeHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!ExplosionTimerHandle.IsValid())
	{
		GetWorldTimerManager().SetTimer(ExplosionTimerHandle, this, &AGrenade::Explode, ExplosionDelay, false);
	}
}
