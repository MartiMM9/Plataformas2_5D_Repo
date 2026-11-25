// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy_AnimInstance.h"

#include "GameFramework/CharacterMovementComponent.h"

void UEnemy_AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (IsValid(enemy))
	{
		speed = FMath::Abs(enemy->GetCharacterMovement()->Velocity.X);
		death = enemy->death;
	}
}

void UEnemy_AnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	enemy = Cast<AEnemyController_CPP>(TryGetPawnOwner());
}
