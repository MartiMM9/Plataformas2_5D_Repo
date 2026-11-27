// Fill out your copyright notice in the Description page of Project Settings.


#include "SoundManager_CPP.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"

void USoundManager_CPP::PlayMusic(USoundBase* _music, float _volume, float _pitch)
{
	musicAudio = UGameplayStatics::SpawnSound2D(this, _music, _volume, _pitch);
}

void USoundManager_CPP::ModifyMusic(float _volume, float _pitch)
{
	if (musicAudio)
	{
		musicAudio->PitchMultiplier = _pitch;
		musicAudio->VolumeMultiplier = _volume;
	}
}

void USoundManager_CPP::StopMusic()
{
	if (musicAudio)
	{
		musicAudio->Stop();
	}
}

void USoundManager_CPP::PlaySFX(USoundBase* _sfx, FVector _location, float _volume)
{
	UGameplayStatics::PlaySoundAtLocation(this, _sfx, _location, _volume);
}
