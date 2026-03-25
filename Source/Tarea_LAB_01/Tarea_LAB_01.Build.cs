// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Tarea_LAB_01 : ModuleRules
{
	public Tarea_LAB_01(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });
	}
}
