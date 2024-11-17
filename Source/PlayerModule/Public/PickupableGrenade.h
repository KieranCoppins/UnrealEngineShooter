// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableActor.h"
#include "PickupableGrenade.generated.h"

/**
 * This interactable actor simply increments the player controller's grenade count.
 *
 * The very idea of a pickupable grenade is only valid with the player controller. AI's will simply throw a grenade as they do not have a limit on their grenades. On the player does.
 * Because of this, this will be inside the player module as in reality it is only coupled with the player controller and not the weapon.
 */
UCLASS()
class PLAYERMODULE_API APickupableGrenade : public AInteractableActor
{
	GENERATED_BODY()

public:
	APickupableGrenade();

	//////////////////////////////////////////////////////////////////////////
	// InteractableActor Impl

	virtual void	Interact(AActor* const Interactor) override;
	virtual FVector GetInteractableLocation() const override;
	virtual bool	IsInteractable(AActor* const Interactor) const override;
	virtual FName	GetName(AActor* const Interactor) const override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Components")
	class UStaticMeshComponent* Mesh;
};
