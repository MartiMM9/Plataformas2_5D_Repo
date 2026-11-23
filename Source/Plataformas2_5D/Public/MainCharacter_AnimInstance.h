// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MainCharacter_CPP.h"
#include "Animation/AnimInstance.h"
#include "MainCharacter_AnimInstance.generated.h"

class UAnimMontage;

/**
 * 
 */
UCLASS()
class PLATAFORMAS2_5D_API UMainCharacter_AnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float movement;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool isJumping;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool death;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool isCrouching;
	
	AMainCharacter_CPP* player;
	
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; //update
	virtual void NativeInitializeAnimation() override; //start
};
