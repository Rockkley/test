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
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Capsule(TEXT("/Engine/BasicShapes/Capsule.Capsule"));
    if (Cube.Succeeded()) Mesh->SetStaticMesh(Cube.Object);
    if (Sphere.Succeeded()) SphereAsset = Sphere.Object;
    if (Cylinder.Succeeded()) CylinderAsset = Cylinder.Object;
    if (Capsule.Succeeded()) CapsuleAsset = Capsule.Object;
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
        if (Label.Contains(TEXT("canopy")) || InType == EAdventureObjectType::Moonleaf || InType == EAdventureObjectType::Enemy)
        {
            if (SphereAsset) Mesh->SetStaticMesh(SphereAsset);
        }
        else if (Label.Contains(TEXT("tree")))
        {
            if (CylinderAsset) Mesh->SetStaticMesh(CylinderAsset);
        }
        else if (InType == EAdventureObjectType::QuestGiver)
        {
            if (CapsuleAsset) Mesh->SetStaticMesh(CapsuleAsset);
        }

        if (UMaterialInterface* BaseMaterial = Mesh->GetMaterial(0))
        {
            DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
            if (DynamicMaterial)
            {
                DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Tint);
                DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), Tint);
                DynamicMaterial->SetVectorParameterValue(TEXT("EmissiveColor"), Tint * 0.18f);
                Mesh->SetMaterial(0, DynamicMaterial);
            }
        }
        if (InType == EAdventureObjectType::Moonleaf || InType == EAdventureObjectType::TreasureChest ||
            Label.Contains(TEXT("canopy")))
            Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

void AAdventureObject::Damage(int32 Amount)
{
    Health = FMath::Max(0, Health - Amount);
    if (Health == 0) Consume();
}