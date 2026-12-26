#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AdventureObject.generated.h"

UENUM(BlueprintType)
enum class EAdventureObjectType : uint8
{
    Decoration,
    QuestGiver,
    Moonleaf,
    TreasureChest,
    Enemy
};

UCLASS()
class NEONRUNNER_API AAdventureObject : public AActor
{
    GENERATED_BODY()
public:
    AAdventureObject();
    void Configure(EAdventureObjectType InType, const FVector& Scale, const FLinearColor& Tint, const FString& Label);
    EAdventureObjectType GetObjectType() const { return ObjectType; }
    const FString& GetLabel() const { return DisplayName; }
    bool IsConsumed() const { return bConsumed; }
    void Consume() { bConsumed = true; SetActorHiddenInGame(true); SetActorEnableCollision(false); }
    void Damage(int32 Amount);
    int32 GetHealth() const { return Health; }
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<class UStaticMeshComponent> Mesh;
    UPROPERTY() TObjectPtr<class UStaticMesh> SphereAsset;
    UPROPERTY() TObjectPtr<class UStaticMesh> CylinderAsset;
    UPROPERTY() TObjectPtr<class UStaticMesh> CapsuleAsset;
    UPROPERTY() TObjectPtr<class UMaterialInstanceDynamic> DynamicMaterial;
    EAdventureObjectType ObjectType = EAdventureObjectType::Decoration;
    FString DisplayName;
    bool bConsumed = false;
    int32 Health = 3;
};