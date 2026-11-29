// Fill out your copyright notice in the Description page of Project Settings.


#include "CivilianAI.h"

#include "NavigationSystem.h"
#include "BehaviorTree/BlackboardComponent.h"

void ACivilianAI::BeginPlay()
{
	Super::BeginPlay();


}

void ACivilianAI::Tick(float DeltaTime)
{	
	

}

void ACivilianAI::StartBehaviorTree(AShooterSamCharacter* Player)
{
	if (CivilianAIBehaviorTree)
	{
		MyCharacter = Cast<AShooterSamCharacter>(GetPawn());
		if (Player)
		{
			PlayerCharacter = Player;
		}
		RunBehaviorTree(CivilianAIBehaviorTree);//BT_CivilianAIÇé¿çsÇ∑ÇÈ

		
	}
}