#include "AdventureHUD.h"
#include "AdventureCharacter.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Blueprint/WidgetTree.h"
#include "GameFramework/PlayerController.h"

void UAdventureHUD::NativeConstruct()
{
    Super::NativeConstruct();
    UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Root"));
    WidgetTree->RootWidget = Root;

    StatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Status"));
    StatusText->SetText(FText::FromString(TEXT("LEVEL 1   HP 100/100   XP 0   GOLD 0")));
    FSlateFontInfo Font = StatusText->GetFont(); Font.Size = 20; StatusText->SetFont(Font);
    UCanvasPanelSlot* StatusSlot = Root->AddChildToCanvas(StatusText);
    StatusSlot->SetAnchors(FAnchors(0.f, 0.f, 1.f, 0.f));
    StatusSlot->SetOffsets(FMargin(24.f, 18.f, -24.f, 40.f));

    NoticeText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Notice"));
    NoticeText->SetText(FText::FromString(TEXT("Find the Forest Keeper. Your first quest awaits.")));
    FSlateFontInfo NoticeFont = NoticeText->GetFont(); NoticeFont.Size = 18; NoticeText->SetFont(NoticeFont);
    NoticeText->SetAutoWrapText(true);
    UCanvasPanelSlot* NoticeSlot = Root->AddChildToCanvas(NoticeText);
    NoticeSlot->SetAnchors(FAnchors(0.5f, 1.f, 0.5f, 1.f));
    NoticeSlot->SetAlignment(FVector2D(0.5f, 1.f));
    NoticeSlot->SetOffsets(FMargin(-360.f, -145.f, 720.f, 110.f));

    auto AddControl = [this, Root](const TCHAR* Label, const FVector2D& Position,
                                   FOnButtonPressedEvent::FDelegate Pressed, FOnButtonReleasedEvent::FDelegate Released)
    {
        UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
        UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
        Text->SetText(FText::FromString(Label));
        FSlateFontInfo F = Text->GetFont(); F.Size = 18; Text->SetFont(F);
        Button->AddChild(Text);
        Button->OnPressed.Add(Pressed);
        Button->OnReleased.Add(Released);
        UCanvasPanelSlot* Slot = Root->AddChildToCanvas(Button);
        Slot->SetAnchors(FAnchors(0.f, 1.f));
        Slot->SetAlignment(FVector2D(0.f, 1.f));
        Slot->SetPosition(Position);
        Slot->SetSize(FVector2D(104.f, 72.f));
    };
    auto AddAction = [this, Root](const TCHAR* Label, const FVector2D& Position,
                                  FOnButtonClickedEvent::FDelegate Clicked)
    {
        UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
        UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
        Text->SetText(FText::FromString(Label));
        FSlateFontInfo F = Text->GetFont(); F.Size = 18; Text->SetFont(F);
        Button->AddChild(Text);
        Button->OnClicked.Add(Clicked);
        UCanvasPanelSlot* Slot = Root->AddChildToCanvas(Button);
        Slot->SetAnchors(FAnchors(1.f, 1.f));
        Slot->SetAlignment(FVector2D(1.f, 1.f));
        Slot->SetPosition(Position);
        Slot->SetSize(FVector2D(126.f, 72.f));
    };

    AddControl(TEXT("UP"), FVector2D(34.f,-220.f),
        FOnButtonPressedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnForwardPressed),
        FOnButtonReleasedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnForwardReleased));
    AddControl(TEXT("DOWN"), FVector2D(34.f,-136.f),
        FOnButtonPressedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnBackPressed),
        FOnButtonReleasedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnBackReleased));
    AddControl(TEXT("LEFT"), FVector2D(144.f,-136.f),
        FOnButtonPressedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnLeftPressed),
        FOnButtonReleasedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnLeftReleased));
    AddControl(TEXT("RIGHT"), FVector2D(254.f,-136.f),
        FOnButtonPressedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnRightPressed),
        FOnButtonReleasedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnRightReleased));
    AddAction(TEXT("INTERACT"), FVector2D(-150.f,-136.f), FOnButtonClickedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnInteract));
    AddAction(TEXT("ATTACK"), FVector2D(-150.f,-220.f), FOnButtonClickedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnAttack));
}

void UAdventureHUD::SetStatus(const FString& Text)
{
    if (StatusText) StatusText->SetText(FText::FromString(Text));
}
void UAdventureHUD::SetNotice(const FString& Text)
{
    if (NoticeText) NoticeText->SetText(FText::FromString(Text));
}
void UAdventureHUD::SetMovement(float Forward, float Right)
{
    if (AAdventureCharacter* C = Cast<AAdventureCharacter>(GetOwningPlayerPawn()))
        C->SetTouchMovement(Forward, Right);
}
void UAdventureHUD::OnForwardPressed() { SetMovement(1.f,0.f); }
void UAdventureHUD::OnForwardReleased() { SetMovement(0.f,0.f); }
void UAdventureHUD::OnBackPressed() { SetMovement(-1.f,0.f); }
void UAdventureHUD::OnBackReleased() { SetMovement(0.f,0.f); }
void UAdventureHUD::OnLeftPressed() { SetMovement(0.f,-1.f); }
void UAdventureHUD::OnLeftReleased() { SetMovement(0.f,0.f); }
void UAdventureHUD::OnRightPressed() { SetMovement(0.f,1.f); }
void UAdventureHUD::OnRightReleased() { SetMovement(0.f,0.f); }
void UAdventureHUD::OnInteract() { if (AAdventureCharacter* C = Cast<AAdventureCharacter>(GetOwningPlayerPawn())) C->Interact(); }
void UAdventureHUD::OnAttack() { if (AAdventureCharacter* C = Cast<AAdventureCharacter>(GetOwningPlayerPawn())) C->Attack(); }