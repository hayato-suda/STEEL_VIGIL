// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_ActorLocationRandom.h"

#include "CivilianAI.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"


UBTService_ActorLocationRandom::UBTService_ActorLocationRandom()
{
	NodeName = TEXT("Actor Location Random");
}

void UBTService_ActorLocationRandom::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	APawn* Pawn = OwnerComp.GetAIOwner()->GetPawn();// AIController‚ª§Œä‚µ‚Ä‚¢‚éPawn‚ðŽæ“¾‚·‚é
	if (!Pawn)return;

	FVector ActorLocation = Pawn->GetActorLocation();
	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());

	if (NavSys)
	{
		NavSys->GetRandomReachablePointInRadius(ActorLocation, 3000.0f, OutResult);
		OwnerComp.GetBlackboardComponent()->SetValueAsVector("RandomLocation", OutResult.Location);
	}	
}
