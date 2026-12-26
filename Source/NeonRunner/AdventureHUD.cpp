#include "AdventureHUD.h"
#include "AdventureCharacter.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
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
    NoticeText->SetText(FText::FromString(TEXT("Find the forest keeper. Your first quest awaits.")));
    FSlateFontInfo NoticeFont = NoticeText->GetFont(); NoticeFont.Size = 18; NoticeText->SetFont(NoticeFont);
    NoticeText->SetAutoWrapText(true);
    UCanvasPanelSlot* NoticeSlot = Root->AddChildToCanvas(NoticeText);
    NoticeSlot->SetAnchors(FAnchors(0.5f, 1.f, 0.5f, 1.f));
    NoticeSlot->SetAlignment(FVector2D(0.5f, 1.f));
    NoticeSlot->SetOffsets(FMargin(-360.f, -145.f, 720.f, 110.f));

    auto AddButton = [this, Root](const TCHAR* Label, const FVector2D& Anchor, const FVector2D& Align,
                                  const FVector2D& Position, const FVector2D& Size, FOnButtonClickedEvent::FDelegate Handler)
    {
        UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
        UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
        Text->SetText(FText::FromString(Label));
        FSlateFontInfo F = Text->GetFont(); F.Size = 18; Text->SetFont(F);
        Button->AddChild(Text);
        Button->OnClicked.Add(Handler);
        UCanvasPanelSlot* Slot = Root->AddChildToCanvas(Button);
        Slot->SetAnchors(FAnchors(Anchor.X, Anchor.Y));
        Slot->SetAlignment(Align);
        Slot->SetPosition(Position);
        Slot->SetSize(Size);
    };

    AddButton(TEXT("UP"), FVector2D(0.f,1.f), FVector2D(0.f,1.f), FVector2D(34.f,-220.f), FVector2D(104.f,72.f), FOnButtonClickedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnForward));
    AddButton(TEXT("DOWN"), FVector2D(0.f,1.f), FVector2D(0.f,1.f), FVector2D(34.f,-136.f), FVector2D(104.f,72.f), FOnButtonClickedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnBack));
    AddButton(TEXT("LEFT"), FVector2D(0.f,1.f), FVector2D(0.f,1.f), FVector2D(144.f,-136.f), FVector2D(104.f,72.f), FOnButtonClickedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnLeft));
    AddButton(TEXT("RIGHT"), FVector2D(0.f,1.f), FVector2D(0.f,1.f), FVector2D(254.f,-136.f), FVector2D(104.f,72.f), FOnButtonClickedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnRight));
    AddButton(TEXT("INTERACT"), FVector2D(1.f,1.f), FVector2D(1.f,1.f), FVector2D(-150.f,-136.f), FVector2D(126.f,72.f), FOnButtonClickedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnInteract));
    AddButton(TEXT("ATTACK"), FVector2D(1.f,1.f), FVector2D(1.f,1.f), FVector2D(-150.f,-220.f), FVector2D(126.f,72.f), FOnButtonClickedEvent::FDelegate::CreateUObject(this,&UAdventureHUD::OnAttack));
}

void UAdventureHUD::SetStatus(const FString& Text)
{
    if (StatusText) StatusText->SetText(FText::FromString(Text));
}
void UAdventureHUD::SetNotice(const FString& Text)
{
    if (NoticeText) NoticeText->SetText(FText::FromString(Text));
}
void UAdventureHUD::MovePressed(int32 Direction)
{
    if (AAdventureCharacter* Character = Cast<AAdventureCharacter>(GetOwningPlayerPawn()))
    {
        switch (Direction)
        {
            case 0: Character->StepForward(); break;
            case 1: Character->StepBack(); break;
            case 2: Character->StepLeft(); break;
            case 3: Character->StepRight(); break;
        }
    }
}
void UAdventureHUD::OnForward() { MovePressed(0); }
void UAdventureHUD::OnBack() { MovePressed(1); }
void UAdventureHUD::OnLeft() { MovePressed(2); }
void UAdventureHUD::OnRight() { MovePressed(3); }
void UAdventureHUD::OnInteract() { if (AAdventureCharacter* C = Cast<AAdventureCharacter>(GetOwningPlayerPawn())) C->Interact(); }
void UAdventureHUD::OnAttack() { if (AAdventureCharacter* C = Cast<AAdventureCharacter>(GetOwningPlayerPawn())) C->Attack(); }