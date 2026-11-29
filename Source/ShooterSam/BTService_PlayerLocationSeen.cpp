// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_PlayerLocationSeen.h"

#include "ShooterAI.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_PlayerLocationSeen::UBTService_PlayerLocationSeen()
{
	NodeName = TEXT("Player Location If Seen");
}

void UBTService_PlayerLocationSeen::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AShooterAI* OwnerController = Cast<AShooterAI>(OwnerComp.GetAIOwner());// AIControllerを取得する
	AShooterSamCharacter* Player = OwnerController->PlayerCharacter;// PlayerCharacterを取得する
	UBlackboardComponent* Blackboard = OwnerController->GetBlackboardComponent();// Blackboardキーを取得する

	AActor* Actor = Cast<AActor>(OwnerComp.GetAIOwner());//AIを取得
	FVector ForwardVector = Actor->GetActorForwardVector();//AIの正面を取得
	FVector TargetVector = (Player->GetActorLocation() - Actor->GetActorLocation()).GetSafeNormal();//AI からターゲットへの方向ベクトル（正規化）

	float Dot = FVector::DotProduct(ForwardVector, TargetVector); // 前方向とターゲット方向の内積（角度の判定に使う） Dot=内積
	float CosThreshold = FMath::Cos(FMath::DegreesToRadians(ViewAngleDegrees));// 許容視野角（度 → ラジアン → cos値に変換）
	UE_LOG(LogTemp, Display, TEXT("Dot : CosThreshold = %f %f"), Dot, CosThreshold);

	if (OwnerController && Player && Blackboard)
	{
		// Playerに視線が通っているかどうかをチェックする
		if (OwnerController->LineOfSightTo(Player))// Playerに視線が通っている
		{
			UE_LOG(LogTemp, Display, TEXT("Get Player!"));
			
			if (Dot >= CosThreshold)//視野角のcos値より内積のほうが大きい場合
			{
				UE_LOG(LogTemp, Display, TEXT("Dot >= CosThreshold !"));
				Blackboard->SetValueAsVector(GetSelectedBlackboardKey(), Player->GetActorLocation());// Blackboardの値にPlayerの位置をセットする
				OwnerController->SetFocus(Player);// Playerにフォーカスを合わせる
			}
		}
		else
		{
			Blackboard->ClearValue(GetSelectedBlackboardKey());// Blackboardの値をクリアする
			OwnerController->ClearFocus(EAIFocusPriority::Gameplay);// フォーカスをクリアする
		}
	}
}
