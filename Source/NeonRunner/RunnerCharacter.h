#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RunnerCharacter.generated.h"

UCLASS()
class NEONRUNNER_API ARunnerCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    ARunnerCharacter();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    void SwipeLane(int32 Direction);
    void TriggerJump();
protected:
    UPROPERTY(EditAnywhere, Category="Runner") float ForwardSpeed = 1050.f;
    UPROPERTY(EditAnywhere, Category="Runner") float LaneWidth = 360.f;
    UPROPERTY(EditAnywhere, Category="Runner") float LaneInterpSpeed = 9.f;
    UPROPERTY(EditAnywhere, Category="Runner") float JumpVelocity = 760.f;
private:
    int32 CurrentLane = 0;
    float TargetY = 0.f;
    float RunDistance = 0.f;
    void SpawnTrackSegment();
    void SpawnObstacle(float X);
    void SpawnPickup(float X, float Y);
};