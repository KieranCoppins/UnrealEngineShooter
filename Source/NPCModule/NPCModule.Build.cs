// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class NPCModule : ModuleRules
{
    public NPCModule(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PrivateDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "NavigationSystem",
            "PlayerModule",
            "WeaponsModule",
            });
    }
}
