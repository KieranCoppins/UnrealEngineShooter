// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TeamsModule : ModuleRules
{
    public TeamsModule(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "AIModule",
        });
    }
}
