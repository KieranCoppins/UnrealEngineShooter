// Fill out your copyright notice in the Description page of Project Settings.

#include "Accuracy/NpcAccuracyComponent.h"
#include "Accuracy/AccuracyConfig.h"

UNpcAccuracyComponent::UNpcAccuracyComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

float UNpcAccuracyComponent::GetAccuracy() const
{
	float Accuracy = 0.f;
	float TotalWeight = 0.f;

	for (UAccuracyConfig* Config : AccuracyConfigs)
	{
		TotalWeight += Config->GetWeight();
	}

	for (UAccuracyConfig* Config : AccuracyConfigs)
	{
		Accuracy += Config->CalculateAccuracy() * (Config->GetWeight() / TotalWeight);
	}

	return Accuracy;
}

// Called when the game starts
void UNpcAccuracyComponent::BeginPlay()
{
	Super::BeginPlay();

	for (UAccuracyConfig* Config : AccuracyConfigs)
	{
		Config->InitializeConfig(this);
	}
}
