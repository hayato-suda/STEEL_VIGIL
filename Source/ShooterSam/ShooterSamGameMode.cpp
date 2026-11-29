// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterSamGameMode.h"

#include "Kismet/GameplayStatics.h"
#include "ShooterSamCharacter.h"
#include "ShooterAI.h"
#include "CivilianAI.h"

#include "ShooterSamGameInstance.h"


AShooterSamGameMode::AShooterSamGameMode()
{
	// stub
}

void AShooterSamGameMode::ActorDied(AActor* DeadActor)
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	AShooterSamCharacter* Player = Cast<AShooterSamCharacter>(PlayerPawn);
	UGameInstance* GameInstance = GetGameInstance();
	UShooterSamGameInstance* ShooterSamGameInstance = Cast<UShooterSamGameInstance>(GameInstance);

	if (DeadActor->GetClass()->GetName() == TEXT("BP_Player_C"))
	{
		IsGameOver = true;
		
		ShooterSamGameInstance->RestartCurrentLevel();
	}
	else
	{
		AShooterAI* DeadAI = Cast<AShooterAI>(DeadActor);
		
		if (DeadActor->GetClass()->GetName() == TEXT("BP_ShooterCharacter_C"))
		{
			AliveAICount--;
			
			if (AliveAICount == 0)
			{
				
				IsVictory = true;
				IsGameOver = true;
			}
		}
	}

	if (IsGameOver)
	{
		if (ShooterSamGameInstance->CurrentLevelIndex == ShooterSamGameInstance->LastLevelIndex && IsVictory) {
			ScreenMessageWidget->SetMessageText("GameClear!");
			ScreenMessageWidget->SetVisibility(ESlateVisibility::Visible);
		}
		else
		{
			FString GameOverString = IsVictory ? "Victory!" : "Defeat";
			ScreenMessageWidget->SetMessageText(GameOverString);
			ScreenMessageWidget->SetVisibility(ESlateVisibility::Visible);
		}
				
		GetWorldTimerManager().SetTimer(GameOverTimerHandle, this, &AShooterSamGameMode::OnGameOverTimerTimeOut, GameOverDelay, false);
	}
}

void AShooterSamGameMode::OnGameOverTimerTimeOut()
{
	UGameInstance* GameInstance = GetGameInstance();// 現在のワールドに紐づくGameInstanceを取得する
	
	if (GameInstance)
	{
		
		UShooterSamGameInstance* ShooterSamGameInstance = Cast<UShooterSamGameInstance>(GameInstance);
		if (ShooterSamGameInstance)
		{
			if (IsVictory)
			{				
				// Load the next level
				ShooterSamGameInstance->LoadNextLevel();
			}
			else
			{
				// Reload the current level
				ShooterSamGameInstance->RestartCurrentLevel();

			}
		}
	}
	
	
	
}

void AShooterSamGameMode::CountdownTimerTimeOut()
{
	CountdownSeconds -= 1;
	if (CountdownSeconds > 0)
	{
		ScreenMessageWidget->SetMessageText(FString::FromInt(CountdownSeconds));
	}
	else if (CountdownSeconds == 0)
	{
		ScreenMessageWidget->SetMessageText("Go!");
	}
	else
	{
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
		ScreenMessageWidget->SetVisibility(ESlateVisibility::Hidden);
	}
}

void AShooterSamGameMode::BeginPlay()
{
	Super::BeginPlay();

	AShooterSamCharacter* Player = Cast<AShooterSamCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));// プレイヤーPawnを取得してキャスト

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AShooterAI::StaticClass(), ShooterAIActors);// ワールド内のAShooterAIをすべて取得
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACivilianAI::StaticClass(), CivilianAIActors);// ワールド内のACivilianAIをすべて取得

	/*
	for (int32 LoopIndex = 0; LoopIndex < ShooterAIActors.Num(); LoopIndex++)
	{
		AActor* ShooterAIActor = ShooterAIActors[LoopIndex];
		AShooterAI* ShooterAI = Cast<AShooterAI>(ShooterAIActor);

		if (ShooterAI)
		{
			ShooterAI->StartBehaviorTree(Player);
			UE_LOG(LogTemp, Display, TEXT(" % s starting behavior tree"), *ShooterAI->GetActorNameOrLabel());
		}
	}*/
	
	for (AActor* ShooterAIActor : ShooterAIActors)
	{
		AShooterAI* ShooterAI = Cast<AShooterAI>(ShooterAIActor);// ShooterAIにキャスト

		if (ShooterAI)
		{
			AliveAICount++;

			ShooterAI->StartBehaviorTree(Player);
			UE_LOG(LogTemp, Display, TEXT(" %s starting behavior tree"), *ShooterAI->GetActorNameOrLabel());
			UE_LOG(LogTemp, Display, TEXT(" %d AI count"), AliveAICount);
		}
	}

	for (AActor* CivilianAIActor : CivilianAIActors)
	{
		ACivilianAI* CivilianAI = Cast<ACivilianAI>(CivilianAIActor);// CivilianAIにキャスト

		if (CivilianAI)
		{
			CivilianAI->StartBehaviorTree(Player);
		}
	}

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		
	if (PlayerController)
	{
		ScreenMessageWidget = CreateWidget<UScreenMessage>(PlayerController, ScreenMessageClass);
		if (ScreenMessageWidget)
		{
			ScreenMessageWidget->AddToPlayerScreen();
			ScreenMessageWidget->SetMessageText("Get Ready!");
		}
	}
	CountdownSeconds = CountdownDelay;
	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &AShooterSamGameMode::CountdownTimerTimeOut, 1.0f, true);
}
