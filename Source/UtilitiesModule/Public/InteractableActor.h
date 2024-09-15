// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteracted, AActor* const, Interactor);

UCLASS(Abstract)
class UTILITIESMODULE_API AInteractableActor : public AActor
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = Interactable)
	virtual void Interact(AActor* const Interactor);

	UFUNCTION(BlueprintCallable, Category = Interactable)
	virtual FVector GetInteractableLocation() const;

	UFUNCTION(BlueprintCallable, Category = Interactable)
	virtual bool IsInteractable(AActor* const Interactor) const PURE_VIRTUAL(AInteractableActor::IsInteractable, return false;);

	UFUNCTION(BlueprintCallable, Category = Interactable)
	virtual FName GetName(AActor* const Interactor) const PURE_VIRTUAL(AInteractableActor::GetName, return FName(););

	UPROPERTY(BlueprintAssignable, Category = Interactable)
	FOnInteracted OnInteracted;
};
