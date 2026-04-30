#include "FoxGameState.h"
#include "FoxGameInstance.h"
#include "FoxPlayerController.h"
#include "SpawnVolume.h"
#include "CoinItem.h"
#include "FoxCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"

AFoxGameState::AFoxGameState()
{
		Score = 0;
		SpawnedCoinCount = 0;
		CollectedCoinCount = 0;
		LevelDuration = 30.0f;
		CurrentLevelIndex = 0;
		MaxLevels = 3;
}

void AFoxGameState::BeginPlay()
{
	Super::BeginPlay();
	
	StartLevel();
	
	GetWorldTimerManager().SetTimer(
	HUDUpdateTimerHandle,
	this,
	&AFoxGameState::UpdateHUD,
	0.1f,
	true
	);
}

int32 AFoxGameState::GetScore() const
{
	return Score;
}

void AFoxGameState::AddScore(int32 Amount)
{
	Score += Amount;

	if (UFoxGameInstance* FoxGameInstance = Cast<UFoxGameInstance>(GetGameInstance()))
	{
		FoxGameInstance->AddToScore(Amount);
	}
}

void AFoxGameState::StartLevel()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AFoxPlayerController* FoxPlayerController = Cast<AFoxPlayerController>(PlayerController))
		{
			FoxPlayerController->ShowGameHUD();
		}
	}
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UFoxGameInstance* FoxGameInstance = Cast<UFoxGameInstance>(GameInstance);
		if (FoxGameInstance)
		{
			CurrentLevelIndex = FoxGameInstance->CurrentLevelIndex;
		}
	}
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;

	TArray<AActor*> FoundVolumes;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

	const int32 ItemToSpawn = 40;
	if (FoundVolumes.Num() > 0)
	{
		ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
		if (SpawnVolume)
		{
			for (int32 i = 0; i < ItemToSpawn; i++)
			{
				SpawnVolume->SpawnRandomItem(); 
			}
		}
	}

	TArray<AActor*> OutCoins;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACoinItem::StaticClass(), OutCoins);
    
	SpawnedCoinCount = OutCoins.Num(); 
	CollectedCoinCount = 0;

	UE_LOG(LogTemp, Warning, TEXT("Level Started! Real Coin Count in World: %d"), SpawnedCoinCount);

	GetWorldTimerManager().SetTimer(
		LevelTimerHandle,
		this,
		&AFoxGameState::OnLevelTimeUp,
		LevelDuration,
		false
	);
}

void AFoxGameState::OnLevelTimeUp()
{
	EndLevel();
}

void AFoxGameState::OnCoinCollected()
{
	CollectedCoinCount++;
    
	UE_LOG(LogTemp, Warning, TEXT("Coin: %d / %d"), CollectedCoinCount, SpawnedCoinCount);
    
	if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
	{
		EndLevel();
	}
}

void AFoxGameState::EndLevel()
{
	UE_LOG(LogTemp, Warning, TEXT("CurrentIndex: %d, Max: %d"), CurrentLevelIndex, MaxLevels);
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);

	if (CurrentLevelIndex < (MaxLevels - 1))
	{
		if (UFoxGameInstance* FoxGameInstance = Cast<UFoxGameInstance>(GetGameInstance()))
		{
			CurrentLevelIndex++;
			FoxGameInstance->CurrentLevelIndex = CurrentLevelIndex;
			if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
			{
				UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
				return;
			}
		}
	}
	OnGameOver();
}

void AFoxGameState::OnGameOver()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AFoxPlayerController* FoxPlayerController = Cast<AFoxPlayerController>(PlayerController))
		{
			FoxPlayerController->ShowGameOverMenu(); 
		}
	}
}

void AFoxGameState::UpdateHUD()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		AFoxPlayerController* FoxPlayerController = Cast<AFoxPlayerController>(PlayerController);
		{
			if (UUserWidget* HUDWidget = FoxPlayerController->GetHUDWidget())
			{
				if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Time"))))
				{
					float RemainingTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
					TimeText->SetText(FText::FromString(FString::Printf(TEXT("%.1f"), RemainingTime)));
				}
				
				if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Score"))))
				{
					ScoreText->SetText(FText::FromString(FString::Printf(TEXT("%d"), Score)));
				}
				
				if (UTextBlock* LevelIndexText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Stage"))))
				{
					LevelIndexText->SetText(FText::FromString(FString::Printf(TEXT("Stage: %d"), CurrentLevelIndex + 1)));
				}
				if (UTextBlock* HPText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("HP"))))
				{
					if (AFoxCharacter* FoxCharacter = Cast<AFoxCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
					{
						HPText->SetText(FText::FromString(FString::Printf(TEXT("HP: %.0f"), FoxCharacter->GetHealth())));
					}
				}
			}
		}
	}
}