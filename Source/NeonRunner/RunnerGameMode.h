#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RunnerGameMode.generated.h"

UCLASS()
class NEONRUNNER_API ARunnerGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ARunnerGameMode();
    virtual void BeginPlay() override;
private:
    void BuildStartingGrove();
};