// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "Engine/LevelScriptActor.h"
#include "MyLevelScript_CPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS2_5D_API AMyLevelScript_CPP : public ALevelScriptActor
{
	GENERATED_BODY()
public:
	UBoxComponent* goal;
	
	virtual void BeginPlay() override;
	void Win(UPrimitiveComponent* overlappedComponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex,
		bool fromSweep, const FHitResult& sweepResult);
};
