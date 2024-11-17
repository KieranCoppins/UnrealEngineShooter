// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UEShooter54Target : TargetRules
{
    public UEShooter54Target(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("UEShooter54");
        ExtraModuleNames.Add("PlayerModule");
        ExtraModuleNames.Add("WeaponsModule");
        ExtraModuleNames.Add("UtilitiesModule");
        ExtraModuleNames.Add("NPCModule");
        ExtraModuleNames.Add("TeamsModule");
    }
}
