#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "Atelier.generated.h"

UCLASS()
class AAtelierMode : public AGameModeBase
{
 GENERATED_BODY()
public:
 AAtelierMode();
};
UCLASS()
class AAtelierVisitor : public APlayerController
{
 GENERATED_BODY()
public:
 AAtelierVisitor();
 virtual void BeginPlay() override;
 virtual void PlayerTick(float Dt) override;
private:
 UPROPERTY() TObjectPtr<class ACameraActor> Lens;
 bool Held[2]={false,false}, Walk[2]={false,false};
 FVector2D Anchor[2],Last[2];
 void ResetView();
};
