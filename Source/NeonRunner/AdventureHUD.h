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
    UFUNCTION() void OnForward();
    UFUNCTION() void OnBack();
    UFUNCTION() void OnLeft();
    UFUNCTION() void OnRight();
    UFUNCTION() void OnInteract();
    UFUNCTION() void OnAttack();
    void MovePressed(int32 Direction);
};