using UnrealBuildTool;
public class AurelEditorTarget : TargetRules
{
 public AurelEditorTarget(TargetInfo Target) : base(Target)
 {
  Type = TargetType.Editor;
  DefaultBuildSettings = BuildSettingsVersion.V5;
  IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
  ExtraModuleNames.Add("Aurel");
 }
}
