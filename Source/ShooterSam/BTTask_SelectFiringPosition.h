// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"

#include "BehaviorTree/BehaviorTreeTypes.h" // FBlackboardKeySelector（エディタでBlackboardキーを選ぶ欄）を使うため

#include "BTTask_SelectFiringPosition.generated.h"


class UEnvQuery;// 前方宣言
struct FEnvQueryResult; // クエリ結果の構造体。ヘッダでは共有ポインタの引数として使うだけなので、前方宣言で足りる

/**
 * 
 */
UCLASS()
class SHOOTERSAM_API UBTTask_SelectFiringPosition : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_SelectFiringPosition();


	// BTがこのタスクの番になったときに呼ばれる関数
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	// タスクが終わった（成功・失敗・中断のどれでも）ときに呼ばれる後片付け用関数
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

	// BTエディタのノード上に表示される説明文を返す関数（動作には無関係、見た目用）
	virtual FString GetStaticDescription() const override;

protected:
	UPROPERTY(EditAnywhere, Category = "EQS") TObjectPtr<UEnvQuery> QueryTemplate; // TObjectPtr は UObject 用のポインタ

	UPROPERTY(EditAnywhere, Category = "Blackboard") FBlackboardKeySelector ResultLocationKey; // エディタ上で「どのキーに書くか」を選ぶための型。今回は FiringPosition を選ぶ

private:
	// クエリの実行が終わったときに、エンジンから自動で呼ばれる関数
	void OnQueryFinished(TSharedPtr<FEnvQueryResult> Result);// 引数の TSharedPtr<FEnvQueryResult> は「クエリ結果一式への共有ポインタ」


	TWeakObjectPtr<UBehaviorTreeComponent> CachedOwnerComp; // 結果が返ってきたときに使う相手を覚えておく。TWeakObjectPtr は「相手が破棄されたら自動で無効になる弱い参照」で、消えた相手に触って落ちる事故を防ぐ
	bool bAwaitingResult = false; // 「いま結果待ち中か」の旗。結果が遅れて届いたときの判定に使う

};
