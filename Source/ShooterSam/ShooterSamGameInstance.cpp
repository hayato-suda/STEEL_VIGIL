// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterSamGameInstance.h"

#include "Kismet/GameplayStatics.h"

void UShooterSamGameInstance::LoadNextLevel()
{
	if (CurrentLevelIndex < LastLevelIndex)
	{
		ChangeLevel(CurrentLevelIndex + 1);
	}
	else {
		RestartGame();
	}
}

void UShooterSamGameInstance::RestartCurrentLevel()
{
	ChangeLevel(CurrentLevelIndex);
}

void UShooterSamGameInstance::RestartGame()
{
	ChangeLevel(1);
}


void UShooterSamGameInstance::ChangeLevel(int32 Index)
{
	if (Index > 0 && Index <= LastLevelIndex)
	{
		CurrentLevelIndex = Index;

		FString LevelNameString = FString::Printf(TEXT("Level_%d"), CurrentLevelIndex);
		UGameplayStatics::OpenLevel(GetWorld(), *LevelNameString);
	}
}
