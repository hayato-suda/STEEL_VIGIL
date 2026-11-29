// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterAI.h"

#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"

void AShooterAI::BeginPlay()
{
	Super::BeginPlay();


}

void AShooterAI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	/*
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (PlayerPawn)
	{
		if (LineOfSightTo(PlayerPawn))
		{
			SetFocus(PlayerPawn);
			MoveToActor(PlayerPawn, 200.0f);
		}
		else
		{
			ClearFocus(EAIFocusPriority::Gameplay);
			StopMovement();
		}

	}*/
}

void AShooterAI::StartBehaviorTree(AShooterSamCharacter* Player)
{
	if (EnemyAIBehaviorTree)
	{
		
		MyCharacter = Cast<AShooterSamCharacter>(GetPawn());// 自分のキャラクターを取得する
		if (Player)
		{
			PlayerCharacter = Player;// Player(人間が操作しているキャラクター)をPlayerCharacterに取得
		}
				
		RunBehaviorTree(EnemyAIBehaviorTree);// BehaviorTreeを実行する

		// Blackboardのキーに値をセットする
		UBlackboardComponent* MyBlackboard = GetBlackboardComponent();// Blackboardコンポーネントを取得する
		if (MyBlackboard && PlayerCharacter && MyCharacter)
		{
			
			MyBlackboard->SetValueAsVector("StartLocation", MyCharacter->GetActorLocation());// BlackboardのStartLocationに自分の位置をセットする
		}

	}
}


