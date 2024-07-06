// Fill out your copyright notice in the Description page of Project Settings.

#include "NpcSettings.h"

UNpcSettings::UNpcSettings(const FObjectInitializer& ObjectInitializer)
{
	typedef ETeamAttitude::Type EAttitude;
	TeamAttitudes = {
		{ EAttitude::Neutral, EAttitude::Hostile }, // Player vs Enemy
		{ EAttitude::Hostile, EAttitude::Neutral }	// Enemy vs Player
	};
}

const UNpcSettings* UNpcSettings::Get()
{
	return GetDefault<UNpcSettings>();
}

ETeamAttitude::Type UNpcSettings::GetAttitude(FGenericTeamId TeamA, FGenericTeamId TeamB)
{
	auto& TeamAttitudes = UNpcSettings::Get()->TeamAttitudes;
	ensure(TeamAttitudes.IsValidIndex(TeamA.GetId()));
	ensure(TeamAttitudes.IsValidIndex(TeamB.GetId()));

	auto& TeamAAttitudes = TeamAttitudes[TeamA.GetId()].Attitude;
	ensure(TeamAAttitudes.IsValidIndex(TeamB.GetId()));
	return TeamAAttitudes[TeamB.GetId()];
}
