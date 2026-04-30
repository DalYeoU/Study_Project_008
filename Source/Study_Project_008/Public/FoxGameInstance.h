#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "FoxGameInstance.generated.h"

UCLASS()
class STUDY_PROJECT_008_API UFoxGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	UFoxGameInstance();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 TotalScore;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 CurrentLevelIndex;
	
	UFUNCTION(BlueprintCallable, Category = "GameData")
	void AddToScore(int32 Amount);
};
