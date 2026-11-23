// Fill out your copyright notice in the Description page of Project Settings.


#include "MainCharacter_AnimInstance.h"

#include "GameFramework/CharacterMovementComponent.h"

void UMainCharacter_AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	if (!IsValid(player))
	{
		return;
	}
	
	movement = FMath::Abs(player->movement);
	isJumping = player->GetCharacterMovement()->IsFalling();
	death = player->death;
	isCrouching = player->IsCrouched();
}

void UMainCharacter_AnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	player = Cast<AMainCharacter_CPP>(TryGetPawnOwner());
}
