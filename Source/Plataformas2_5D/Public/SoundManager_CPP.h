// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SoundManager_CPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS2_5D_API USoundManager_CPP : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:	
	UAudioComponent* musicAudio;
	
	void PlayMusic(USoundBase* _music, float _volume = 1, float _pitch = 1);
	void ModifyMusic(float _volume, float _pitch);
	void StopMusic();
	void PlaySFX(USoundBase* _sfx, FVector _location, float _volume = 1);
};
