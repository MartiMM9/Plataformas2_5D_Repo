// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAttackNotifyState.h"

#include "EnemyController_CPP.h"

void UEnemyAttackNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                          float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	AEnemyController_CPP* enemy = Cast<AEnemyController_CPP>(MeshComp->GetOwner());
	if (IsValid(enemy))
	{
		enemy->ActivateColliders();
	}
}

void UEnemyAttackNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	AEnemyController_CPP* enemy = Cast<AEnemyController_CPP>(MeshComp->GetOwner());
	if (IsValid(enemy))
	{
		enemy->DisableColliders();
	}
}
