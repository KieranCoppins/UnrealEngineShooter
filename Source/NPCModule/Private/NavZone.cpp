// Fill out your copyright notice in the Description page of Project Settings.

#include "NavZone.h"
#include "NpcManager.h"

void ANavZone::BeginPlay()
{
	Super::BeginPlay();

	if (ANpcManager* Manager = ANpcManager::GetInstance())
	{
		Manager->RegisterNavZone(this);
	}
}
