#include "FoxPlayerController.h"
#include "FoxGameState.h"
#include "FoxGameInstance.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/TextBlock.h"

AFoxPlayerController::AFoxPlayerController()
: InputMappingContext(nullptr),
MoveAction(nullptr),
JumpAction(nullptr),
LookAction(nullptr),
SprintAction(nullptr),
HUDWidgetClass(nullptr),
HUDWidgetInstance(nullptr),
MainMenuWidgetClass(nullptr),
MainMenuWidgetInstance(nullptr),
GameOverWidgetClass(nullptr),
GameOverWidgetInstance(nullptr)
{
}

void AFoxPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
	FString CurrentMapName = GetWorld()->GetMapName();
	if (CurrentMapName.Contains(TEXT("MenuLevel")))
	{
		ShowMainMenu(true);
	}
}

UUserWidget* AFoxPlayerController::GetHUDWidget() const
{
	return HUDWidgetInstance;
}

void AFoxPlayerController::ShowMainMenu(bool bIsRestart)
{
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}
	if (MainMenuWidgetInstance)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}
	if (MainMenuWidgetClass)
	{		
		MainMenuWidgetInstance = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);
		if (MainMenuWidgetInstance)
		{
			MainMenuWidgetInstance->AddToViewport();
			
			bShowMouseCursor = true;
			SetInputMode(FInputModeUIOnly());
		}
		
		if (UTextBlock* ButtonText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName(TEXT("StartButtonText"))))
		{
			if (bIsRestart)
			{
				ButtonText->SetText(FText::FromString(TEXT("Restart")));
			}
			else
			{
				ButtonText->SetText(FText::FromString(TEXT("Start")));
			}
		}
	}
}

void AFoxPlayerController::ShowGameHUD()
{
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}
	
	if (MainMenuWidgetInstance)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}

	if (HUDWidgetClass)
	{
		HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);
		if (HUDWidgetInstance)
		{
			HUDWidgetInstance->AddToViewport();
            
			bShowMouseCursor = false;

			FInputModeGameOnly InputModeData;
			SetInputMode(InputModeData); 
          
			AFoxGameState* FoxGameState = GetWorld() ? GetWorld()->GetGameState<AFoxGameState>() : nullptr;
			if (FoxGameState)
			{
				FoxGameState->UpdateHUD();
			}
		}
	}
}

void AFoxPlayerController::ShowGameOverMenu()
{
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}

	if (GameOverWidgetClass)
	{
		GameOverWidgetInstance = CreateWidget<UUserWidget>(this, GameOverWidgetClass);
		if (GameOverWidgetInstance)
		{
			GameOverWidgetInstance->AddToViewport(10); 
            
			bShowMouseCursor = true;

			FInputModeUIOnly InputMode;
            
			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            
			SetInputMode(InputMode);
            
			SetPause(true); 
		}
	}
}

void AFoxPlayerController::StartGame()
{
	if (UFoxGameInstance* FoxGameInstance = Cast<UFoxGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		FoxGameInstance->CurrentLevelIndex = 0;
		FoxGameInstance->TotalScore = 0;
	}
	
	UGameplayStatics::OpenLevel(GetWorld(), FName("BasicLevel"));
}

void AFoxPlayerController::RestartGame()
{
	SetPause(false);
	StartGame();
}

void AFoxPlayerController::BackToMainMenu()
{
	SetPause(false);

	UGameplayStatics::OpenLevel(GetWorld(), FName("MenuLevel")); 
}

void AFoxPlayerController::ExitGame()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), this, EQuitPreference::Quit, true);
}