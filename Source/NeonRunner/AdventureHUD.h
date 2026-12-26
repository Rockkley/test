#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AdventureHUD.generated.h"

UCLASS()
class NEONRUNNER_API UAdventureHUD : public UUserWidget
{
    GENERATED_BODY()
public:
    virtual void NativeConstruct() override;
    void SetStatus(const FString& Text);
    void SetNotice(const FString& Text);
private:
    UPROPERTY() TObjectPtr<class UTextBlock> StatusText;
    UPROPERTY() TObjectPtr<class UTextBlock> NoticeText;
    UFUNCTION() void OnForwardPressed();
    UFUNCTION() void OnForwardReleased();
    UFUNCTION() void OnBackPressed();
    UFUNCTION() void OnBackReleased();
    UFUNCTION() void OnLeftPressed();
    UFUNCTION() void OnLeftReleased();
    UFUNCTION() void OnRightPressed();
    UFUNCTION() void OnRightReleased();
    UFUNCTION() void OnInteract();
    UFUNCTION() void OnAttack();
    void SetMovement(float Forward, float Right);
};