#include "AdventureObject.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AAdventureObject::AAdventureObject()
{
    PrimaryActorTick.bCanEverTick = false;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) Mesh->SetStaticMesh(Cube.Object);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    Mesh->SetGenerateOverlapEvents(false);
    Mesh->SetCastShadow(true);
}

void AAdventureObject::Configure(EAdventureObjectType InType, const FVector& Scale, const FLinearColor& Tint, const FString& Label)
{
    ObjectType = InType;
    DisplayName = Label;
    SetActorScale3D(Scale);
    if (Mesh)
    {
        DynamicMaterial = UMaterialInstanceDynamic::Create(UMaterial::GetDefaultMaterial(MD_Surface), this);
        if (DynamicMaterial)
        {
            DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Tint);
            DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), Tint);
            DynamicMaterial->SetVectorParameterValue(TEXT("EmissiveColor"), Tint * 0.15f);
            Mesh->SetMaterial(0, DynamicMaterial);
        }
        if (InType == EAdventureObjectType::Moonleaf || InType == EAdventureObjectType::TreasureChest)
            Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

void AAdventureObject::Damage(int32 Amount)
{
    Health = FMath::Max(0, Health - Amount);
    if (Health == 0) Consume();
}