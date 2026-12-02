//Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CollectableTube_CPP.h"
#include "UI_CPP.h"
#include "GameFramework/Character.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "Sound/SoundCue.h"
#include "MainCharacter_CPP.generated.h"

//class UCameraComponent; //referencia blanda (no incluye el codigo, solo funciona en este codigo)
class UInputMappingContext;
class UInputAction;
class UAnimMontage;
struct FInputActionValue;

UCLASS() //Macro
class PLATAFORMAS2_5D_API AMainCharacter_CPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMainCharacter_CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override; //override es solo informativo
	//virtual hace que se priorice la funcion heredada

public:
	int combo;
	int lastCombo;
	bool death;
	float movement;
	UPROPERTY(EditAnywhere, Category = Values)
	float damage;
	UPROPERTY(EditAnywhere, Category = Values)
	float specialDamage;
	UPROPERTY(EditAnywhere, Category = Values)
	float healAmount;
	bool isHit;
	
	FTimerHandle timer;
	FTimerHandle timer2;
	FTimerHandle timer3;
	
	//Components
	UPROPERTY(EditAnywhere, Category = Components)
	UCameraComponent* Camera;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* leftPunch;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* rightPunch;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* kick;
	UPROPERTY(EditAnywhere, Category = UIComponents)
	TSubclassOf<UUI_CPP> uiCPPClass; //Esto es una clase
	UPROPERTY(EditAnywhere, Category = UIComponents)
	UUI_CPP* gameplayWidget; //Esto es un objeto
	
	//Inputs
	UPROPERTY(EditAnywhere, Category = Inputs)
	UInputMappingContext* mappingContext;
	UPROPERTY(EditAnywhere, Category = Inputs)
	UInputAction* moveAction;
	UPROPERTY(EditAnywhere, Category = Inputs)
	UInputAction* jumpAction;
	UPROPERTY(EditAnywhere, Category = Inputs)
	UInputAction* attackAction;
	UPROPERTY(EditAnywhere, Category = Inputs)
	UInputAction* crouchAction;
	UPROPERTY(EditAnywhere, Category = Inputs)
	UInputAction* specialAttackAction;
	UPROPERTY(EditAnywhere, Category = Inputs)
	UInputAction* pauseAction;
	
	//AnimMontage
	UPROPERTY(EditAnywhere, Category = AnimMontage)
	UAnimMontage* attack1AnimMontage;
	UPROPERTY(EditAnywhere, Category = AnimMontage)
	UAnimMontage* attack2AnimMontage;
	UPROPERTY(EditAnywhere, Category = AnimMontage)
	UAnimMontage* attack3AnimMontage;
	UPROPERTY(EditAnywhere, Category = AnimMontage)
	UAnimMontage* specialAttackAnimMontage;
	UPROPERTY(EditAnywhere, Category = AnimMontage)
	UAnimMontage* hitAnimMontage;
	
	//Sonidos
	UPROPERTY(EditAnywhere, Category = Sound)
	USoundBase* deathSound;
	UPROPERTY(EditAnywhere, Category = Sound)
	USoundCue* stepsCue;
	UPROPERTY(EditAnywhere, Category = Sound)
	USoundCue* hitsCue;
	UPROPERTY(EditAnywhere, Category = Sound)
	USoundCue* punchesCue;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override; //Sirve para setear los input
	
	void Move(const FInputActionValue& value);
	void StopMovement();
	void Attack(const FInputActionValue& value);
	void ContinueCombo();
	void SpecialAttack(const FInputActionValue& value);
	void Jumping(const FInputActionValue& value);
	void Crouching(const FInputActionValue& value);
	void StopCrouching(const FInputActionValue& value);
	void Pause(const FInputActionValue& value);
	UFUNCTION()
	void OnAttackBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex,
		bool fromSweep, const FHitResult& sweepResult);
	void ActivateColliders();
	void DisableColliders();
	void TakeDamage(float _damage);
	void StopHit();
	void ResetInstance();
	void GetCollectable(ACollectableTube_CPP* collectable);
	void GetHeal();
};
