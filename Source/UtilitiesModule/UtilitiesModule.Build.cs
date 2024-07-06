// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UtilitiesModule : ModuleRules
{
    public UtilitiesModule(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            });
    }
}
