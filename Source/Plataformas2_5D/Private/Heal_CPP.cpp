// Fill out your copyright notice in the Description page of Project Settings.


#include "Heal_CPP.h"

#include "MainCharacter_CPP.h"
#include "MyGameInstance_CPP.h"
#include "Components/CapsuleComponent.h"

// Sets default values
AHeal_CPP::AHeal_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	collider = CreateDefaultSubobject<UCapsuleComponent>("Collider");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(collider);
	timeline = CreateDefaultSubobject<UTimelineComponent>("Timeline");
}

// Called when the game starts or when spawned
void AHeal_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	collider->OnComponentBeginOverlap.AddDynamic(this, &AHeal_CPP::OnPlayerBeginOverlap);
	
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
void AHeal_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AHeal_CPP::OnPlayerBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMainCharacter_CPP* player = Cast<AMainCharacter_CPP>(otherActor);
	if (IsValid(player))
	{
		UMyGameInstance_CPP* gameInstance = Cast<UMyGameInstance_CPP>(GetGameInstance());
		if (IsValid(gameInstance))
		{
			if (gameInstance->life >= gameInstance->lifeMax)
			{
				return;
			}
		}
		
		player->GetHeal();
		Destroy();
	}
}

void AHeal_CPP::TimelineProgress(float progress)
{
	SetActorRotation(FRotator(0,progress,0));
}

