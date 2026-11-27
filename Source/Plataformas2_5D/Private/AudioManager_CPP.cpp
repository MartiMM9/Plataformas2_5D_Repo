// Fill out your copyright notice in the Description page of Project Settings.


#include "AudioManager_CPP.h"

#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AAudioManager_CPP::AAudioManager_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AAudioManager_CPP::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAudioManager_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AAudioManager_CPP::PlayMusic(USoundBase* _music, float _volume, float _pitch)
{
	musicAudio = UGameplayStatics::SpawnSound2D(this, _music, _volume, _pitch);
}

void AAudioManager_CPP::ModifyMusic(float _volume, float _pitch)
{
	if (musicAudio)
	{
		musicAudio->PitchMultiplier = _pitch;
		musicAudio->VolumeMultiplier = _volume;
	}
}

void AAudioManager_CPP::StopMusic()
{
	if (musicAudio)
	{
		musicAudio->Stop();
	}
}

void AAudioManager_CPP::PlaySFX(USoundBase* _sfx, FVector _location, float _volume)
{
	UGameplayStatics::PlaySoundAtLocation(this, _sfx, _location, _volume);
}

