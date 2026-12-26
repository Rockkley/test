#include "RunnerGameMode.h"
#include "RunnerCharacter.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "Engine/World.h"

ARunnerGameMode::ARunnerGameMode()
{
    DefaultPawnClass = ARunnerCharacter::StaticClass();
}