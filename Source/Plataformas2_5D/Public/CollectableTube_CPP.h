// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "CollectableTube_CPP.generated.h"

UCLASS()
class PLATAFORMAS2_5D_API ACollectableTube_CPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACollectableTube_CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	//Components
	UPROPERTY(EditAnywhere)
	UCapsuleComponent* collider;
	UPROPERTY(EditAnywhere)
	UPrimitiveComponent* mesh;
	UPROPERTY()
	UTimelineComponent* timeline;
	UPROPERTY(EditAnywhere, Category = Animation)
	UCurveFloat* curve;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void OnPlayerBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex,
		bool fromSweep, const FHitResult& sweepResult);
	UFUNCTION()
	void TimelineProgress(float progress);
};
