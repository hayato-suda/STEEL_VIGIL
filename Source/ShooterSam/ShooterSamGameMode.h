// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

#include "ScreenMessage.h"

#include "ShooterSamGameMode.generated.h"

/**
 *  Simple GameMode for a third person game
 */
UCLASS(abstract)
class AShooterSamGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	AShooterSamGameMode();

	void ActorDied(AActor* DeadActor);

	UPROPERTY(VisibleAnywhere)
	int32 AliveAICount = 0;

	UPROPERTY(VisibleAnywhere)
	TArray <AActor*> ShooterAIActors;

	UPROPERTY(VisibleAnywhere)
	TArray <AActor*> CivilianAIActors;

	UPROPERTY(EditAnywhere)
	float GameOverDelay = 3.0f;

	bool IsGameOver = false;
	bool IsVictory = false;

	void OnGameOverTimerTimeOut();

	void CountdownTimerTimeOut();

	UPROPERTY(EditAnywhere)
	TSubclassOf<UScreenMessage> ScreenMessageClass;

	UScreenMessage* ScreenMessageWidget;

	int32 CountdownDelay = 3;

	int32 CountdownSeconds;

	FTimerHandle CountdownTimerHandle;

	FTimerHandle GameOverTimerHandle;


protected:
	virtual void BeginPlay() override;

};



