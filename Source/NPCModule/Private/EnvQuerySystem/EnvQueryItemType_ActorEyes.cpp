// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvQuerySystem/EnvQueryItemType_ActorEyes.h"
#include "AITypes.h"
#include "EnvironmentQuery/EnvQueryTypes.h"

void UEnvQueryItemType_ActorEyes::SetContextHelper(FEnvQueryContextData& ContextData, const AActor* SingleActor)
{
	ContextData.ValueType = UEnvQueryItemType_ActorEyes::StaticClass();
	ContextData.NumValues = 1;
	ContextData.RawData.SetNumUninitialized(sizeof(FWeakObjectPtr));

	UEnvQueryItemType_Actor::SetValue(ContextData.RawData.GetData(), SingleActor);
}

void UEnvQueryItemType_ActorEyes::SetContextHelper(FEnvQueryContextData& ContextData, const TArray<const AActor*>& MultipleActors)
{
	ContextData.ValueType = UEnvQueryItemType_ActorEyes::StaticClass();
	ContextData.NumValues = MultipleActors.Num();
	ContextData.RawData.SetNumUninitialized(sizeof(FWeakObjectPtr) * MultipleActors.Num());

	checkf(ContextData.RawData.Num() == sizeof(FWeakObjectPtr) * MultipleActors.Num(), TEXT("Failed to allocate the appropriate amount of memory"));

	uint8* RawData = (uint8*)ContextData.RawData.GetData();
	for (int32 ActorIndex = 0; ActorIndex < MultipleActors.Num(); ActorIndex++)
	{
		UEnvQueryItemType_Actor::SetValue(RawData, MultipleActors[ActorIndex]);
		RawData += sizeof(FWeakObjectPtr);
	}
}

void UEnvQueryItemType_ActorEyes::SetContextHelper(FEnvQueryContextData& ContextData, const TArray<AActor*>& MultipleActors)
{
	ContextData.ValueType = UEnvQueryItemType_Actor::StaticClass();
	ContextData.NumValues = MultipleActors.Num();
	ContextData.RawData.SetNumUninitialized(sizeof(FWeakObjectPtr) * MultipleActors.Num());

	checkf(ContextData.RawData.Num() == sizeof(FWeakObjectPtr) * MultipleActors.Num(), TEXT("Failed to allocate the appropriate amount of memory"));

	uint8* RawData = (uint8*)ContextData.RawData.GetData();
	for (int32 ActorIndex = 0; ActorIndex < MultipleActors.Num(); ActorIndex++)
	{
		UEnvQueryItemType_Actor::SetValue(RawData, MultipleActors[ActorIndex]);
		RawData += sizeof(FWeakObjectPtr);
	}
}

FVector UEnvQueryItemType_ActorEyes::GetItemLocation(const uint8* RawData) const
{
	AActor* MyActor = UEnvQueryItemType_Actor::GetValue(RawData);
	if (MyActor)
	{
		FVector	 Location;
		FRotator Rotation;
		MyActor->GetActorEyesViewPoint(Location, Rotation);
		return Location;
	}
	return FAISystem::InvalidLocation;
}

FRotator UEnvQueryItemType_ActorEyes::GetItemRotation(const uint8* RawData) const
{
	AActor* MyActor = UEnvQueryItemType_Actor::GetValue(RawData);
	if (MyActor)
	{
		FVector	 Location;
		FRotator Rotation;
		MyActor->GetActorEyesViewPoint(Location, Rotation);
		return Rotation;
	}
	return FAISystem::InvalidRotation;
}
