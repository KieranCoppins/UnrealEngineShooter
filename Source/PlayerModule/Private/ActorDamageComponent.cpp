// Fill out your copyright notice in the Description page of Project Settings.

#include "ActorDamageComponent.h"
#include "BasePlayerController.h"

// Sets default values for this component's properties
UActorDamageComponent::UActorDamageComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UActorDamageComponent::BeginPlay()
{
	Super::BeginPlay();

	ActualHealth = Health;
	if (AActor* const Owner = GetOwner())
	{
		Owner->OnTakeAnyDamage.AddDynamic(this, &UActorDamageComponent::TakeAnyDamage);
		Owner->OnTakePointDamage.AddDynamic(this, &UActorDamageComponent::TakePointDamage);
		Owner->OnTakeRadialDamage.AddDynamic(this, &UActorDamageComponent::TakeRadialDamage);
	}
}

void UActorDamageComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	TimeSinceLastDamaged += DeltaTime;

	if (bCanRegenerateHealth && TimeSinceLastDamaged >= RegenerationDelay)
	{
		ActualHealth = FMath::Min(ActualHealth + RegenerationRate * DeltaTime, Health);
	}
}

void UActorDamageComponent::TakeAnyDamage(AActor* const DamagedActor, float Damage, const UDamageType* const DamageType, AController* const InstigatedBy, AActor* const DamageCauser)
{
	// Apply generic damage to ourselves
	UE_LOG(LogTemp, Display, TEXT("Took %f generic damage"), Damage);

	TimeSinceLastDamaged = 0.f;

	if (ActualHealth <= 0.0f)
	{
		if (ABasePlayerController* const PlayerController = Cast<ABasePlayerController>(InstigatedBy))
		{
			PlayerController->OnKilledActor.Broadcast(DamagedActor);
		}

		if (AActor* const Owner = GetOwner())
		{
			Owner->Destroy();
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

	ActualHealth -= Damage;
	if (ActualHealth <= 0.0f)
	{
		AActor* const DeathActorInstance = Die(DamageCauser);
		if (DeathActorInstance)
		{
			// Propagate the point damage event to the death actor instance
			DeathActorInstance->OnTakePointDamage.Broadcast(DamageCauser, Damage, InstigatedBy, HitLocation, FHitComponent, BoneName, ShotFromDirection, DamageType, DamageCauser);
		}
	}
}

void UActorDamageComponent::TakeRadialDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, FVector Origin, const FHitResult& HitInfo, AController* InstigatedBy, AActor* DamageCauser)
{
	// Check where the damage came from and apply damage accordingly
	UE_LOG(LogTemp, Display, TEXT("Took %f damage from %s"), Damage, *DamageCauser->GetName());

	ActualHealth -= Damage;
	if (ActualHealth <= 0.0f)
	{
		AActor* const DeathActorInstance = Die(DamageCauser);
		if (DeathActorInstance)
		{
			// Propgate the radial damage event to the death actor instance
			DeathActorInstance->OnTakeRadialDamage.Broadcast(DamageCauser, Damage, DamageType, Origin, HitInfo, InstigatedBy, DamageCauser);
		}
	}
}

AActor* UActorDamageComponent::Die(AActor* const DeathSource)
{
	if (!DeathSource)
	{
		return nullptr;
	}

	OnDeath.Broadcast(DeathSource);

	AActor* DeathActorInstance = nullptr;

	if (AActor* const Owner = GetOwner())
	{
		UE_LOG(LogTemp, Display, TEXT("Has Owner: %s"), *Owner->GetName());
		if (DeathActor)
		{
			UE_LOG(LogTemp, Display, TEXT("Spawning death actor %s"), *DeathActor->GetName());
			DeathActorInstance = GetWorld()->SpawnActor<AActor>(DeathActor, Owner->GetActorLocation(), Owner->GetActorRotation());
		}
	}

	return DeathActorInstance;
}
