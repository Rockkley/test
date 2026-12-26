#include "AdventurePlayerController.h"
#include "AdventureHUD.h"
#include "AdventureCharacter.h"

void AAdventurePlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
    bEnableTouchEvents = true;
    bEnableClickEvents = true;
    HUD = CreateWidget<UAdventureHUD>(this, UAdventureHUD::StaticClass());
    if (HUD) HUD->AddToViewport(0);
}
void AAdventurePlayerController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (HUD)
        if (AAdventureCharacter* C = Cast<AAdventureCharacter>(GetPawn()))
            HUD->SetStatus(C->GetStatusText());
}
void AAdventurePlayerController::SetNotice(const FString& Text)
{
    if (HUD) HUD->SetNotice(Text);
}