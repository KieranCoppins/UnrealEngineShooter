// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UEShooter54 : ModuleRules
{
    public UEShooter54(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "AIModule",
            "PlayerModule",
            "WeaponsModule",
            "NPCModule",
            });
    }
}
