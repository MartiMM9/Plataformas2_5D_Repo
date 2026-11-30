// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyController_CPP.h"

#include "AIController.h"
#include "MainCharacter_CPP.h"
#include "Components/CapsuleComponent.h"

// Sets default values
AEnemyController_CPP::AEnemyController_CPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	pawnSensing = CreateDefaultSubobject<UPawnSensingComponent>("PawnSensing");
	
	clawCollider = CreateDefaultSubobject<USphereComponent>("ClawCollider");
	const FAttachmentTransformRules attachmentRules =
		FAttachmentTransformRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget,
		EAttachmentRule::KeepWorld, false);
	clawCollider->AttachToComponent(GetMesh(), attachmentRules, "LeftHand");
}

// Called when the game starts or when spawned
void AEnemyController_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	pawnSensing->OnSeePawn.AddDynamic(this, &AEnemyController_CPP::SeePawn);
	
	AAIController* aiController = Cast<AAIController>(GetController());
	if (IsValid(aiController))
	{
		aiController->ReceiveMoveCompleted.AddDynamic(this, &AEnemyController_CPP::OnMoveCompleted);
	}
	
	clawCollider->OnComponentBeginOverlap.AddDynamic(this, &AEnemyController_CPP::OnAttackBeginOverlap);
	
	DisableColliders();
}

// Called every frame
void AEnemyController_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (playerDetected && !isPunching && !death && IsValid(player) && !player->death)
	{
		AAIController* aiController = Cast<AAIController>(GetController());
		if (IsValid(aiController))
		{
			aiController->MoveToActor(player, acceptanceRadius);
		}
	}
}

// Called to bind functionality to input
void AEnemyController_CPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemyController_CPP::SeePawn(APawn* pawn)
{
	if (death)
	{
		return;
	}
	
	player = Cast<AMainCharacter_CPP>(pawn);
	
	if (IsValid(player))
	{
		playerDetected = true;
	}
}

void AEnemyController_CPP::OnMoveCompleted(FAIRequestID requestID, EPathFollowingResult::Type result)
{
	if (result == EPathFollowingResult::Success)
	{
		Attack();
	}
}

void AEnemyController_CPP::TakeDamage(float _damage)
{
	if (death)
	{
		return;
	}
	
	life -= _damage;
	
	if (life <= 0)
	{
		StopAnimMontage(hitAnimMontage);
		StopAnimMontage(attackAnimMontage);
		death = true;
		DisableColliders();
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	else
	{
		DisableColliders();
		PlayAnimMontage(hitAnimMontage);
		onHit = true;
		GetWorld()->GetTimerManager().SetTimer(timer, this, &AEnemyController_CPP::StopHit, hitAnimMontage->GetPlayLength());
	}
}

void AEnemyController_CPP::OnAttackBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMainCharacter_CPP* _player = Cast<AMainCharacter_CPP>(otherActor);
	if (IsValid(_player))
	{
		_player->TakeDamage(damage);
		//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("PUM TE PEGO"));
	}
	else
	{
		//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("Tu quien ere"));
	}
}

void AEnemyController_CPP::ActivateColliders()
{
	clawCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AEnemyController_CPP::DisableColliders()
{
	clawCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AEnemyController_CPP::Attack()
{
	if (isPunching == false && onHit == false && death == false)
	{
		PlayAnimMontage(attackAnimMontage);
		isPunching = true;
		GetWorld()->GetTimerManager().SetTimer(timer2, this, &AEnemyController_CPP::StopPunching, attackAnimMontage->GetPlayLength());
	}
}

void AEnemyController_CPP::StopPunching()
{
	isPunching = false;
}

void AEnemyController_CPP::StopHit()
{
	onHit = false;
}

