// Fill out your copyright notice in the Description page of Project Settings.


#include "CollectableTube_CPP.h"

// Sets default values
ACollectableTube_CPP::ACollectableTube_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	collider = CreateDefaultSubobject<UCapsuleComponent>("Collider");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(collider);
}

// Called when the game starts or when spawned
void ACollectableTube_CPP::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACollectableTube_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

