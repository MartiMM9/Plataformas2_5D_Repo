// Fill out your copyright notice in the Description page of Project Settings.


#include "MyLevelScript_CPP.h"
#include "EngineUtils.h"

void AMyLevelScript_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	for (TActorIterator<AActor> actor (GetWorld()); actor; ++actor)
	{
		if (actor->ActorHasTag("Goal"))
		{
			goal = actor->FindComponentByClass<UBoxComponent>();
		}
	}
	
	if (!IsValid(goal))
	{
		return;
	}
	goal->OnComponentBeginOverlap.AddDynamic(this, &AMyLevelScript_CPP::Win);
}

void AMyLevelScript_CPP::Win(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	//Cast Player y EndLevel
}
