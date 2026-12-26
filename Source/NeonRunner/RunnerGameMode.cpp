#include "RunnerGameMode.h"
#include "AdventureCharacter.h"
#include "AdventureObject.h"
#include "AdventurePlayerController.h"
#include "Engine/World.h"
#include "Engine/DirectionalLight.h"
#include "Engine/PointLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"

ARunnerGameMode::ARunnerGameMode()
{
    DefaultPawnClass = AAdventureCharacter::StaticClass();
    PlayerControllerClass = AAdventurePlayerController::StaticClass();
}

void ARunnerGameMode::BeginPlay()
{
    Super::BeginPlay();
    BuildStartingGrove();
}

void ARunnerGameMode::BuildStartingGrove()
{
    if (!GetWorld()) return;
    auto SpawnProp = [this](const FVector& Location, const FVector& Scale, EAdventureObjectType Type,
                            const FLinearColor& Color, const FString& Name, const FRotator& Rotation = FRotator::ZeroRotator)
    {
        AAdventureObject* Object = GetWorld()->SpawnActor<AAdventureObject>(Location, Rotation);
        if (Object) Object->Configure(Type, Scale, Color, Name);
        return Object;
    };

    // Forest floor and a winding stone path.
    SpawnProp(FVector(0,0,-80), FVector(70,55,0.7f), EAdventureObjectType::Decoration, FLinearColor(0.06f,0.12f,0.08f), TEXT("Forest ground"));
    for (int32 i=0; i<7; ++i)
        SpawnProp(FVector(260.f + i*360.f, 0.f, -28.f), FVector(1.65f,1.15f,0.12f),
                  EAdventureObjectType::Decoration, FLinearColor(0.28f,0.27f,0.23f), TEXT("Old stone path"));
    // Forest trees: dark trunks, broad canopies.
    for (int32 i=0; i<28; ++i)
    {
        const float X = FMath::FRandRange(-2400.f, 2600.f);
        const float Y = (i%2==0 ? -1.f : 1.f) * FMath::FRandRange(900.f, 2100.f);
        SpawnProp(FVector(X,Y,100.f), FVector(0.55f,0.55f,2.6f), EAdventureObjectType::Decoration,
                  FLinearColor(0.20f,0.10f,0.045f), TEXT("Ancient tree"));
        SpawnProp(FVector(X,Y,410.f), FVector(2.3f,2.1f,2.6f), EAdventureObjectType::Decoration,
                  FLinearColor(0.025f,0.16f,0.075f), TEXT("Deep green canopy"));
    }
    // Keeper's cabin and a small clearing.
    SpawnProp(FVector(850.f,560.f,70.f), FVector(3.4f,2.7f,1.7f), EAdventureObjectType::Decoration,
              FLinearColor(0.22f,0.12f,0.06f), TEXT("The keeper's cabin"));
    SpawnProp(FVector(850.f,560.f,250.f), FVector(3.7f,2.9f,0.25f), EAdventureObjectType::Decoration,
              FLinearColor(0.12f,0.055f,0.04f), TEXT("Cabin roof"));
    SpawnProp(FVector(1110.f,390.f,110.f), FVector(0.4f,0.4f,0.9f), EAdventureObjectType::QuestGiver,
              FLinearColor(0.65f,0.48f,0.22f), TEXT("Forest Keeper"));
    // Moonleaf herb gathering area.
    for (int32 i=0; i<5; ++i)
    {
        const float X = 1450.f + (i%3)*360.f;
        const float Y = -500.f + (i/3)*620.f;
        SpawnProp(FVector(X,Y,8.f), FVector(0.35f,0.35f,0.35f), EAdventureObjectType::Moonleaf,
                  FLinearColor(0.12f,0.9f,0.42f), TEXT("Moonleaf herb"));
    }
    SpawnProp(FVector(2600.f,-400.f,35.f), FVector(0.9f,0.75f,0.75f), EAdventureObjectType::TreasureChest,
              FLinearColor(0.5f,0.25f,0.06f), TEXT("Old treasure chest"));
    // Two forest wisps, represented by glowing primitive actors.
    SpawnProp(FVector(2180.f,900.f,90.f), FVector(0.55f), EAdventureObjectType::Enemy,
              FLinearColor(0.25f,0.8f,1.f), TEXT("Forest wisp"));
    SpawnProp(FVector(3100.f,1100.f,90.f), FVector(0.55f), EAdventureObjectType::Enemy,
              FLinearColor(0.25f,0.8f,1.f), TEXT("Forest wisp"));

    ADirectionalLight* Sun = GetWorld()->SpawnActor<ADirectionalLight>(FVector(0,0,1600.f), FRotator(-48.f,-35.f,0.f));
    if (Sun && Sun->GetComponent()) Sun->GetComponent()->SetIntensity(35000.f);
    APointLight* CampLight = GetWorld()->SpawnActor<APointLight>(FVector(700.f,520.f,270.f), FRotator::ZeroRotator);
    if (CampLight && CampLight->PointLightComponent)
    {
        CampLight->PointLightComponent->SetIntensity(2200.f);
        CampLight->PointLightComponent->SetAttenuationRadius(900.f);
        CampLight->PointLightComponent->SetLightColor(FLinearColor(1.f,0.58f,0.25f));
    }
}