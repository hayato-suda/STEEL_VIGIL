// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"

#include "ShooterSamCharacter.h"

#include "BTService_ActorLocationRandom.generated.h"


/**
 * 
 */
UCLASS()
class SHOOTERSAM_API UBTService_ActorLocationRandom : public UBTService_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTService_ActorLocationRandom();

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)override;

	FNavLocation OutResult;
	
};
