// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskNode_Shoot.h"

#include "ShooterAI.h"
#include "GameFramework/Actor.h"

UBTTaskNode_Shoot::UBTTaskNode_Shoot()
{
	NodeName = TEXT("Shoot At Player");
}

EBTNodeResult::Type UBTTaskNode_Shoot::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	EBTNodeResult::Type Result = EBTNodeResult::Failed;

	AShooterAI* OwnerController = Cast<AShooterAI>(OwnerComp.GetAIOwner());// AIControllerを取得する
	if (OwnerController)
	{
		AShooterSamCharacter* OwnerCharacter = OwnerController->MyCharacter;// AI が操作しているキャラクター（Pawn）を取得
		AShooterSamCharacter* PlayerCharacter = OwnerController->PlayerCharacter;// AI がターゲットとしているプレイヤーキャラクターを取得

		if (OwnerCharacter && PlayerCharacter && PlayerCharacter->IsAlive)
		{
			// AIキャラとプレイヤーキャラが存在し、プレイヤーが生存している場合のみ射撃する
			OwnerCharacter->Shoot();
			Result = EBTNodeResult::Succeeded;// タスク成功
		}
		
	}

	return Result;// 成功 or 失敗を BehaviorTree に返す
}
