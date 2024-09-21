// Fill out your copyright notice in the Description page of Project Settings.

#include "PickupableGrenade.h"
#include "BasePlayerController.h"

APickupableGrenade::APickupableGrenade()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
}

void APickupableGrenade::Interact(AActor* const Interactor)
{
	if (APawn* const InteractorPawn = Cast<APawn>(Interactor))
	{
		if (ABasePlayerController* const PlayerController = InteractorPawn->GetController<ABasePlayerController>())
		{
			if (PlayerController->PickupGrenade())
			{
				Destroy();
			}
		}
	}
}

FVector APickupableGrenade::GetInteractableLocation() const
{
	return GetActorLocation();
}

bool APickupableGrenade::IsInteractable(AActor* const Interactor) const
{
	if (APawn* const InteractorPawn = Cast<APawn>(Interactor))
	{
		if (ABasePlayerController* const PlayerController = InteractorPawn->GetController<ABasePlayerController>())
		{
			return PlayerController->GetGrenades() < PlayerController->MaxGrenades;
		}
	}
	return false;
}

FName APickupableGrenade::GetName(AActor* const Interactor) const
{
	return FName("Grenade");
}
