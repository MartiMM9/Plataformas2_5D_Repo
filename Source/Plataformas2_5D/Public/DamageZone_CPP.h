// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageZone_CPP.generated.h"

UCLASS()
class PLATAFORMAS2_5D_API ADamageZone_CPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADamageZone_CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	UPROPERTY(EditAnywhere)
	UPrimitiveComponent* object;
	UPROPERTY(EditAnywhere, Category = Values)
	float damage;
	UPROPERTY(EditAnywhere, Category = Respawn)
	AActor* respawn;
	UPROPERTY()
	USceneComponent* root;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void OnPlayerOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex,
		bool fromSweep, const FHitResult& sweepResult);
};
