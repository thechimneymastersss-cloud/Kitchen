#include "Atelier.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "CoreGlobals.h"
#include "Components/SkyLightComponent.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "HAL/IConsoleManager.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SpotLight.h"
#include "Components/SpotLightComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "InputCoreTypes.h"
#include "glTFRuntimeAsset.h"
#include "glTFRuntimeFunctionLibrary.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl,Aurel,"Aurel");
AAtelierMode::AAtelierMode(){
 DefaultPawnClass=nullptr;
 PlayerControllerClass=AAtelierVisitor::StaticClass();
}
AAtelierVisitor::AAtelierVisitor(){bAutoManageActiveCameraTarget=false;}
namespace {
bool AurelTrial16(){return FParse::Param(FCommandLine::Get(),TEXT("AurelBlue"));}
bool AurelCorner16(){return FParse::Param(FCommandLine::Get(),TEXT("AurelCorner"));}
void AurelSet16(const TCHAR* Name,const TCHAR* Value){
 if(auto* C=IConsoleManager::Get().FindConsoleVariable(Name)){
  C->Set(Value,ECVF_SetByCode);
  UE_LOG(LogTemp,Display,TEXT("Aurel quality %s = %s"),Name,*C->GetString());
 }
}
bool AurelEnabled16(const TCHAR* Name){
 auto* C=IConsoleManager::Get().FindConsoleVariable(Name);
 return C && C->GetInt()>0;
}
}
void AAtelierVisitor::ResetView(){
 Lens->GetCameraComponent()->SetFieldOfView(86.f);
 // Optional fixed viewpoints for comparisons on the same streaming host.
 const bool bAisleView=FParse::Param(FCommandLine::Get(),TEXT("AurelAisle"));
 if(bAisleView || FParse::Param(FCommandLine::Get(),TEXT("AurelBrick"))){
  const FVector CameraStart=bAisleView ? FVector(5320.,9.,158.1) : FVector(6905.,-536.,163.);
  const FVector CameraTarget=bAisleView ? FVector(6710.,13.6,186.4) : FVector(6965.,-720.3,184.7);
  Lens->GetCameraComponent()->SetFieldOfView(bAisleView ? 71.508f : 44.498f);
  Lens->SetActorLocationAndRotation(CameraStart,(CameraTarget-CameraStart).Rotation());
  return;
 }
 if(AurelTrial16() || FParse::Param(FCommandLine::Get(),TEXT("AurelControl"))){
  const bool Close=AurelCorner16();
  const FVector Eye=Close ? FVector(7418.,-567.,132.) : FVector(7189.,-228.8,153.);
  const FVector Aim=Close ? FVector(7499.,-656.6,106.8) : FVector(7338.4,-694.4,137.);
  Lens->GetCameraComponent()->SetFieldOfView(Close ? 41.112f : 63.654f);
  Lens->SetActorLocationAndRotation(Eye,(Aim-Eye).Rotation());
  return;
 }
 Lens->SetActorLocationAndRotation(FVector(5090,0,161),FRotator(-5,0,0));
}
void AAtelierVisitor::BeginPlay(){
 Super::BeginPlay();
 if(!IsLocalController())return;
 UWorld* World=GetWorld();
 Lens=World->SpawnActor<ACameraActor>();
 Lens->GetCameraComponent()->bConstrainAspectRatio=false;
 Lens->GetCameraComponent()->SetFieldOfView(86);
 const bool bTrial=AurelTrial16();
 // Native-resolution profile for the entire gallery. Keep a clean fallback.
 const bool bClarity = !FParse::Param(FCommandLine::Get(),TEXT("AurelLegacy"))
                    && !FParse::Param(FCommandLine::Get(),TEXT("AurelControl"));
 auto& Look=Lens->GetCameraComponent()->PostProcessSettings;
 Look.bOverride_AutoExposureMethod=true; Look.AutoExposureMethod=AEM_Manual;
 Look.bOverride_AutoExposureApplyPhysicalCameraExposure=true; Look.AutoExposureApplyPhysicalCameraExposure=false;
 // Fixed photometric exposure prevents pumping as a pendant enters the frame.
 // Optional launch override, in stops, for commissioning on the streaming GPU.
 float AurelTrim=0.f;
 FParse::Value(FCommandLine::Get(),TEXT("AurelEV="),AurelTrim);
 Look.bOverride_AutoExposureBias=true;
 Look.AutoExposureBias=-5.64f+FMath::Clamp(AurelTrim,-2.f,2.f);
 Look.bOverride_VignetteIntensity=true; Look.VignetteIntensity=bTrial ? .055f : .11f;
 Look.bOverride_BloomIntensity=true; Look.BloomIntensity=bClarity ? .093f : .145f;
 Look.bOverride_AmbientOcclusionIntensity=true; Look.AmbientOcclusionIntensity=.66f;
 Look.bOverride_ScreenSpaceReflectionIntensity=true; Look.ScreenSpaceReflectionIntensity=86.f;
 Look.bOverride_ScreenSpaceReflectionQuality=true; Look.ScreenSpaceReflectionQuality=74.f;
 // UE 5.5 method 2 = screen-space indirect. No mesh distance fields required.
 Look.bOverride_DynamicGlobalIlluminationMethod=true;
 Look.DynamicGlobalIlluminationMethod=static_cast<EDynamicGlobalIlluminationMethod::Type>(2);
 if(bClarity){
  AurelSet16(TEXT("r.DynamicRes.OperationMode"),TEXT("0"));
  AurelSet16(TEXT("r.ScreenPercentage"),TEXT("100"));
  AurelSet16(TEXT("r.AntiAliasingMethod"),TEXT("4"));
  AurelSet16(TEXT("r.MaxAnisotropy"),TEXT("16"));
  // Retain native resolution. Preserve high-frequency detail in the temporal history.
  const bool bPriorClarity=FParse::Param(FCommandLine::Get(),TEXT("AurelClarity19"));
  if(!bPriorClarity){
   AurelSet16(TEXT("r.TSR.History.ScreenPercentage"),TEXT("200"));
   AurelSet16(TEXT("r.TSR.History.UpdateQuality"),TEXT("3"));
  }
  AurelSet16(TEXT("r.Tonemapper.Sharpen"),bPriorClarity?TEXT("0.42"):TEXT("0.6"));
  AurelSet16(TEXT("r.MotionBlurQuality"),TEXT("0"));
  AurelSet16(TEXT("r.DepthOfFieldQuality"),TEXT("0"));
  Look.bOverride_MotionBlurAmount=true; Look.MotionBlurAmount=0.f;
  Look.ScreenSpaceReflectionQuality=90.f;
 }
 if(bTrial){
  // Lumen only on an explicitly provisioned test machine. CVar checks
  // are prerequisites, not proof that runtime meshes have a traceable BLAS.
  if(FParse::Param(FCommandLine::Get(),TEXT("AurelLumen"))){
   if(AurelEnabled16(TEXT("r.RayTracing")) && AurelEnabled16(TEXT("r.Lumen.HardwareRayTracing"))
    && AurelEnabled16(TEXT("r.Lumen.DiffuseIndirect.Allow")) && AurelEnabled16(TEXT("r.Lumen.Reflections.Allow"))){
    Look.DynamicGlobalIlluminationMethod=EDynamicGlobalIlluminationMethod::Lumen;
    Look.bOverride_ReflectionMethod=true;
    Look.ReflectionMethod=EReflectionMethod::Lumen;
    UE_LOG(LogTemp,Display,TEXT("Aurel Blue requested Lumen. Verify coverage on the GPU."));
   }else{
    UE_LOG(LogTemp,Warning,TEXT("Aurel Blue skipped Lumen. Retaining screen-space GI."));
   }
  }
 }
 ResetView();SetViewTarget(Lens);bEnableTouchEvents=true;
 SetInputMode(FInputModeGameOnly());
 const TCHAR* SceneFiles[] = { TEXT("Scene/Kitchen.glb"), TEXT("Scene/Details.glb"), TEXT("Scene/Objects.glb") };
 for(const TCHAR* SceneFile : SceneFiles){
 TArray<uint8> Bytes;
 if(!FFileHelper::LoadFileToArray(Bytes,*FPaths::Combine(FPaths::ProjectContentDir(),SceneFile))){
  UE_LOG(LogTemp,Error,TEXT("AUREL missing staged %s"), SceneFile);continue;
 }
 FglTFRuntimeConfig Cfg;Cfg.bAllowExternalFiles=false;
 auto* Asset=UglTFRuntimeFunctionLibrary::glTFLoadAssetFromData(Bytes,Cfg);
 FglTFRuntimeStaticMeshConfig MeshOptions; MeshOptions.bUseHighPrecisionUVs=true;
 UStaticMesh* Mesh=Asset ? Asset->LoadStaticMesh(0,MeshOptions) : nullptr;
 if(!Mesh){UE_LOG(LogTemp,Error,TEXT("AUREL import failed for %s"), SceneFile);continue;}
 auto* Room=World->SpawnActor<AStaticMeshActor>();
 if(!Room)continue;
 auto* Body=Room->GetStaticMeshComponent();
 Body->SetMobility(EComponentMobility::Movable);
 Room->SetActorLocation(FVector(5000,0,0));
 Body->SetStaticMesh(Mesh);
 Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 }
 // AUREL V20. In this windowless gallery the floor and walls return light
 // to the ceiling. Approximate the broad floor return with a lower hemisphere.
 // No sky dome, external cubemap or unanchored local fill lights.
 auto* ReturnLight=NewObject<USkyLightComponent>(Lens,TEXT("AurelFloorReturn"));
 if(ReturnLight){
  ReturnLight->SetMobility(EComponentMobility::Movable);
  ReturnLight->SetWorldLocation(FVector(6280.,0.,170.));
  ReturnLight->SetLowerHemisphereColor(FLinearColor(1.f,.926f,.813f));
  ReturnLight->SetIntensity(32.f);
  ReturnLight->RegisterComponent();
 }
 // Source positions in room cm. Axis in Unreal coordinates.
 // RGB specifies the white balance relative to the neutral ceiling fixtures.
 struct FGalleryLamp {
  float X,Y,Z,DirX,DirY,DirZ,PeakCd,Inner,Outer,Reach,Radius,R,G,B,Spec;
 };
 static constexpr FGalleryLamp Fixtures[]={
  // Recessed under-cabinet lenses
  {1190.f, -699.473f, 148.7f, 0.089638f, 0.f, -0.995974f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1190.f, -595.236f, 148.7f, 0.089638f, 0.f, -0.995974f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1190.f, -437.368f, 148.7f, 0.089638f, 0.f, -0.995974f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1190.f, -371.741f, 148.7f, 0.089638f, 0.f, -0.995974f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {867.5f, 373.077f, 154.2f, -0.089638f, 0.f, -0.995974f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {867.5f, 442.68f, 154.2f, -0.089638f, 0.f, -0.995974f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {867.5f, 590.708f, 154.2f, -0.089638f, 0.f, -0.995974f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {867.5f, 663.397f, 154.2f, -0.089638f, 0.f, -0.995974f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {2471.243f, -691.9f, 154.5f, -0.f, 0.133786f, -0.99101f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {2404.703f, -691.9f, 154.5f, -0.f, 0.133786f, -0.99101f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {2258.715f, -691.9f, 154.5f, -0.f, 0.133786f, -0.99101f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {2192.079f, -691.9f, 154.5f, -0.f, 0.133786f, -0.99101f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  // Extractor task lenses
  {2371.214f, -675.682f, 151.072f, -0.f, -0.33035f, -0.943858f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {2292.226f, -675.682f, 151.072f, -0.f, -0.33035f, -0.943858f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1711.783f, 668.895f, 149.09f, -0.f, 0.33035f, -0.943858f, 85.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1641.017f, 668.895f, 149.09f, -0.f, 0.33035f, -0.943858f, 85.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1349.686f, 677.49f, 152.9f, -0.f, 0.33035f, -0.943858f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1258.794f, 677.49f, 152.9f, -0.f, 0.33035f, -0.943858f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1229.909f, -552.336f, 158.f, -0.355218f, 0.f, -0.934784f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {1229.909f, -471.184f, 158.f, -0.355218f, 0.f, -0.934784f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {845.674f, 476.944f, 151.9f, 0.355218f, 0.f, -0.934784f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  {845.674f, 555.716f, 151.9f, 0.355218f, 0.f, -0.934784f, 78.f, 40.000004f, 79.f, 154.f, 2.2f, 1.f, 0.876f, 0.726f, 0.26f},
  // Ceiling rows, wall washers and lounge
  {2499.36011f, -579.12f, 361.68f, -0.f, -0.488603f, -0.872506f, 1070.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {2316.47998f, -579.12f, 361.68f, -0.f, -0.488603f, -0.872506f, 1070.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {2133.6001f, -579.12f, 361.68f, -0.f, -0.488603f, -0.872506f, 1070.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1950.71997f, -579.12f, 361.68f, -0.f, -0.454326f, -0.890836f, 1360.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1767.83997f, -579.12f, 361.68f, -0.f, -0.454326f, -0.890836f, 1360.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1584.95996f, -579.12f, 361.68f, -0.f, -0.454326f, -0.890836f, 1360.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1402.07996f, -579.12f, 361.68f, -0.136021f, -0.398996f, -0.906808f, 1190.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1219.19995f, -579.12f, 361.68f, 0.162565f, -0.397381f, -0.903139f, 1190.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1036.31995f, -579.12f, 361.68f, -0.f, -0.52694f, -0.849903f, 891.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {853.44f, -579.12f, 361.68f, -0.f, -0.52694f, -0.849903f, 891.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {670.56f, -579.12f, 361.68f, -0.f, -0.52694f, -0.849903f, 891.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {522.67999f, -579.12f, 361.68f, 0.1160f, 0.064346f, -0.989927f, 407.50f, 31.f, 61.000001f, 556.f, 5.2f, 1.f, 0.94f, 0.856f, 0.42f},
  {452.67999f, -579.12f, 361.68f, -0.1160f, 0.064346f, -0.989927f, 407.50f, 31.f, 61.000001f, 556.f, 5.2f, 1.f, 0.94f, 0.856f, 0.42f},
  {304.79999f, -579.12f, 361.68f, -0.049833f, 0.064783f, -0.996654f, 815.f, 31.f, 61.000001f, 556.f, 5.2f, 1.f, 0.94f, 0.856f, 0.42f},
  {121.92f, -579.12f, 361.68f, -0.049833f, 0.064783f, -0.996654f, 815.f, 31.f, 61.000001f, 556.f, 5.2f, 1.f, 0.94f, 0.856f, 0.42f},
  {1192.88794f, -568.12903f, 361.68f, 0.1160f, 0.029784f, -0.992803f, 132.50f, 23.999994f, 58.999998f, 464.f, 2.6f, 1.f, 0.94f, 0.856f, 0.37f},
  {1122.88794f, -568.12903f, 361.68f, -0.1160f, 0.029784f, -0.992803f, 132.50f, 23.999994f, 58.999998f, 464.f, 2.6f, 1.f, 0.94f, 0.856f, 0.37f},
  {1059.88794f, -568.12903f, 361.68f, -0.f, 0.029986f, -0.99955f, 265.f, 23.999994f, 58.999998f, 464.f, 2.6f, 1.f, 0.94f, 0.856f, 0.37f},
  {961.888f, -568.12903f, 361.68f, -0.f, 0.029986f, -0.99955f, 265.f, 23.999994f, 58.999998f, 464.f, 2.6f, 1.f, 0.94f, 0.856f, 0.37f},
  {863.888f, -568.12903f, 361.68f, -0.f, 0.029986f, -0.99955f, 265.f, 23.999994f, 58.999998f, 464.f, 2.6f, 1.f, 0.94f, 0.856f, 0.37f},
  {765.888f, -568.12903f, 361.68f, -0.f, 0.029986f, -0.99955f, 265.f, 23.999994f, 58.999998f, 464.f, 2.6f, 1.f, 0.94f, 0.856f, 0.37f},
  {667.888f, -568.12903f, 361.68f, -0.f, 0.029986f, -0.99955f, 265.f, 23.999994f, 58.999998f, 464.f, 2.6f, 1.f, 0.94f, 0.856f, 0.37f},
  {2499.36011f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {2316.47998f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {2133.6001f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1950.71997f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1767.83997f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1584.95996f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1402.07996f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1219.19995f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1036.31995f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {853.44f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {670.56f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {522.67999f, -304.79999f, 361.68f, 0.1160f, -0.376792f, -0.919007f, 420.00f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {452.67999f, -304.79999f, 361.68f, -0.1160f, -0.376792f, -0.919007f, 420.00f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {304.79999f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 600.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {121.92f, -304.79999f, 361.68f, -0.f, -0.379353f, -0.925252f, 600.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {2499.36011f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {2316.47998f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {2133.6001f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1985.71997f, 304.79999f, 361.68f, 0.1160f, 0.376792f, -0.919007f, 420.00f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1915.71997f, 304.79999f, 361.68f, -0.1160f, 0.376792f, -0.919007f, 420.00f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1767.83997f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1584.95996f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1437.07996f, 304.79999f, 361.68f, 0.1160f, 0.376792f, -0.919007f, 420.00f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1367.07996f, 304.79999f, 361.68f, -0.1160f, 0.376792f, -0.919007f, 420.00f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1219.19995f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {1036.31995f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {853.44f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {670.56f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 840.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {522.67999f, 304.79999f, 361.68f, 0.1160f, 0.376792f, -0.919007f, 420.00f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {452.67999f, 304.79999f, 361.68f, -0.1160f, 0.376792f, -0.919007f, 420.00f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {304.79999f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 780.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {121.92f, 304.79999f, 361.68f, -0.f, 0.379353f, -0.925252f, 780.f, 26.000006f, 61.000001f, 595.f, 4.7f, 1.f, 0.94f, 0.856f, 0.42f},
  {2499.36011f, 579.12f, 361.68f, -0.f, 0.481919f, -0.876216f, 792.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {2316.47998f, 579.12f, 361.68f, -0.f, 0.481919f, -0.876216f, 792.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {2133.6001f, 579.12f, 361.68f, -0.f, 0.481919f, -0.876216f, 792.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1985.71997f, 579.12f, 361.68f, 0.1160f, 0.471942f, -0.873966f, 575.00f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1915.71997f, 579.12f, 361.68f, -0.1160f, 0.471942f, -0.873966f, 575.00f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1767.83997f, 579.12f, 361.68f, -0.f, 0.475149f, -0.879905f, 1150.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1584.95996f, 579.12f, 361.68f, -0.f, 0.475149f, -0.879905f, 1150.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1437.07996f, 579.12f, 361.68f, 0.1160f, 0.471942f, -0.873966f, 575.00f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1367.07996f, 579.12f, 361.68f, -0.1160f, 0.471942f, -0.873966f, 575.00f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1219.19995f, 579.12f, 361.68f, -0.f, 0.52694f, -0.849903f, 867.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {1036.31995f, 579.12f, 361.68f, -0.f, 0.52694f, -0.849903f, 867.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {853.44f, 579.12f, 361.68f, -0.104132f, 0.485947f, -0.867763f, 980.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {670.56f, 579.12f, 361.68f, -0.104132f, 0.485947f, -0.867763f, 980.f, 27.000003f, 64.000003f, 562.f, 4.6f, 1.f, 0.94f, 0.856f, 0.38f},
  {522.67999f, 579.12f, 361.68f, 0.1160f, -0.064346f, -0.989927f, 340.00f, 31.f, 61.000001f, 556.f, 5.2f, 1.f, 0.94f, 0.856f, 0.42f},
  {452.67999f, 579.12f, 361.68f, -0.1160f, -0.064346f, -0.989927f, 340.00f, 31.f, 61.000001f, 556.f, 5.2f, 1.f, 0.94f, 0.856f, 0.42f},
  {253.8f, 579.12f, 361.68f, -0.20131f, -0.20131f, -0.958618f, 680.f, 31.f, 61.000001f, 556.f, 5.2f, 1.f, 0.94f, 0.856f, 0.42f},
  {121.92f, 579.12f, 361.68f, -0.049833f, -0.064783f, -0.996654f, 680.f, 31.f, 61.000001f, 556.f, 5.2f, 1.f, 0.94f, 0.856f, 0.42f},
  // Globe and dome pendants
  {2353.76904f, -456.00001f, 199.789f, -0.f, 0.f, -1.f, 128.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2292.70605f, -456.00001f, 199.789f, -0.f, 0.f, -1.f, 128.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2231.64209f, -456.00001f, 199.789f, -0.f, 0.f, -1.f, 128.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2179.92993f, 405.955f, 218.077f, -0.f, 0.f, -1.f, 81.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2293.31494f, 410.019f, 218.077f, -0.f, 0.f, -1.f, 81.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2331.11011f, 418.62499f, 238.194f, -0.f, 0.f, -1.f, 81.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2142.13403f, 427.92f, 197.96001f, -0.f, 0.f, -1.f, 81.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2217.7251f, 437.90099f, 238.194f, -0.f, 0.f, -1.f, 81.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2255.52002f, 445.34999f, 197.96001f, -0.f, 0.f, -1.f, 81.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {2368.90601f, 450.045f, 197.96001f, -0.f, 0.f, -1.f, 81.f, 32.f, 73.999997f, 306.f, 12.3f, 1.f, 0.793f, 0.605f, 0.49f},
  {1341.12f, -507.18701f, 212.57001f, -0.f, 0.f, -1.f, 222.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  {304.79999f, 335.28f, 224.15199f, -0.f, 0.f, -1.f, 460.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  {304.79999f, 579.12f, 224.15199f, -0.f, 0.f, -1.f, 460.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  {922.888f, -410.129f, 195.7f, -0.f, 0.f, -1.f, 202.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  {802.888f, -410.129f, 195.7f, -0.f, 0.f, -1.f, 202.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  {682.888f, -410.129f, 195.7f, -0.f, 0.f, -1.f, 202.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  {1737.46399f, 457.20001f, 198.854f, -0.f, 0.f, -1.f, 161.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  {1676.40002f, 457.20001f, 198.854f, -0.f, 0.f, -1.f, 161.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  {1615.33606f, 457.20001f, 198.854f, -0.f, 0.f, -1.f, 161.f, 24.999998f, 58.999998f, 312.f, 9.7f, 1.f, 0.793f, 0.605f, 0.49f},
  // Joinery strips, accent lighting and Noir pendants
  {1491.69f, -690.252f, 147.515f, -0.f, 0.133786f, -0.99101f, 94.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1491.69f, -592.697f, 147.515f, -0.f, 0.133786f, -0.99101f, 94.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1491.69f, -495.143f, 147.515f, -0.f, 0.133786f, -0.99101f, 94.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1491.69f, -397.588f, 147.515f, -0.f, 0.133786f, -0.99101f, 94.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1852.842f, -693.42f, 153.6f, -0.f, 0.133786f, -0.99101f, 94.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1743.42f, -693.42f, 153.6f, -0.f, 0.133786f, -0.99101f, 94.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1633.998f, -693.42f, 153.6f, -0.f, 0.133786f, -0.99101f, 94.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1412.681f, -693.27f, 170.985f, -0.f, 0.133786f, -0.99101f, 157.f, 40.000004f, 79.f, 193.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1269.559f, -693.27f, 170.985f, -0.f, 0.133786f, -0.99101f, 157.f, 40.000004f, 79.f, 193.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {1142.91f, -589.906f, 265.f, -0.f, -0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {1142.91f, -496.155f, 265.f, -0.f, -0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {1142.91f, -402.405f, 265.f, -0.f, -0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {1142.91f, -308.654f, 265.f, -0.f, -0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {2523.13f, -585.022f, 170.985f, -0.f, 0.133786f, -0.99101f, 157.f, 40.000004f, 79.f, 193.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {2523.13f, -496.82f, 170.985f, -0.f, 0.133786f, -0.99101f, 157.f, 40.000004f, 79.f, 193.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {2523.13f, -408.618f, 170.985f, -0.f, 0.133786f, -0.99101f, 157.f, 40.000004f, 79.f, 193.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {2087.79f, -553.836f, 265.f, -0.f, -0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {2087.79f, -467.059f, 265.f, -0.f, -0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {2087.79f, -380.281f, 265.f, -0.f, -0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {2087.79f, -293.504f, 265.f, -0.f, -0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {1918.24f, -426.72f, 198.4f, -0.f, 0.f, -1.f, 211.f, 24.999998f, 58.999998f, 312.f, 4.f, 1.f, 0.793f, 0.605f, 0.49f},
  {1813.56f, -426.72f, 198.4f, -0.f, 0.f, -1.f, 211.f, 24.999998f, 58.999998f, 312.f, 4.f, 1.f, 0.793f, 0.605f, 0.49f},
  {1708.88f, -426.72f, 198.4f, -0.f, 0.f, -1.f, 211.f, 24.999998f, 58.999998f, 312.f, 4.f, 1.f, 0.793f, 0.605f, 0.49f},
  {1386.75f, 367.358f, 265.f, -0.f, 0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {1386.75f, 472.44f, 265.f, -0.f, 0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {1386.75f, 577.522f, 265.f, -0.f, 0.044955f, -0.998989f, 176.f, 26.000006f, 64.999998f, 390.f, 4.5f, 1.f, 0.876f, 0.726f, 0.24f},
  {790.077f, 693.27f, 170.985f, -0.f, -0.133786f, -0.99101f, 157.f, 40.000004f, 79.f, 193.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {701.04f, 693.27f, 170.985f, -0.f, -0.133786f, -0.99101f, 157.f, 40.000004f, 79.f, 193.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {612.003f, 693.27f, 170.985f, -0.f, -0.133786f, -0.99101f, 157.f, 40.000004f, 79.f, 193.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {2428.567f, 693.42f, 153.6f, -0.f, -0.133786f, -0.99101f, 74.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {2342.043f, 693.42f, 153.6f, -0.f, -0.133786f, -0.99101f, 74.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {2309.6f, 693.42f, 153.6f, -0.f, -0.133786f, -0.99101f, 74.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {2168.997f, 693.42f, 153.6f, -0.f, -0.133786f, -0.99101f, 74.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {2082.473f, 693.42f, 153.6f, -0.f, -0.133786f, -0.99101f, 74.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {986.f, -694.63f, 142.1f, -0.f, 0.133786f, -0.99101f, 85.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {895.667f, -694.63f, 142.1f, -0.f, 0.133786f, -0.99101f, 85.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {764.f, -694.63f, 142.1f, -0.f, 0.133786f, -0.99101f, 85.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  {715.f, -694.63f, 142.1f, -0.f, 0.133786f, -0.99101f, 85.f, 40.000004f, 79.f, 154.f, 3.5f, 1.f, 0.876f, 0.726f, 0.26f},
  // Two central linear ceiling runs
  {99.5f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {268.161f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {436.821f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {605.482f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {774.143f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {942.804f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1111.464f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1280.125f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1448.786f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1617.446f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1786.107f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1954.768f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {2123.429f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {2292.089f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {2460.75f, -146.3f, 359.6f, -0.f, 0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {99.5f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {268.161f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {436.821f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {605.482f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {774.143f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {942.804f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1111.464f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1280.125f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1448.786f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1617.446f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1786.107f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {1954.768f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {2123.429f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {2292.089f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  {2460.75f, 146.3f, 359.6f, -0.f, -0.128915f, -0.991656f, 731.f, 31.f, 61.000001f, 612.f, 6.5f, 1.f, 0.94f, 0.856f, 0.24f},
  // Five new diffused shelf channels
  {984.83333f, 704.f, 153.403f, -0.f, -0.278525f, -0.960429f, 52.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1028.5f, 704.f, 153.403f, -0.f, -0.278525f, -0.960429f, 52.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1072.16667f, 704.f, 153.403f, -0.f, -0.278525f, -0.960429f, 52.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1115.83333f, 704.f, 153.403f, -0.f, -0.278525f, -0.960429f, 52.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1159.5f, 704.f, 153.403f, -0.f, -0.278525f, -0.960429f, 52.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1203.16667f, 704.f, 153.403f, -0.f, -0.278525f, -0.960429f, 52.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1512.25f, 704.f, 139.077f, -0.f, -0.278525f, -0.960429f, 36.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1556.75f, 704.f, 139.077f, -0.f, -0.278525f, -0.960429f, 36.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1802.f, 704.f, 139.077f, -0.f, -0.278525f, -0.960429f, 36.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1846.f, 704.f, 139.077f, -0.f, -0.278525f, -0.960429f, 36.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1933.f, -704.f, 147.916f, -0.f, 0.278525f, -0.960429f, 36.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {1985.f, -704.f, 147.916f, -0.f, 0.278525f, -0.960429f, 36.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {528.f, 704.f, 148.831f, -0.f, -0.278525f, -0.960429f, 52.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
  {562.f, 704.f, 148.831f, -0.f, -0.278525f, -0.960429f, 52.f, 35.999999f, 76.f, 132.f, 3.7f, 1.f, 0.876f, 0.726f, 0.22f},
 };
 int32 ActiveLights=0;
 for(const FGalleryLamp& F:Fixtures){
  const FVector Location(5000.+F.X,F.Y,F.Z);
  const FVector Axis(F.DirX,F.DirY,F.DirZ);
  auto* Lamp=World->SpawnActor<ASpotLight>(Location,Axis.Rotation());
  if(!Lamp)continue;
  auto* Beam=CastChecked<USpotLightComponent>(Lamp->GetLightComponent());
  Beam->SetMobility(EComponentMobility::Movable);
  Beam->SetIntensityUnits(ELightUnits::Candelas);
  // Preserve the installed fixture locations. Broaden the sources on hard stone,
  // reduce the near-field task peaks and keep the upper cabinet faces legible.
  const bool bBlue=bTrial && F.X>=2020.f && F.Y< -180.f;
  const bool bTask = F.Z < 180.f;
  const bool bCeiling = F.Z > 300.f;
  const float Gain = !bBlue ? 1.f : bTask ? .72f : (bCeiling ? 1.115f : .95f);
  const float Size = !bBlue ? 1.f : bTask ? 1.6f : (bCeiling ? 1.45f : 1.f);
  const float Mix = !bBlue ? 0.f : bTask ? .23f : (bCeiling ? .14f : .05f);
  const FLinearColor Tint(F.R, F.G + (1.f - F.G) * Mix, F.B + (1.f - F.B) * Mix);
  Beam->SetLightColor(Tint);
  Beam->SetAttenuationRadius(F.Reach);
  Beam->SetOuterConeAngle(F.Outer);
  Beam->SetInnerConeAngle(bBlue && bCeiling ? F.Inner + 4.f : F.Inner);
  Beam->SetSourceRadius(F.Radius * Size);
  Beam->SetSoftSourceRadius(F.Radius * Size * (bBlue ? .78f : .64f));
  Beam->SetSpecularScale(F.Spec * (bBlue && bTask ? .83f : 1.f));
  Beam->SetShadowBias(.36f);
  Beam->SetCastShadows(true);
  // Keep the aisle lit at long range. Fade small task lights first.
  Beam->MaxDrawDistance=F.Z>300.f ? 2820.f : (F.Z>180.f ? 1880.f : 1480.f);
  Beam->MaxDistanceFadeRange=F.Z>300.f ? 245.f : 340.f;
  Beam->SetIntensity(F.PeakCd * Gain);
  ++ActiveLights;
 }
 UE_LOG(LogTemp,Display,TEXT("AUREL V20 | eight bays | %d lights | exposure %.2f"),ActiveLights,Look.AutoExposureBias);
}
void AAtelierVisitor::PlayerTick(float Dt){
 Super::PlayerTick(Dt);
 if(!Lens)return;
 if(WasInputKeyJustPressed(EKeys::R))ResetView();
 int32 W=0,H=0;GetViewportSize(W,H);
 if(W<=0 || H<=0)return;
 if(GFrameCounter%600==0){
  UE_LOG(LogTemp,Display,TEXT("AUREL V20 viewport %dx%d"),W,H);
 }
 FVector2D Move((IsInputKeyDown(EKeys::W)?1:0)-(IsInputKeyDown(EKeys::S)?1:0),
  (IsInputKeyDown(EKeys::D)?1:0)-(IsInputKeyDown(EKeys::A)?1:0));
 float MX=0,MY=0;GetInputMouseDelta(MX,MY);
 FRotator Rot=Lens->GetActorRotation();
 // Zoom the actual projection rather than magnifying the decoded video.
 UCameraComponent* DetailCamera=Lens->GetCameraComponent();
 auto Magnify=[DetailCamera](float Ratio){
  if(Ratio<=0.f)return;
  const float Tangent=FMath::Tan(FMath::DegreesToRadians(DetailCamera->FieldOfView*.5f));
  const float Fov=FMath::RadiansToDegrees(2.f*FMath::Atan(Tangent/Ratio));
  DetailCamera->SetFieldOfView(FMath::Clamp(Fov,32.f,86.f));
 };
 if(WasInputKeyJustPressed(EKeys::MouseScrollUp))Magnify(1.16f);
 if(WasInputKeyJustPressed(EKeys::MouseScrollDown))Magnify(1.f/1.16f);
 bool Touching=false;
 // Only use a two-finger pinch if both touches started in the look area.
 // Walking with one finger and looking with the other stays unchanged.
 float AX=0.f,AY=0.f,BX=0.f,BY=0.f;
 bool ADown=false,BDown=false;
 GetInputTouchState(ETouchIndex::Touch1,AX,AY,ADown);
 GetInputTouchState(ETouchIndex::Touch2,BX,BY,BDown);
 const bool Pinch=ADown && BDown && (Held[0]?!Walk[0]:AX>=W*.42f)
   && (Held[1]?!Walk[1]:BX>=W*.42f);
 if(Pinch && Held[0] && Held[1]){
  const float OldSpan=static_cast<float>((Last[0]-Last[1]).Size());
  const float NewSpan=static_cast<float>(FVector2D(AX-BX,AY-BY).Size());
  if(OldSpan>20.f && NewSpan>20.f)Magnify(FMath::Clamp(NewSpan/OldSpan,.78f,1.28f));
 }
 const float Sensitivity=DetailCamera->FieldOfView/86.f;
 for(int i=0;i<2;i++){
  float X=0,Y=0;bool Down=false;
  GetInputTouchState(i==0?ETouchIndex::Touch1:ETouchIndex::Touch2,X,Y,Down);
  FVector2D Q(X,Y);
  if(Down){
   Touching=true;
   if(!Held[i]){Anchor[i]=Last[i]=Q;Walk[i]=X<W*.42f;}
   if(Walk[i])Move+=FVector2D(Anchor[i].Y-Y,X-Anchor[i].X)/FMath::Max(40.f,FMath::Min(W,H)*.13f);
   else if(!Pinch){Rot.Yaw+=(X-Last[i].X)*135*Sensitivity/FMath::Max(W,1);Rot.Pitch-=(Y-Last[i].Y)*95*Sensitivity/FMath::Max(H,1);}
   Last[i]=Q;
  }
  Held[i]=Down;
 }
 if(!Touching){Rot.Yaw+=MX*.17*Sensitivity;Rot.Pitch+=MY*.17*Sensitivity;}
 Rot.Pitch=FMath::Clamp(Rot.Pitch,-77.,72.);
 if(Move.Size()>1)Move.Normalize();
 FVector Pos=Lens->GetActorLocation();
 FVector D=FRotator(0,Rot.Yaw,0).RotateVector(FVector(Move.X,Move.Y,0))*FMath::Min(.06f,Dt)*225;
 auto Clear=[](double X,double Y){
  const double Across=Y/30.48, Along=(X-5000)/30.48;
  if(FMath::Abs(Across)>=23.2 || Along<=.76 || Along>=82.85)return false;
  static const double Bounds[][4]={
   {-4,4,0.12,4},
   {11,10,2.95,1.2},
   {19,10,2.95,1.2},
   {-19,8,1.55,4.5},
   {-14,8,2,2},
   {-15,16,9,0.16},
   {-22.76,27,1.22,10.8},
   {-13.46,26.46,2.79,6.016},
   {16.5,16,7.5,0.16},
   {22.906,23,1.075,6.71},
   {16.035,28.55,5.685,1.065},
   {-15,38,9,0.16},
   {-22.906,44,1.075,5.71},
   {-16.705,39.43,5.015,1.065},
   {-16.705,48.57,5.015,1.065},
   {16,30,8,0.16},
   {22.906,38,1.075,7.71},
   {15,37,2.025,3.685},
   {-15,50,9,0.16},
   {-22.906,59.5,1.075,9.21},
   {-14.32,59.5,1.925,5.3},
   {15.5,46,8.5,0.16},
   {22.906,55,1.075,8.71},
   {15.805,47.42,5.915,1.065},
   {15.805,62.58,5.915,1.065},
   {15.32,55,1.925,3.05},
   {-15,69,9,0.16},
   {-22.906,76.5,1.075,7.21},
   {-16.055,82.49,5.665,1.065},
   {-15.32,75.22,1.925,3.05},
   {15,64,9,0.16},
   {22.906,74,1.075,9.71},
   {14,74,2.09,5.4}
  };
  for(const auto& Box:Bounds)
   if(FMath::Abs(Across-Box[0])<Box[2]+.65 && FMath::Abs(Along-Box[1])<Box[3]+.65)return false;
  return true;
 };
 if(Clear(Pos.X+D.X,Pos.Y))Pos.X+=D.X;
 if(Clear(Pos.X,Pos.Y+D.Y))Pos.Y+=D.Y;
 Lens->SetActorLocationAndRotation(Pos,Rot);
}
