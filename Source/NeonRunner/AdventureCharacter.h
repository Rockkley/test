#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AdventureCharacter.generated.h"

UCLASS()
class NEONRUNNER_API AAdventureCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AAdventureCharacter();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void SetTouchMovement(float Forward, float Right);
    void Interact();
    void Attack();
    void SetNotice(const FString& Text);
    FString GetStatusText() const;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<class USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere) TObjectPtr<class UCameraComponent> FollowCamera;
    UPROPERTY(VisibleAnywhere) TObjectPtr<class UStaticMeshComponent> CharacterVisual;
    int32 MoonleafCount = 0;
    int32 Gold = 0;
    int32 Experience = 0;
    int32 PlayerLevel = 1;
    int32 Health = 100;
    bool bQuestStarted = false;
    bool bQuestCompleted = false;
    float LastAttackTime = -100.f;
    float TouchForwardAxis = 0.f;
    float TouchRightAxis = 0.f;
    FString CurrentNotice;
    class AAdventureObject* FindNearestObject(float MaxDistance, bool bEnemiesOnly = false) const;
};