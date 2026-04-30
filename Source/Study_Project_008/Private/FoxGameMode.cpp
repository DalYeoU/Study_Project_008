#include "FoxCharacter.h"
#include "FoxPlayerController.h"
#include "FoxGameMode.h"
#include "FoxGameState.h"

AFoxGameMode::AFoxGameMode()
{
	DefaultPawnClass = AFoxCharacter::StaticClass();
	PlayerControllerClass = AFoxPlayerController::StaticClass();
	GameStateClass = AFoxGameState::StaticClass();
}
