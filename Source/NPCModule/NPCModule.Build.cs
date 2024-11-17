// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class NPCModule : ModuleRules
{
    public NPCModule(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "AIModule",
            "PlayerModule",
            "TeamsModule",
            "NavigationSystem",
            "DeveloperSettings",
        });

        PrivateDependencyModuleNames.AddRange(new string[] {
            "NavigationSystem",
            "WeaponsModule",
            "UtilitiesModule",
            });
    }
}
