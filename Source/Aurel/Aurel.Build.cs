using UnrealBuildTool;
public class Aurel : ModuleRules
{
 public Aurel(ReadOnlyTargetRules Target) : base(Target)
 {
  PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;
  PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","InputCore","Json","RenderCore","RHI","glTFRuntime"});
 }
}
