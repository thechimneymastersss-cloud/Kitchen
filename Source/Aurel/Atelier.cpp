#include "Atelier.h"
#include <cstring>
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
// Plugin versions without this option retain their native loading policy.
template<typename T>
auto AurelMips24(T& Options, int) -> decltype(Options.MaterialsConfig.bGeneratesMipMaps=true, bool()) {
 Options.MaterialsConfig.bGeneratesMipMaps=true;
 return true;
}
template<typename T> bool AurelMips24(T&, long){return false;}
// V22 only. The layout fingerprint covers the header and the complete JSON chunk.
// Replace only verified numeric tokens, preserving all offsets, the texture data,
// mesh buffers, and the user's original files. Unknown layouts return unchanged.
static bool AurelSurfaces24(unsigned char* Data, int Length){
 struct FValue24 {int Offset; const char* Original; const char* Replacement;};
 const FValue24* Values=nullptr;
 int Count=0;
 int End=0;
 unsigned int Expected=0;
 switch(Length){
 case 104150844: { // Kitchen.glb
  static const FValue24 Table[]={
   // LM_Warm plaster
   {942,"0.68","0.85"},
   {829,"0.9897","0.91  "},
   // LM_Walnut Atelier
   {1312,"0.69","0.88"},
   {1229,"0.4987","0.48  "},
   {1143,"0.4","0.5"},
   {1147,"0.355","0.415"},
   {1153,"0.32","0.37"},
   // LM_Stone Walnut Atelier
   {1717,"0.86","1.24"},
   {1601,"0.3782","0.35  "},
   // Aurel 19 oil finish whiteoak
   {2561,"0.85","0.93"},
   {2479,"0.49","0.46"},
   // LM_Oak Residence
   {2936,"0.69","0.88"},
   {2853,"0.4987","0.48  "},
   // LM_Garden House
   {3360,"0.4","0.7"},
   {3244,"0.5013","0.47  "},
   {3144,"0.02541235757470131","0.034053           "},
   {3164,"0.06363049505501986","0.085265           "},
   {3184,"0.03272924089133739","0.043857           "},
   // LM_Nordic Light
   {3703,"0.69","0.88"},
   {3620,"0.4987","0.48  "},
   // LM_Noir Loft
   {4183,"0.4","0.7"},
   {4067,"0.5013","0.47  "},
   {3964,"0.014061450444161891","0.026014            "},
   {3985,"0.014061450444161891","0.026014            "},
   {4006,"0.014906255573034285","0.027577            "},
   // LM_Noir Loft
   {4583,"0.4","0.7"},
   {4467,"0.5013","0.47  "},
   {4364,"0.014061450444161891","0.026014            "},
   {4385,"0.014061450444161891","0.026014            "},
   {4406,"0.014906255573034285","0.027577            "},
   // Aurel 19 hand finished russet
   {4959,"0.5","0.7"},
   {4845,"0.46","0.43"},
   // LM_Blue Salon
   {5337,"0.54","0.65"},
   {5222,"0.446","0.47 "},
   // LM_Blue Salon
   {5684,"0.54","0.65"},
   {5569,"0.446","0.47 "},
   // LM_Pearl Gallery
   {6075,"0.4","0.7"},
   {5959,"0.5013","0.47  "},
   // LM_Pearl Gallery
   {6528,"0.4","0.7"},
   {6412,"0.5013","0.47  "},
   // LM_Espresso oak
   {7346,"0.69","0.88"},
   {7263,"0.4987","0.48  "},
   {7177,"0.19","0.22"},
   {7182,"0.18","0.21"},
   {7187,"0.17","0.2 "},
   // LM_Smoked walnut
   {7700,"0.69","0.88"},
   {7618,"0.437","0.48 "},
   {7532,"0.31","0.36"},
   {7537,"0.31","0.36"},
   {7542,"0.29","0.34"},
   // LM_Mineral plaster
   {8112,"0.68","0.85"},
   {7999,"0.9897","0.91  "},
   // Aurel 19 blackened oak
   {8476,"0.78","0.93"},
   {8393,"0.523","0.46 "},
   {8303,"0.297","0.33 "},
   {8309,"0.176","0.195"},
   {8315,"0.094","0.104"},
   // Honed splash 24
   {8840,"0.86","1.24"},
   {8725,"0.452","0.41 "},
   // LM_Stone Garden House
   {9243,"0.86","1.24"},
   {9127,"0.3782","0.35  "},
   // Honed splash 26
   {9598,"0.86","1.24"},
   {9483,"0.452","0.41 "},
   // LM_Stone Noir Loft
   {9956,"0.86","1.24"},
   {9841,"0.339","0.35 "},
   // Aurel 19 honed mineral
   {10324,"0.84","1.95"},
   {10209,"0.472","0.405"},
   // LM_Stone Blue Salon
   {10738,"0.86","1.24"},
   {10623,"0.339","0.35 "},
   // LM_Stone Pearl Gallery
   {11148,"0.86","1.24"},
   {11033,"0.339","0.35 "},
   // Charred ash
   {12318,"0.69","0.88"},
   {12236,"0.526","0.48 "},
   // Walnut Atelier
   {13361,"0.69","0.88"},
   {13279,"0.447","0.48 "},
   // Stone Walnut Atelier
   {13772,"0.86","1.24"},
   {13656,"0.3782","0.35  "},
   // Bookmatched marble
   {15549,"0.86","1.24"},
   {15434,"0.306","0.35 "},
   // Aurel 19 oil finish slats
   {15919,"0.85","0.93"},
   {15837,"0.49","0.46"},
   {15747,"0.291","0.323"},
   {15753,"0.164","0.182"},
   {15759,"0.095","0.105"},
   // Oak Residence
   {16278,"0.69","0.88"},
   {16195,"0.4987","0.48  "},
   // Garden House
   {16699,"0.4","0.7"},
   {16583,"0.5013","0.47  "},
   {16483,"0.02541235757470131","0.034053           "},
   {16503,"0.06363049505501986","0.085265           "},
   {16523,"0.03272924089133739","0.043857           "},
   // Blue Salon
   {17056,"0.54","0.65"},
   {16941,"0.446","0.47 "},
   // Pearl Gallery
   {17444,"0.4","0.7"},
   {17328,"0.5013","0.47  "},
   // Nordic Light
   {17861,"0.69","0.88"},
   {17779,"0.526","0.48 "},
   // LM_Oak Residence
   {18549,"0.69","0.88"},
   {18466,"0.4987","0.48  "},
   // Walnut
   {19879,"0.69","0.88"},
   {19746,"0.4987","0.48  "},
   // Studio Dark oak
   {21667,"0.69","0.88"},
   {21534,"0.4987","0.48  "},
   // LM_Garden House
   {23615,"0.4","0.7"},
   {23499,"0.5013","0.47  "},
   {23399,"0.02541235757470131","0.034053           "},
   {23419,"0.06363049505501986","0.085265           "},
   {23439,"0.03272924089133739","0.043857           "},
   // LM_Stone Oak Residence
   {24023,"0.86","1.24"},
   {23908,"0.339","0.35 "},
   // LM_Stone Garden House
   {24431,"0.86","1.24"},
   {24316,"0.339","0.35 "},
   // LM_Stone Nordic Light
   {24786,"0.86","1.24"},
   {24671,"0.339","0.35 "},
   // LM_Nordic Light
   {25146,"0.69","0.88"},
   {25063,"0.4987","0.48  "},
   // Stone Pearl Gallery
   {25603,"0.86","1.24"},
   {25488,"0.339","0.35 "},
   // Oak Residence
   {25957,"0.69","0.88"},
   {25874,"0.4987","0.48  "},
   // Bookmatched marble
   {26307,"0.86","1.24"},
   {26191,"0.3782","0.35  "},
   // LM_Stone Blue Salon
   {26712,"0.86","1.24"},
   {26596,"0.3782","0.35  "},
   // LM_Stone Noir Loft
   {27095,"0.86","1.24"},
   {26979,"0.3782","0.35  "},
   // LM_Stone Oak Residence
   {27503,"0.86","1.24"},
   {27387,"0.3782","0.35  "},
   // LM_Stone Garden House
   {27912,"0.86","1.24"},
   {27796,"0.3782","0.35  "},
   // Honed splash 25
   {28279,"0.86","1.24"},
   {28164,"0.452","0.41 "},
   // Honed splash 28
   {28640,"0.83","1.24"},
   {28525,"0.412","0.41 "},
   // Honed splash 30
   {29028,"0.86","1.24"},
   {28913,"0.452","0.41 "},
   // Honed splash 31
   {29389,"0.86","1.24"},
   {29274,"0.452","0.41 "},
   // Honed splash 43
   {29742,"0.86","1.24"},
   {29627,"0.452","0.41 "},
   // Aurel 20 Ware 0
   {30179,"0.75","0.95"},
   {29958,"0.384","0.42 "},
   // Aurel 20 Tin glaze
   {30509,"0.6","0.9"},
   {30307,"0.313","0.29 "},
   // Aurel 20 Ash glaze
   {30839,"0.6","0.9"},
   {30636,"0.33","0.29"},
   // Aurel 20 Ware 1
   {31175,"0.75","0.95"},
   // Aurel 20 Raw biscuit
   {31506,"0.6","0.9"},
   {31302,"0.782","0.42 "},
   // Aurel 20 Ware 4
   {31843,"0.75","0.95"},
   {31633,"0.384","0.42 "},
   // Aurel 20 Ware 5
   {32191,"0.75","0.95"},
   // Aurel 21 Oak parquet1
   {33938,"0.82","1.04"},
   {33720,"0.5892959251407621","0.52              "},
   {33631,"0.438463","0.477925"},
   {33640,"0.33417009389227453","0.364245           "},
   {33660,"0.30461835526343467","0.332034           "},
   // Aurel 21 Oak parquet3
   {34325,"0.82","1.04"},
   {34108,"0.595902812459987","0.52             "},
   {34008,"0.47725199999999995","0.520205           "},
   {34028,"0.36425842754140303","0.397042           "},
   {34048,"0.31235651366499023","0.340469           "},
   // Aurel 21 Oak parquet6
   {34702,"0.82","1.04"},
   {34484,"0.5848326491398013","0.52              "},
   {34395,"0.536663","0.584963"},
   {34404,"0.42138259801975575","0.459307           "},
   {34424,"0.34656727996119996","0.377758           "},
   // Aurel 21 Oak parquet4
   {35074,"0.82","1.04"},
   {34857,"0.603362900500048","0.52             "},
   {34772,"0.491","0.535"},
   {34778,"0.3867871504489874","0.421598          "},
   {34797,"0.34244907020836035","0.373269           "},
   // Aurel 21 Oak parquet5
   {35449,"0.82","1.04"},
   {35231,"0.6393883575218288","0.52              "},
   {35144,"0.511131","0.557133"},
   {35153,"0.3911974527656524","0.426405          "},
   {35172,"0.3299502643157778","0.359646          "},
   // Aurel 21 Oak parquet2
   {35823,"0.82","1.04"},
   {35605,"0.6416807473987014","0.52              "},
   {35519,"0.462522","0.504149"},
   {35528,"0.365104926651949","0.397964         "},
   {35546,"0.2952391924136558","0.321811          "},
   // Aurel 21 Oak parquet7
   {36210,"0.82","1.04"},
   {35992,"0.6201271736492361","0.52              "},
   {35893,"0.5744699999999999","0.626172          "},
   {35912,"0.44137509709805683","0.481099           "},
   {35932,"0.40068971033806594","0.436752           "},
   // Aurel 21 Oak parquet0
   {36561,"0.82","1.04"},
   {36356,"0.612","0.52 "},
   {36280,"0.39771","0.4335 "},
   {36288,"0.31416498000000004","0.34244            "},
   {36308,"0.26406","0.28783"},
  };
  Values=Table; Count=int(sizeof(Table)/sizeof(Table[0]));
  End=212924; Expected=2118626533u; break;
 }
 case 104112732: { // Details.glb
  static const FValue24 Table[]={
   // Atelier Inox
   {5972,"0.73","0.39"},
   {5860,"0.407","0.395"},
   // Aurel 19 oil finish walnut
   {13524,"0.85","0.94"},
   {13390,"0.403","0.45 "},
   {13351,"0.202","0.226"},
   {13357,"0.118","0.132"},
   {13363,"0.083","0.093"},
   // Aurel 19 rose clay plaster
   {21079,"1.35","1.49"},
   {20817,"0.949","0.91 "},
   // Aurel 19 kiln glaze 5
   {21833,"0.88","1.12"},
   {21591,"0.43","0.45"},
   // Aurel 19 kiln glaze 4
   {22263,"0.88","1.12"},
   {22003,"0.43","0.45"},
   // Aurel 19 kiln glaze 1
   {22681,"0.88","1.12"},
   {22421,"0.43","0.45"},
   // Aurel 19 kiln glaze 0
   {23084,"0.88","1.12"},
   {22825,"0.43","0.45"},
   // Aurel 19 kiln glaze 2
   {23481,"0.88","1.12"},
   {23230,"0.43","0.45"},
   // Aurel 19 kiln glaze 3
   {23857,"0.88","1.12"},
   {23609,"0.43","0.45"},
  };
  Values=Table; Count=int(sizeof(Table)/sizeof(Table[0]));
  End=137408; Expected=2982518902u; break;
 }
 case 98313988: { // Objects.glb
  static const FValue24 Table[]={
   // Atelier PH ceramic_vase_02_diff_1k
   {519,"1.08","0.85"},
   {407,"0.384","0.31 "},
   // Atelier PH ceramic_vase_01_diff_1k
   {985,"0.65","0.85"},
   {873,"0.294","0.31 "},
   // Atelier PH ceramic_vase_04_diff_1k
   {3584,"1.08","0.85"},
   {3469,"0.384","0.31 "},
   // Atelier PH ceramic_vase_03_diff_1k
   {4036,"1.08","0.85"},
   {3921,"0.384","0.31 "},
   // Aurel 19 ceramic dome
   {6066,"1.18","0.91"},
   {5840,"0.61","0.35"},
   // Aurel 19 radiant enamel
   {6814,"0.32","0.91"},
   {6636,"0.43","0.35"},
   // Aurel 19 spun dome
   {7573,"0.49","0.91"},
   {7370,"0.335","0.35 "},
   // Aurel 19 buff porcelain
   {8657,"0.77","0.91"},
   {8438,"0.382","0.35 "},
   // Aurel 19 bare clay
   {8968,"0.6","0.9"},
   {8784,"0.77","0.35"},
   // Aurel 19 celadon
   {9297,"0.77","0.91"},
   {9093,"0.382","0.35 "},
   // Aurel 19 mushroom
   {9639,"0.77","0.91"},
   {9424,"0.382","0.35 "},
   // Aurel 19 obsidian
   {9962,"0.77","0.91"},
   {9767,"0.382","0.35 "},
   // Aurel 20 Stock 7
   {11385,"0.98","1.23"},
   {11189,"0.974","0.89 "},
   // Aurel 20 Stock 2
   {11710,"0.98","1.23"},
   {11513,"0.974","0.89 "},
   // Aurel 20 Stock 5
   {12047,"0.98","1.23"},
   {11838,"0.974","0.89 "},
   // Aurel 20 Stock 4
   {12357,"0.98","1.23"},
   {12174,"0.974","0.89 "},
   // Aurel 20 Stock 6
   {12680,"0.98","1.23"},
   {12484,"0.974","0.89 "},
   // Aurel 20 Stock 1
   {12992,"0.98","1.23"},
   {12808,"0.974","0.89 "},
   // Aurel 20 Stock 0
   {13317,"0.98","1.23"},
   {13120,"0.974","0.89 "},
   // Aurel 20 Stock 3
   {13641,"0.98","1.23"},
   {13444,"0.974","0.89 "},
   // Aurel 20 Ware 3
   {14191,"0.75","0.95"},
   {13991,"0.492","0.42 "},
   // Aurel 20 Tin glaze
   {14521,"0.6","0.9"},
   {14319,"0.313","0.29 "},
   // Aurel 20 Raw biscuit
   {14851,"0.6","0.9"},
   {14647,"0.782","0.42 "},
   // Aurel 20 Ware 1
   {15187,"0.75","0.95"},
   // Aurel 20 Ash glaze
   {15518,"0.6","0.9"},
   {15315,"0.33","0.29"},
   // Aurel 20 Ware 0
   {15865,"0.75","0.95"},
   {15644,"0.384","0.42 "},
   // Aurel 20 Ware 5
   {16213,"0.75","0.95"},
   // Aurel 20 Ware 4
   {16551,"0.75","0.95"},
   {16341,"0.384","0.42 "},
   // Aurel 20 Ware 2
   {16879,"0.75","0.95"},
   {16679,"0.456","0.42 "},
   // Aurel 20 Ware 6
   {17196,"0.75","0.95"},
   {17007,"0.456","0.42 "},
  };
  Values=Table; Count=int(sizeof(Table)/sizeof(Table[0]));
  End=105972; Expected=3976738878u; break;
 }
 default: return false;
 }
 if(!Data || End>Length) return false;
 unsigned int Signature=2166136261u;
 for(int I=0;I<End;++I) Signature=(Signature^Data[I])*16777619u;
 if(Signature!=Expected) return false;
 for(int I=0;I<Count;++I){
  const auto& V=Values[I];
  const int Width=int(std::strlen(V.Original));
  if(V.Offset<20 || V.Offset>End-Width || int(std::strlen(V.Replacement))!=Width
    || std::memcmp(Data+V.Offset,V.Original,Width)!=0) return false;
 }
 for(int I=0;I<Count;++I){
  const auto& V=Values[I];
  std::memcpy(Data+V.Offset,V.Replacement,std::strlen(V.Original));
 }
 return true;
}

