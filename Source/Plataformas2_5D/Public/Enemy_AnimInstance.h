// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyController_CPP.h"
#include "Animation/AnimInstance.h"
#include "Enemy_AnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS2_5D_API UEnemy_AnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float speed;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool death;
	
	AEnemyController_CPP* enemy;
	
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; //update
	virtual void NativeInitializeAnimation() override; //start
};
