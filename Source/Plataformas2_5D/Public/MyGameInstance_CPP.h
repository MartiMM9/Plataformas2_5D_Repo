// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstance_CPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS2_5D_API UMyGameInstance_CPP : public UGameInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = Parameters)
	float life;
	UPROPERTY(EditAnywhere, Category = Parameters)
	float lifeMax;
	UPROPERTY(EditAnywhere, Category = Parameters)
	int collectables;
	UPROPERTY(EditAnywhere, Category = Parameters)
	bool isPaused;
	
	//UFUNCTION(BlueprintCallable)
	//virtual void Init() override; //Se ejecuta al iniciar el GameInstance
};
