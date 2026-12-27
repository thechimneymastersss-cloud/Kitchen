#include "Atelier.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/PointLight.h"
#include "Components/PointLightComponent.h"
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
void AAtelierVisitor::ResetView(){
 Lens->SetActorLocationAndRotation(FVector(5090,0,161),FRotator(-5,0,0));
}
void AAtelierVisitor::BeginPlay(){
 Super::BeginPlay();
 if(!IsLocalController())return;
 UWorld* World=GetWorld();
 Lens=World->SpawnActor<ACameraActor>();
 Lens->GetCameraComponent()->bConstrainAspectRatio=false;
 Lens->GetCameraComponent()->SetFieldOfView(86);
 auto& Look=Lens->GetCameraComponent()->PostProcessSettings;
 Look.bOverride_AutoExposureMethod=true; Look.AutoExposureMethod=AEM_Manual;
 Look.bOverride_AutoExposureApplyPhysicalCameraExposure=true; Look.AutoExposureApplyPhysicalCameraExposure=false;
 Look.bOverride_AutoExposureBias=true; Look.AutoExposureBias=-5.35f;
 ResetView();SetViewTarget(Lens);bEnableTouchEvents=true;
 SetInputMode(FInputModeGameOnly());
 TArray<uint8> Bytes;
 if(!FFileHelper::LoadFileToArray(Bytes,*FPaths::Combine(FPaths::ProjectContentDir(),TEXT("Scene/Kitchen.glb")))){
  UE_LOG(LogTemp,Error,TEXT("AUREL missing staged Kitchen.glb"));return;
 }
 FglTFRuntimeConfig Cfg;Cfg.bAllowExternalFiles=false;
 auto* Asset=UglTFRuntimeFunctionLibrary::glTFLoadAssetFromData(Bytes,Cfg);
 FglTFRuntimeStaticMeshConfig MeshOptions; MeshOptions.bUseHighPrecisionUVs=true;
 UStaticMesh* Mesh=Asset ? Asset->LoadStaticMesh(0,MeshOptions) : nullptr;
 if(!Mesh){UE_LOG(LogTemp,Error,TEXT("AUREL kitchen import failed"));return;}
 auto* Room=World->SpawnActor<AStaticMeshActor>();
 auto* Body=Room->GetStaticMeshComponent();
 Body->SetMobility(EComponentMobility::Movable);
 Room->SetActorLocation(FVector(5000,0,0));
 Body->SetStaticMesh(Mesh);
 Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 auto Light=[World](FVector P,float Power,float Radius,FColor Color,bool Shadow){
  auto* L=World->SpawnActor<APointLight>(P+FVector(5000,0,0),FRotator::ZeroRotator);
  auto* B=CastChecked<UPointLightComponent>(L->GetLightComponent());
  B->SetMobility(EComponentMobility::Movable);
  B->SetLightColor(FLinearColor::FromSRGBColor(Color));
  B->SetIntensityUnits(ELightUnits::Candelas); B->SetIntensity(Power);B->SetAttenuationRadius(Radius);
  B->SetSourceRadius(32);B->SetCastShadows(Shadow);
 };
 // Distances in centimetres. One shadowed key per bay, with softer counter fill.
 const double Bays[][2]={{822.96,-1},{701.04,1},{1341.12,-1},{1158.24,1},{1813.56,-1},{1676.40,1},{2331.72,-1},{2255.52,1}};
 for(int32 Index=0;Index<8;++Index){
  const auto& Bay=Bays[Index];
  const bool Noir=Index==4;
  const double X=Bay[0], Side=Bay[1];
  Light(FVector(X,Side*327,306),Noir ? 1040 : 570,540,FColor(255,245,231),true);
  if(Noir){
   Light(FVector(X,Side*185,158),390,330,FColor(255,248,235),false);
   Light(FVector(X,Side*480,298),580,360,FColor(255,245,229),false);
  }
  for(int k : {-1,1}){
   Light(FVector(X+k*112,Side*557,234),Noir ? 345 : 155,315,FColor(255,238,215),false);
   Light(FVector(X+k*90,Side*660,146),Noir ? 44 : 20,125,FColor(255,215,164),false);
  }
 }
 for(int j=0;j<7;++j)
  Light(FVector(173+360*j,0,295),395,520,FColor(255,248,238),false);
 for(int side : {-1,1})
  Light(FVector(242,side*440,290),540,510,FColor(255,242,226),true);
 UE_LOG(LogTemp,Display,TEXT("AUREL eight bays loaded"));
}
void AAtelierVisitor::PlayerTick(float Dt){
 Super::PlayerTick(Dt);
 if(!Lens)return;
 if(WasInputKeyJustPressed(EKeys::R))ResetView();
 int32 W,H;GetViewportSize(W,H);
 FVector2D Move((IsInputKeyDown(EKeys::W)?1:0)-(IsInputKeyDown(EKeys::S)?1:0),
  (IsInputKeyDown(EKeys::D)?1:0)-(IsInputKeyDown(EKeys::A)?1:0));
 float MX=0,MY=0;GetInputMouseDelta(MX,MY);
 FRotator Rot=Lens->GetActorRotation();
 bool Touching=false;
 for(int i=0;i<2;i++){
  float X=0,Y=0;bool Down=false;
  GetInputTouchState(i==0?ETouchIndex::Touch1:ETouchIndex::Touch2,X,Y,Down);
  FVector2D Q(X,Y);
  if(Down){
   Touching=true;
   if(!Held[i]){Anchor[i]=Last[i]=Q;Walk[i]=X<W*.42f;}
   if(Walk[i])Move+=FVector2D(Anchor[i].Y-Y,X-Anchor[i].X)/FMath::Max(40.f,FMath::Min(W,H)*.13f);
   else{Rot.Yaw+=(X-Last[i].X)*135/FMath::Max(W,1);Rot.Pitch-=(Y-Last[i].Y)*95/FMath::Max(H,1);}
   Last[i]=Q;
  }
  Held[i]=Down;
 }
 if(!Touching){Rot.Yaw+=MX*.17;Rot.Pitch+=MY*.17;}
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