// AUREL V26. V25 files already contain the V24 material adjustments.
// A header signature identifies the layout only. Never edit a V25 buffer.
bool AurelEmbedded25(const unsigned char* Data,int Length){
 if(!Data)return false;
 int End=0;
 unsigned int Expected=0;
 switch(Length){
 case 150991220: End=229228; Expected=1089631557u; break; // Kitchen.glb
 case 109367068: End=143000; Expected=4243247447u; break; // Details.glb
 case 99764396: End=109412; Expected=2795457476u; break; // Objects.glb
 default:return false;
 }
 if(Length<End)return false;
 unsigned int Value=2166136261u;
 for(int I=0;I<End;++I)Value=(Value^Data[I])*16777619u;
 return Value==Expected;
}
bool AurelStable26(){
 static const bool Enabled=!FParse::Param(FCommandLine::Get(),TEXT("AurelV24"))
     && !FParse::Param(FCommandLine::Get(),TEXT("AurelV22"))
     && !FParse::Param(FCommandLine::Get(),TEXT("AurelControl"))
     && !FParse::Param(FCommandLine::Get(),TEXT("AurelLegacy"))
     && !FParse::Param(FCommandLine::Get(),TEXT("AurelBlue"));
 return Enabled;
}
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
 if(FParse::Param(FCommandLine::Get(),TEXT("AurelNoir"))){
  const FVector Eye(6814.,-143.,155.);
  const FVector Aim(6814.,-691.,137.);
  Lens->GetCameraComponent()->SetFieldOfView(75.f);
  Lens->SetActorLocationAndRotation(Eye,(Aim-Eye).Rotation());
  return;
 }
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
 const bool bStable=AurelStable26();
 const bool bTrial=AurelTrial16();
 // Keep the previous renderer available for matched-view comparisons.
 const bool bBalanced = !FParse::Param(FCommandLine::Get(),TEXT("AurelV22"))
     && !FParse::Param(FCommandLine::Get(),TEXT("AurelControl")) && !bTrial;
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
 Look.AutoExposureBias=(bBalanced ? -5.04f : -5.64f)+FMath::Clamp(AurelTrim,-2.f,2.f);
 if(bBalanced){
  // Compress broad bright/dark regions separately, preserving local detail.
  Look.bOverride_LocalExposureShadowContrastScale=true;
  Look.LocalExposureShadowContrastScale=.72f;
  Look.bOverride_LocalExposureHighlightContrastScale=true;
  Look.LocalExposureHighlightContrastScale=.85f;
 }
 Look.bOverride_VignetteIntensity=true; Look.VignetteIntensity=bBalanced ? .025f : (bTrial ? .055f : .11f);
 Look.bOverride_BloomIntensity=true; Look.BloomIntensity=bClarity ? .093f : .145f;
 Look.bOverride_AmbientOcclusionIntensity=true; Look.AmbientOcclusionIntensity=bBalanced ? .40f : .66f;
 Look.bOverride_ScreenSpaceReflectionIntensity=true; Look.ScreenSpaceReflectionIntensity=bBalanced ? 52.f : 86.f;
 Look.bOverride_ScreenSpaceReflectionQuality=true; Look.ScreenSpaceReflectionQuality=74.f;
 // UE 5.5 method 2 = screen-space indirect. No mesh distance fields required.
 Look.bOverride_DynamicGlobalIlluminationMethod=true;
 Look.DynamicGlobalIlluminationMethod=static_cast<EDynamicGlobalIlluminationMethod::Type>(2);
 if(bStable){
  // The room has constant illumination. Do not change the luminance curve
  // when an appliance or a bright expanse of marble fills the screen.
  Look.AutoExposureBias=-5.00f+FMath::Clamp(AurelTrim,-2.f,2.f);
  Look.LocalExposureShadowContrastScale=1.f;
  Look.LocalExposureHighlightContrastScale=1.f;
  Look.VignetteIntensity=0.f;
  Look.BloomIntensity=.072f;
  Look.AmbientOcclusionIntensity=.26f;
  // Use the scene's precomputed return plus fixed lighting for diffuse.
  // Keep low-weight screen reflections on glossy materials only.
  Look.DynamicGlobalIlluminationMethod=EDynamicGlobalIlluminationMethod::None;
  Look.bOverride_ReflectionMethod=true;
  Look.ReflectionMethod=EReflectionMethod::ScreenSpace;
  Look.ScreenSpaceReflectionIntensity=30.f;
  Look.bOverride_ScreenSpaceReflectionMaxRoughness=true;
  Look.ScreenSpaceReflectionMaxRoughness=.52f;
  AurelSet16(TEXT("r.SSR.Quality"),TEXT("3"));
  AurelSet16(TEXT("r.SSR.Temporal"),TEXT("1"));
  AurelSet16(TEXT("r.MinScreenRadiusForLights"),TEXT("0"));
 }
 if(bBalanced && FParse::Param(FCommandLine::Get(),TEXT("AurelNoScreen"))){
  // Diagnostic only. Compare against the same fixed view with both effects on.
  Look.DynamicGlobalIlluminationMethod=EDynamicGlobalIlluminationMethod::None;
  Look.ScreenSpaceReflectionIntensity=0.f;
  AurelSet16(TEXT("r.SSR.Quality"),TEXT("0"));
 }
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
  if(bBalanced) AurelSet16(TEXT("r.TSR.ShadingRejection.Flickering"),TEXT("1"));
  AurelSet16(TEXT("r.Tonemapper.Sharpen"),bStable ? TEXT("0.20") : bBalanced ? TEXT("0.32") : (bPriorClarity?TEXT("0.42"):TEXT("0.6")));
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
 // Diagnostic byte counts for comparison to the mounted scene files.
 UE_LOG(LogTemp,Display,TEXT("AUREL V26 %s %d bytes"),SceneFile,Bytes.Num());
 if(bBalanced && !FParse::Param(FCommandLine::Get(),TEXT("AurelRawMaterials"))){
  if(AurelEmbedded25(Bytes.GetData(),Bytes.Num())){
   UE_LOG(LogTemp,Display,TEXT("AUREL V26 found embedded V25 materials for %s"),SceneFile);
  } else if(AurelSurfaces24(Bytes.GetData(),Bytes.Num())){
   UE_LOG(LogTemp,Display,TEXT("AUREL V26 matched V22 surfaces for %s"),SceneFile);
  } else {
   UE_LOG(LogTemp,Warning,TEXT("AUREL V26 unmatched scene, using original materials for %s"),SceneFile);
  }
 }
 FglTFRuntimeConfig Cfg;Cfg.bAllowExternalFiles=false;
 auto* Asset=UglTFRuntimeFunctionLibrary::glTFLoadAssetFromData(Bytes,Cfg);
 FglTFRuntimeStaticMeshConfig MeshOptions; MeshOptions.bUseHighPrecisionUVs=true;
 if(bBalanced && !FParse::Param(FCommandLine::Get(),TEXT("AurelNoMips"))){
  if(!AurelMips24(MeshOptions,0)){
   UE_LOG(LogTemp,Warning,TEXT("AUREL V26 runtime has no bGeneratesMipMaps option"));
  }
 }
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
 // AUREL V24. In this windowless gallery the floor and walls return light
 // to the ceiling. Approximate the broad floor return with a lower hemisphere.
 // No sky dome, external cubemap or unanchored local fill lights.
 auto* ReturnLight=NewObject<USkyLightComponent>(Lens,TEXT("AurelFloorReturn"));
 if(ReturnLight){
  ReturnLight->SetMobility(EComponentMobility::Movable);
  ReturnLight->SetWorldLocation(FVector(6280.,0.,170.));
  ReturnLight->SetLowerHemisphereColor(FLinearColor(1.f,.926f,.813f));
  ReturnLight->SetIntensity(bStable ? 51.f : bBalanced ? 48.f : 32.f);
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
 // Aim the existing two aisle rows towards the displays. Approximate
 // diffuse return with a low-specular wash. Keep the keys and pendants shadowed.
 auto Tune24=[](FGalleryLamp& F)->bool {
  if(F.Z>359.f && F.Z<360.f){
   F.DirX=0.f; F.DirY=F.Y<0.f ? -.64f : .64f; F.DirZ=-.768375f;
   F.PeakCd=1150.f; F.Reach=790.f; F.Inner=43.f; F.Outer=77.f; F.Spec=.08f;
   return false;
  }
  if(F.Z>300.f){
   F.PeakCd*=.82f; F.Inner+=4.f; F.Outer+=5.f;
   return true;
  }
  if(F.Z<180.f){
   F.PeakCd*=.49f; F.Inner=44.f;
   // End the task wash above the floor, even without a shadow map.
   F.Reach=F.Z-36.f;
   return false;
  }
  if(F.Z<250.f){
   F.PeakCd*=.85f; F.Inner+=3.f; F.Outer+=5.f;
   return true;
  }
  F.PeakCd*=.72f;
  return true;
 };
 // Keep location and direction fixed. Bias the diffuse return towards the
 // fronts of the deeper bays. Preserve the overhead fixtures as shadow keys.
 auto Tune26=[](FGalleryLamp& F,bool bShadow)->bool {
  if(F.Z>359.f && F.Z<360.f){
   const bool DarkBay=F.X>575.f && (F.Y>0.f ? F.X<2010.f :
            (F.X>1070.f && F.X<1520.f) || F.X>2050.f);
   F.PeakCd=F.X<575.f ? 1225.f : DarkBay ? 1460.f : 1300.f;
   F.DirY=F.Y<0.f ? -.68f : .68f;
   F.DirZ=-.733212f;
   F.Reach=820.f;
   F.Inner=43.f;
   F.Outer=80.f;
   F.Spec=.055f;
   F.Radius*=1.4f;
  }else if(F.Z>300.f){
   F.Radius*=1.22f;
   F.Spec*=1.09f;
  }else if(F.Z<180.f){
   // Only nearby countertop keys need an extra shadow map. Keep the
   // neighboring fill soft and limit the impact on the streaming GPU.
   const float Groups[][2]={{961.f,-702.f},{1195.f,-614.f},{1727.f,-701.f},
      {2245.f,-701.f},{2169.f,701.f},{1590.f,701.f},{2520.f,-588.f}};
   bool Key=false;
   for(const auto& G:Groups){
    const float DX=F.X-G[0],DY=F.Y-G[1];
    if(DX*DX+DY*DY<64.f*64.f){Key=true;break;}
   }
   F.PeakCd*=Key ? .98f : .88f;
   F.Radius*=1.26f;
   F.Spec*=1.16f;
   return Key;
  }else if(F.Z<250.f){
   F.Radius*=1.25f;
   F.Spec*=1.12f;
  }
  return bShadow;
 };
 int32 ActiveLights=0;
 const bool bForceShadows=FParse::Param(FCommandLine::Get(),TEXT("AurelAllShadows"));
 for(const FGalleryLamp& Raw:Fixtures){
  FGalleryLamp F=Raw;
  bool bCast=!bBalanced || Tune24(F);
  if(bStable)bCast=Tune26(F,bCast);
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
  const bool bPendant = F.Z>=180.f && F.Z<250.f;
  // Preserve the overhead key. Pull down the task lights, which sit very
  // close to the backsplash, before adding the small camera compensation.
  const float Gain = bBalanced ? 1.f
                     : !bBlue ? 1.f : bTask ? .72f : (bCeiling ? 1.115f : .95f);
  const float Size = bBalanced ? (bTask ? 1.75f : bCeiling ? 1.55f : bPendant ? 1.10f : 1.4f)
                     : !bBlue ? 1.f : bTask ? 1.6f : (bCeiling ? 1.45f : 1.f);
  const float Mix = bBalanced ? (bTask ? .30f : bCeiling ? .28f : .14f)
                    : !bBlue ? 0.f : bTask ? .23f : (bCeiling ? .14f : .05f);
  const FLinearColor Tint(F.R, F.G + (1.f - F.G) * Mix, F.B + (1.f - F.B) * Mix);
  Beam->SetLightColor(Tint);
  Beam->SetAttenuationRadius(F.Reach);
  Beam->SetOuterConeAngle(FMath::Min(F.Outer, 88.f));
  Beam->SetInnerConeAngle(F.Inner + (bBlue && bCeiling ? 4.f : 0.f));
  Beam->SetSourceRadius(F.Radius * Size);
  Beam->SetSoftSourceRadius(F.Radius * Size * (bBlue ? .78f : .64f));
  Beam->SetSpecularScale(F.Spec * (bBalanced && bTask ? .80f : bBlue && bTask ? .83f : 1.f));
  Beam->SetShadowBias(.36f);
  Beam->SetCastShadows(bCast || bForceShadows);
  // Zero disables camera-distance cutoffs. World-space attenuation stays in cm.
  Beam->MaxDrawDistance=bStable ? 0.f : F.Z>300.f ? 2820.f : (F.Z>180.f ? 1880.f : 1480.f);
  Beam->MaxDistanceFadeRange=bStable ? 0.f : F.Z>300.f ? 245.f : 340.f;
  Beam->SetIntensity(F.PeakCd * Gain);
  ++ActiveLights;
 }
 UE_LOG(LogTemp,Display,TEXT("AUREL V26 | stable %d | %d lights | exposure %.2f"),int32(bStable),ActiveLights,Look.AutoExposureBias);
}
void AAtelierVisitor::PlayerTick(float Dt){
 Super::PlayerTick(Dt);
 if(!Lens)return;
 if(WasInputKeyJustPressed(EKeys::R))ResetView();
 int32 W=0,H=0;GetViewportSize(W,H);
 if(W<=0 || H<=0)return;
 if(GFrameCounter%600==0){
  UE_LOG(LogTemp,Display,TEXT("AUREL V26 viewport %dx%d"),W,H);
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
 // Dampen thumb drift and slow down for detail inspection while zoomed.
 const bool bWalk26=AurelStable26();
 if(bWalk26 && Touching){
  const float Amount=static_cast<float>(Move.Size());
  if(Amount<=.065f)Move=FVector2D(0.,0.);
  else Move*=((Amount-.065f)/(.935f*Amount));
 }
 const float WalkSpeed=bWalk26 ? 158.f*(.55f+.45f*Sensitivity) : 225.f;
 FVector Pos=Lens->GetActorLocation();
 FVector D=FRotator(0,Rot.Yaw,0).RotateVector(FVector(Move.X,Move.Y,0))*FMath::Min(.06f,Dt)*WalkSpeed;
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
