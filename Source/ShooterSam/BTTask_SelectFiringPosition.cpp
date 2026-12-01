// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_SelectFiringPosition.h"

#include "AIController.h" // AAIController（AIの操縦者）を使うため
#include "BehaviorTree/BlackboardComponent.h" // Blackboardへ値を読み書きするため
#include "EnvironmentQuery/EnvQueryManager.h" // FEnvQueryRequest（EQSの実行依頼）を使うため
#include "EnvironmentQuery/EnvQuery.h" // UEnvQueryの完全な定義（GetName()を呼ぶため）


UBTTask_SelectFiringPosition::UBTTask_SelectFiringPosition()
{
	NodeName = "Select Firing Position"; // BTエディタのノードに表示される名前

	// BTノードは通常、全AIで1個を共有する。true にするとAIごとにコピーが作られ、メンバ変数に「実行中の状態」を持てるようになる
	bCreateNodeInstance = true;

	// タスク終了時に OnTaskFinished を呼んでもらうためのフラグ
	bNotifyTaskFinished = true;


}

EBTNodeResult::Type UBTTask_SelectFiringPosition::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	
	AAIController* AIController = OwnerComp.GetAIOwner(); // このBTを動かしているAIController
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent(); // 結果の書き込み先
	APawn* Pawn = AIController ? AIController->GetPawn() : nullptr; // AIが操作している敵キャラ本体

	// 欠けが無いかの確認
	if (!Pawn || !Blackboard || !QueryTemplate)
	{
		return EBTNodeResult::Failed;
	}

	// クエリの結果は「後から」届くので、そのときに使う相手と「結果待ち中」の旗を覚えておく
	CachedOwnerComp = &OwnerComp; // 無効になる対象
	bAwaitingResult = true; // 結果待ち中

	// EQSクエリの実行依頼を作る
	FEnvQueryRequest Request(QueryTemplate, Pawn); //（実行するクエリのアセット、Querierになる敵本体）

	// 実行開始
	// SingleResult は「最高スコアの1点だけをもらう」モード。この座標に移動させる
	// CreateUObject は「終わったら OnQueryFinished を呼んで」という折り返し予約の登録
	Request.Execute(EEnvQueryRunMode::SingleResult,
		FQueryFinishedSignature::CreateUObject(this, &UBTTask_SelectFiringPosition::OnQueryFinished));


	return EBTNodeResult::InProgress;
}


// 最高スコアの座標が返ってきたあとに呼ばれる関数
void UBTTask_SelectFiringPosition::OnQueryFinished(TSharedPtr<FEnvQueryResult> Result)
{
	// タスクが既に中断・終了しているなら、遅れて届いた結果は捨てる。
	// 敵はもう別の行動に移っているので、今さら座標を書き込むと邪魔になる
	if (!bAwaitingResult || !CachedOwnerComp.IsValid())
	{
		return;
	}
	bAwaitingResult = false; // 結果待ちフラグを下ろす

	UBehaviorTreeComponent* OwnerComp = CachedOwnerComp.Get();
	UBlackboardComponent* Blackboard = OwnerComp->GetBlackboardComponent();
	AAIController* AIController = OwnerComp->GetAIOwner();
	APawn* Pawn = AIController ? AIController->GetPawn() : nullptr;

	if (!Blackboard || !Pawn)
	{
		// 相手が消えていたら失敗としてタスクを閉じる
		FinishLatentTask(*OwnerComp, EBTNodeResult::Failed);
		return;
	}

	if (Result.IsValid() && Result->IsSuccessful()) // IsSuccessful = 候補点が1つ以上見つかったか
	{
		// 候補はスコア順に並んでいるので、0番目が最良の点。その座標を取り出す
		const FVector BestLocation = Result->GetItemAsLocation(0);

		// Blackboardの FiringPosition キーへ書き込む（BT側の MoveTo がこれを読んで移動する）
		Blackboard->SetValueAsVector(ResultLocationKey.SelectedKeyName, BestLocation);
	}
	else
	{
		// フォールバック（保険処理）：候補が1つも取れなかった場合、ここでタスクを失敗にすると Chase 全体が崩れて敵が帰還してしまうので、
		// 「現在位置」を書き込んで成功扱いにし、その場で射撃を続けさせる
		if (!Result.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("SelectFiringPosition: INVALID result - query did not run"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("SelectFiringPosition: NO ITEMS passed the filters"));
		}
		Blackboard->SetValueAsVector(ResultLocationKey.SelectedKeyName, Pawn->GetActorLocation());
	}

	// InProgress で待たせていたBTに「終わった（成功）」と伝え、次のノードへ進ませる。
	// これを呼ばないとBTがこのタスクで止まりっぱなしになる
	FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
}

// 後片付け
void UBTTask_SelectFiringPosition::OnTaskFinished(UBehaviorTreeComponent & OwnerComp, uint8 * NodeMemory, EBTNodeResult::Type TaskResult)
	{
		bAwaitingResult = false; // フラグを下ろす
		CachedOwnerComp.Reset(); // 覚えていた相手を忘れる
		Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult); // 親クラスの後片付けも呼ぶ
	}

// BTエディタのノード上に表示される説明文（どのクエリを、どのキーに書くか）。動作には無関係
FString UBTTask_SelectFiringPosition::GetStaticDescription() const
	{
		return FString::Printf(TEXT("Query: %s\nKey: %s"),
			QueryTemplate ? *QueryTemplate->GetName() : TEXT("None"),
			*ResultLocationKey.SelectedKeyName.ToString());
	}