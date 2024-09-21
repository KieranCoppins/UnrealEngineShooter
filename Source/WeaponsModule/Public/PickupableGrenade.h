// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableActor.h"
#include "PickupableGrenade.generated.h"

/**
 *
 */
UCLASS()
class WEAPONSMODULE_API APickupableGrenade : public AInteractableActor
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
