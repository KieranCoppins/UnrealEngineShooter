// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class WeaponsModule : ModuleRules
{
    public WeaponsModule(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "UMG",
            "Niagara",
            });

        PrivateDependencyModuleNames.AddRange(new string[] {
            "UtilitiesModule",
            "PlayerModule",
            });
    }
}
