// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AudioManager_CPP.generated.h"

UCLASS()
class PLATAFORMAS2_5D_API AAudioManager_CPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAudioManager_CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	UAudioComponent* musicAudio;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	void PlayMusic(USoundBase* _music, float _volume = 1, float _pitch = 1);
	void ModifyMusic(float _volume, float _pitch);
	void StopMusic();
	void PlaySFX(USoundBase* _sfx, FVector _location, float _volume = 1);
};
