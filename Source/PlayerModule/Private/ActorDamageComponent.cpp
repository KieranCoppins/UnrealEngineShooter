// Fill out your copyright notice in the Description page of Project Settings.

#include "ActorDamageComponent.h"
#include "BasePlayerController.h"

// Sets default values for this component's properties
UActorDamageComponent::UActorDamageComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UActorDamageComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AActor* const Owner = GetOwner())
	{
		Owner->OnTakeAnyDamage.AddDynamic(this, &UActorDamageComponent::TakeAnyDamage);
		Owner->OnTakePointDamage.AddDynamic(this, &UActorDamageComponent::TakePointDamage);
		Owner->OnTakeRadialDamage.AddDynamic(this, &UActorDamageComponent::TakeRadialDamage);
	}
}

void UActorDamageComponent::TakeAnyDamage(AActor* const DamagedActor, float Damage, const UDamageType* const DamageType, AController* const InstigatedBy, AActor* const DamageCauser)
{
	// Apply generic damage to ourselves
	UE_LOG(LogTemp, Display, TEXT("Took %f generic damage"), Damage);

	Health -= Damage;
	if (Health <= 0.0f)
	{
		OnDeath.Broadcast(DamageCauser);
		Die(DamageCauser);

		if (ABasePlayerController* const PlayerController = Cast<ABasePlayerController>(InstigatedBy))
		{
			PlayerController->OnKilledActor.Broadcast(DamagedActor);
		}
	}
	else
	{
		if (ABasePlayerController* const PlayerController = Cast<ABasePlayerController>(InstigatedBy))
		{
			PlayerController->OnDamagedActor.Broadcast(DamagedActor);
		}
	}
}

void UActorDamageComponent::TakePointDamage(AActor* const DamagedActor, float Damage, AController* const InstigatedBy, FVector HitLocation, UPrimitiveComponent* const FHitComponent, FName BoneName, FVector ShotFromDirection, const UDamageType* const DamageType, AActor* const DamageCauser)
{
	// Check where on our skeleton we were hit and apply damage accordingly
	UE_LOG(LogTemp, Display, TEXT("Took %f damage to %s"), Damage, *BoneName.ToString());
}

void UActorDamageComponent::TakeRadialDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, FVector Origin, const FHitResult& HitInfo, AController* InstigatedBy, AActor* DamageCauser)
{
	// Check where the damage came from and apply damage accordingly
	UE_LOG(LogTemp, Display, TEXT("Took %f damage from %s"), Damage, *DamageCauser->GetName());
}

void UActorDamageComponent::Die(AActor* const DeathSource)
{
	if (!DeathSource)
	{
		return;
	}
	if (AActor* const Owner = GetOwner())
	{
		if (DeathActor)
		{
			GetWorld()->SpawnActor<AActor>(DeathActor, Owner->GetActorLocation(), Owner->GetActorRotation());
		}

		Owner->Destroy();
	}
}
