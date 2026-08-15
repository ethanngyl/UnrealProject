// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Space : ModuleRules
{
	public Space(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });

		// Source is organized into Core/, Player/, Systems/, Interaction/ subfolders;
		// includes are module-root-relative (e.g. "Interaction/SSItem.h"), so the
		// module root must be on the include path.
		PrivateIncludePaths.Add(ModuleDirectory);
	}
}
