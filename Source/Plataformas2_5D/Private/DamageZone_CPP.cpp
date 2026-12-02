// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageZone_CPP.h"

#include "MainCharacter_CPP.h"

// Sets default values
ADamageZone_CPP::ADamageZone_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	root = CreateDefaultSubobject<USceneComponent>("Root");
	object = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	object->SetupAttachment(root);
}

// Called when the game starts or when spawned
void ADamageZone_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	object->OnComponentBeginOverlap.AddDynamic(this, &ADamageZone_CPP::OnPlayerOverlap);
}

// Called every frame
void ADamageZone_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADamageZone_CPP::OnPlayerOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMainCharacter_CPP* player = Cast<AMainCharacter_CPP>(otherActor);
	if (IsValid(player))
	{
		player->TakeDamage(damage);
		player->SetActorLocation(respawn->GetActorLocation());
	}
}

