// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class PlayerModule : ModuleRules
{
    public PlayerModule(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "AIModule",
            "WeaponsModule",
            "TeamsModule"
            });

        PrivateDependencyModuleNames.AddRange(new string[] {
            "UtilitiesModule"
            });
    }
}
