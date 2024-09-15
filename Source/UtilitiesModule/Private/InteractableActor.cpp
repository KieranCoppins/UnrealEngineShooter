// Fill out your copyright notice in the Description page of Project Settings.

#include "InteractableActor.h"

void AInteractableActor::Interact(AActor* const Interactor)
{
	OnInteracted.Broadcast(Interactor);
}

FVector AInteractableActor::GetInteractableLocation() const
{
	return GetActorLocation();
}
