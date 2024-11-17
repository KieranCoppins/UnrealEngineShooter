// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UEShooter54EditorTarget : TargetRules
{
    public UEShooter54EditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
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
