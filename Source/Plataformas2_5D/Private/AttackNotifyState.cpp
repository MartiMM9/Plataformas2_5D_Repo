// Fill out your copyright notice in the Description page of Project Settings.


#include "AttackNotifyState.h"
#include "MainCharacter_CPP.h"

void UAttackNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	AMainCharacter_CPP* player = Cast<AMainCharacter_CPP>(MeshComp->GetOwner());
	if (!IsValid(player))
	{
		return;
	}
	player->ActivateColliders();
}

void UAttackNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	AMainCharacter_CPP* player = Cast<AMainCharacter_CPP>(MeshComp->GetOwner());
	if (!IsValid(player))
	{
		return;
	}
	player->DisableColliders();
}

void UAttackNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
}
