// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class WeaponsModule : ModuleRules
{
    public WeaponsModule(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PrivateDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "UtilitiesModule",
            "UMG"
            });
    }
}
