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
 Lens->SetActorLocationAndRotation(FVector(-276,-286,149),FRotator(-8,41,0));
}
void AAtelierVisitor::BeginPlay(){
 Super::BeginPlay();
 if(!IsLocalController())return;
 UWorld* World=GetWorld();
 Lens=World->SpawnActor<ACameraActor>();
 Lens->GetCameraComponent()->bConstrainAspectRatio=false;
 Lens->GetCameraComponent()->SetFieldOfView(79);
 ResetView();SetViewTarget(Lens);bEnableTouchEvents=true;
 SetInputMode(FInputModeGameOnly());
 TArray<uint8> Bytes;
 if(!FFileHelper::LoadFileToArray(Bytes,*FPaths::Combine(FPaths::ProjectContentDir(),TEXT("Scene/Kitchen.glb")))){
  UE_LOG(LogTemp,Error,TEXT("AUREL missing staged Kitchen.glb"));return;
 }
 FglTFRuntimeConfig Cfg;Cfg.bAllowExternalFiles=false;
 auto* Asset=UglTFRuntimeFunctionLibrary::glTFLoadAssetFromData(Bytes,Cfg);
 UStaticMesh* Mesh=Asset ? Asset->LoadStaticMesh(0,FglTFRuntimeStaticMeshConfig()) : nullptr;
 if(!Mesh){UE_LOG(LogTemp,Error,TEXT("AUREL kitchen import failed"));return;}
 auto* Room=World->SpawnActor<AStaticMeshActor>();
 auto* Body=Room->GetStaticMeshComponent();
 Body->SetMobility(EComponentMobility::Movable);
 Body->SetStaticMesh(Mesh);
 Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 auto Light=[World](FVector P,float Power,float Radius,FColor Color,bool Shadow){
  auto* L=World->SpawnActor<APointLight>(P,FRotator::ZeroRotator);
  auto* B=CastChecked<UPointLightComponent>(L->GetLightComponent());
  B->SetMobility(EComponentMobility::Movable);
  B->SetLightColor(FLinearColor::FromSRGBColor(Color));
  B->SetIntensity(Power);B->SetAttenuationRadius(Radius);
  B->SetSourceRadius(16);B->SetCastShadows(Shadow);
 };
 Light(FVector(-167,240,251),4200,850,FColor(255,240,225),true);
 Light(FVector(-180,-212,230),2500,800,FColor(255,242,224),true);
 Light(FVector(141,23,252),1900,650,FColor(255,229,193),true);
 for(int i=0;i<3;i++){
  Light(FVector(-43,-150+120*i,184),290,222,FColor(255,207,145),false);
  Light(FVector(252,-112+131*i,128),92,132,FColor(255,205,141),false);
 }
 UE_LOG(LogTemp,Display,TEXT("AUREL Walnut Atelier loaded"));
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
 FVector D=FRotator(0,Rot.Yaw,0).RotateVector(FVector(Move.X,Move.Y,0))*FMath::Min(.06f,Dt)*144;
 auto Clear=[](double X,double Y){
  return X>-331 && X<174 && Y>-341 && Y<365 &&
    !(X>-182 && X<67 && Y>-231 && Y<182);
 };
 if(Clear(Pos.X+D.X,Pos.Y))Pos.X+=D.X;
 if(Clear(Pos.X,Pos.Y+D.Y))Pos.Y+=D.Y;
 Lens->SetActorLocationAndRotation(Pos,Rot);
}
