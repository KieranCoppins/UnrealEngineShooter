// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NpcAccuracyComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class NPCMODULE_API UNpcAccuracyComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UNpcAccuracyComponent();

	float GetAccuracy() const;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Instanced, Category = "Accuracy")
	TArray<TObjectPtr<class UAccuracyConfig>> AccuracyConfigs;
};
