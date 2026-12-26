#include "AdventureHUD.h"
#include "AdventureCharacter.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Blueprint/WidgetTree.h"

void UAdventureHUD::NativeConstruct()
{
    Super::NativeConstruct();
    UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Root"));
    WidgetTree->RootWidget = Root;

    StatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Status"));
    StatusText->SetText(FText::FromString(TEXT("LEVEL 1   HP 100/100   XP 0   GOLD 0")));
    FSlateFontInfo Font = StatusText->GetFont();
    Font.Size = 20;
    StatusText->SetFont(Font);
    UCanvasPanelSlot* StatusSlot = Root->AddChildToCanvas(StatusText);
    StatusSlot->SetAnchors(FAnchors(0.f, 0.f, 1.f, 0.f));
    StatusSlot->SetOffsets(FMargin(24.f, 18.f, -24.f, 40.f));

    NoticeText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Notice"));
    NoticeText->SetText(FText::FromString(TEXT("Find the Forest Keeper. Your first quest awaits.")));
    FSlateFontInfo NoticeFont = NoticeText->GetFont();
    NoticeFont.Size = 18;
    NoticeText->SetFont(NoticeFont);
    NoticeText->SetAutoWrapText(true);
    UCanvasPanelSlot* NoticeSlot = Root->AddChildToCanvas(NoticeText);
    NoticeSlot->SetAnchors(FAnchors(0.5f, 1.f, 0.5f, 1.f));
    NoticeSlot->SetAlignment(FVector2D(0.5f, 1.f));
    NoticeSlot->SetOffsets(FMargin(-360.f, -145.f, 720.f, 110.f));

    auto MakeButton = [this, Root](const TCHAR* Label, const FVector2D& Anchor,
                                   const FVector2D& Position, const FVector2D& Size) -> UButton*
    {
        UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
        UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
        Text->SetText(FText::FromString(Label));
        FSlateFontInfo ButtonFont = Text->GetFont();
        ButtonFont.Size = 18;
        Text->SetFont(ButtonFont);
        Button->AddChild(Text);
        UCanvasPanelSlot* Slot = Root->AddChildToCanvas(Button);
        Slot->SetAnchors(FAnchors(Anchor.X, Anchor.Y));
        Slot->SetAlignment(Anchor);
        Slot->SetPosition(Position);
        Slot->SetSize(Size);
        return Button;
    };

    UButton* Up = MakeButton(TEXT("UP"), FVector2D(0.f,1.f), FVector2D(34.f,-220.f), FVector2D(104.f,72.f));
    Up->OnPressed.AddDynamic(this, &UAdventureHUD::OnForwardPressed);
    Up->OnReleased.AddDynamic(this, &UAdventureHUD::OnForwardReleased);

    UButton* Down = MakeButton(TEXT("DOWN"), FVector2D(0.f,1.f), FVector2D(34.f,-136.f), FVector2D(104.f,72.f));
    Down->OnPressed.AddDynamic(this, &UAdventureHUD::OnBackPressed);
    Down->OnReleased.AddDynamic(this, &UAdventureHUD::OnBackReleased);

    UButton* Left = MakeButton(TEXT("LEFT"), FVector2D(0.f,1.f), FVector2D(144.f,-136.f), FVector2D(104.f,72.f));
    Left->OnPressed.AddDynamic(this, &UAdventureHUD::OnLeftPressed);
    Left->OnReleased.AddDynamic(this, &UAdventureHUD::OnLeftReleased);

    UButton* Right = MakeButton(TEXT("RIGHT"), FVector2D(0.f,1.f), FVector2D(254.f,-136.f), FVector2D(104.f,72.f));
    Right->OnPressed.AddDynamic(this, &UAdventureHUD::OnRightPressed);
    Right->OnReleased.AddDynamic(this, &UAdventureHUD::OnRightReleased);

    UButton* InteractButton = MakeButton(TEXT("INTERACT"), FVector2D(1.f,1.f), FVector2D(-150.f,-136.f), FVector2D(126.f,72.f));
    InteractButton->OnClicked.AddDynamic(this, &UAdventureHUD::OnInteract);

    UButton* AttackButton = MakeButton(TEXT("ATTACK"), FVector2D(1.f,1.f), FVector2D(-150.f,-220.f), FVector2D(126.f,72.f));
    AttackButton->OnClicked.AddDynamic(this, &UAdventureHUD::OnAttack);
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
