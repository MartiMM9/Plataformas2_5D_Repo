// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AITypes.h"
#include "MainCharacter_CPP.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "EnemyController_CPP.generated.h"

UCLASS()
class PLATAFORMAS2_5D_API AEnemyController_CPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyController_CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere, Category = Values)
	float acceptanceRadius;
	bool death;
	bool playerDetected;
	bool isPunching;
	UPROPERTY(EditAnywhere, Category = Values)
	float life;
	bool onHit;
	UPROPERTY(EditAnywhere, Category = Values)
	float damage;
	AMainCharacter_CPP* player;
	
	FTimerHandle timer;
	FTimerHandle timer2;
	
	//Components
	UPROPERTY(EditAnywhere)
	UPawnSensingComponent* pawnSensing;
	UPROPERTY(EditAnywhere)
	USphereComponent* clawCollider;
	
	//AnimMontage
	UPROPERTY(EditAnywhere, Category = AnimMontage)
	UAnimMontage* hitAnimMontage;
	UPROPERTY(EditAnywhere, Category = AnimMontage)
	UAnimMontage* attackAnimMontage;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void SeePawn(APawn* pawn);
	UFUNCTION()
	void OnMoveCompleted(FAIRequestID requestID, EPathFollowingResult::Type result);
	void TakeDamage(float _damage);
	UFUNCTION()
	void OnAttackBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex,
		bool fromSweep, const FHitResult& sweepResult);
	void ActivateColliders();
	void DisableColliders();
	void Attack();
	void StopPunching();
	void StopHit();
};
