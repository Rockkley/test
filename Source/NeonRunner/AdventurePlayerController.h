#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "AdventurePlayerController.generated.h"

UCLASS()
class NEONRUNNER_API AAdventurePlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    void SetNotice(const FString& Text);
private:
    UPROPERTY() TObjectPtr<class UAdventureHUD> HUD;
};