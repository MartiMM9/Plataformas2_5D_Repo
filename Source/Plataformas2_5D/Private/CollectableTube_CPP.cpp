// Fill out your copyright notice in the Description page of Project Settings.


#include "CollectableTube_CPP.h"

#include "MainCharacter_CPP.h"

// Sets default values
ACollectableTube_CPP::ACollectableTube_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	collider = CreateDefaultSubobject<UCapsuleComponent>("Collider");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(collider);
	timeline = CreateDefaultSubobject<UTimelineComponent>("Timeline");
}

// Called when the game starts or when spawned
void ACollectableTube_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	collider->OnComponentBeginOverlap.AddDynamic(this, &ACollectableTube_CPP::OnPlayerBeginOverlap);
	
	if (curve)
	{
		FOnTimelineFloat progressFunction;
		progressFunction.BindUFunction(this, FName("TimelineProgress"));
		timeline->AddInterpFloat(curve, progressFunction);
		
		timeline->SetLooping(true);
		timeline->SetPlayRate(1);
		timeline->PlayFromStart();
	}
}

// Called every frame
void ACollectableTube_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void ACollectableTube_CPP::OnPlayerBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMainCharacter_CPP* player = Cast<AMainCharacter_CPP>(otherActor);
	if (IsValid(player))
	{
		player->GetCollectable(this);
		Destroy();
	}
}

void ACollectableTube_CPP::TimelineProgress(float progress)
{
	SetActorRotation(FRotator(0,progress,0));
}

