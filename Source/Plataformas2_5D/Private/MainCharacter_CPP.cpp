// Fill out your copyright notice in the Description page of Project Settings.


#include "MainCharacter_CPP.h"

#include <string>

#include "EnemyController_CPP.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "MyGameInstance_CPP.h"
#include "SoundManager_CPP.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AMainCharacter_CPP::AMainCharacter_CPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>("Camera"); //Crear un objeto en Unreal
	Camera->SetupAttachment(RootComponent);
	
	leftPunch = CreateDefaultSubobject<USphereComponent>("LeftPunch");
	rightPunch = CreateDefaultSubobject<USphereComponent>("RightPunch");
	kick = CreateDefaultSubobject<USphereComponent>("Kick");
	const FAttachmentTransformRules attachmentRules =
		FAttachmentTransformRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget,
		EAttachmentRule::KeepWorld, false); //Reglas necesarias para AttachToComponent
	leftPunch->AttachToComponent(GetMesh(), attachmentRules,"LeftHand");
	rightPunch->AttachToComponent(GetMesh(), attachmentRules,"RightHand");
	kick->AttachToComponent(GetMesh(), attachmentRules,"RightFoot");
	leftPunch->SetSphereRadius(20);
	rightPunch->SetSphereRadius(20);
	kick->SetSphereRadius(25);
}

// Called when the game starts or when spawned
void AMainCharacter_CPP::BeginPlay()
{
	Super::BeginPlay(); //Super sirve para llamar a la funcion original (necesario en Unreal)
	//Asignamos el PlayerController
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!IsValid(playerController))
	{
		return;
	}
	//Asignamos el EnhancedInputLocalPlayerSubsystem
	UEnhancedInputLocalPlayerSubsystem* subsystem = 
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer());
	if (!IsValid(subsystem))
	{
		return;
	}
	//Añadimos el Mapping Context
	subsystem->AddMappingContext(mappingContext, 0);
	
	if (!IsValid(leftPunch) || !IsValid(rightPunch) || !IsValid(kick))
	{
		return;
	}
	leftPunch->OnComponentBeginOverlap.AddDynamic(this, &AMainCharacter_CPP::OnAttackBeginOverlap);
	rightPunch->OnComponentBeginOverlap.AddDynamic(this, &AMainCharacter_CPP::OnAttackBeginOverlap);
	kick->OnComponentBeginOverlap.AddDynamic(this, &AMainCharacter_CPP::OnAttackBeginOverlap);
	
	DisableColliders();
	
	GetWorld()->GetTimerManager().SetTimer(timer, this,&AMainCharacter_CPP::ResetInstance, 0.2f);
	
	gameplayWidget = CreateWidget<UUI_CPP>(playerController, uiCPPClass);
	if (IsValid(gameplayWidget))
	{
		gameplayWidget->AddToViewport();
		gameplayWidget->UpdateLifeBar();
		gameplayWidget->UpdateCollectableText();
	}
	//UE_Log(LogTemp, Log, TEXT("Antonio halcon patina mogollon")); //Es un log que aparece en la consola
	//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("Antonio halcon patina mogollon")); //Es el print string de blueprints
}

// Called every frame
void AMainCharacter_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AMainCharacter_CPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* enhancedComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!IsValid(enhancedComponent))
	{
		return;
	}
	enhancedComponent->BindAction(moveAction, ETriggerEvent::Triggered, this, &AMainCharacter_CPP::Move);
	enhancedComponent->BindAction(moveAction, ETriggerEvent::Completed, this, &AMainCharacter_CPP::StopMovement);
	enhancedComponent->BindAction(jumpAction, ETriggerEvent::Started, this, &AMainCharacter_CPP::Jumping);
	enhancedComponent->BindAction(attackAction, ETriggerEvent::Started, this, &AMainCharacter_CPP::Attack);
	enhancedComponent->BindAction(specialAttackAction, ETriggerEvent::Started, this, &AMainCharacter_CPP::SpecialAttack);
	enhancedComponent->BindAction(crouchAction, ETriggerEvent::Started, this, &AMainCharacter_CPP::Crouching);
	enhancedComponent->BindAction(crouchAction, ETriggerEvent::Completed, this, &AMainCharacter_CPP::StopCrouching);
	enhancedComponent->BindAction(pauseAction, ETriggerEvent::Started, this, &AMainCharacter_CPP::Pause);
}

void AMainCharacter_CPP::Move(const FInputActionValue& value)
{
	if (combo > 0 || death)
	{
		return;
	}
	
	movement = value.Get<float>();
	AddMovementInput(FVector(movement, 0,0));
	
	if (movement < 0)
	{
		GetMesh()->SetWorldRotation(FRotator(0, 90, 0));
	}
	else
	{
		GetMesh()->SetWorldRotation(FRotator(0, 270, 0));
	}
}

void AMainCharacter_CPP::StopMovement()
{
	movement = 0;
}

void AMainCharacter_CPP::Attack(const FInputActionValue& value)
{
	if (GetCharacterMovement()->IsFalling() || death)
	{
		return;
	}

	if (combo == 0)
	{
		combo = 1;
		lastCombo = 1;
		PlayAnimMontage(attack1AnimMontage);
		float duration = attack1AnimMontage->GetPlayLength();
		if (duration <= 0.f)
		{
			combo = 0;
			lastCombo = 0;
			return;
		}
		GetWorld()->GetTimerManager().SetTimer(timer, this,
		   &AMainCharacter_CPP::ContinueCombo, duration - 0.3f);
	}
	else if (combo == lastCombo && combo < 3)
	{
		combo++;
	}
	
	DisableColliders();
}

void AMainCharacter_CPP::ContinueCombo()
{
	if (death || isHit || combo == lastCombo)
	{
		combo = 0;
		lastCombo = 0;
		return;
	}

	lastCombo = combo;

	UAnimMontage* montage = (combo == 2) ? attack2AnimMontage : attack3AnimMontage;
	PlayAnimMontage(montage);
	float duration = montage->GetPlayLength();

	if (duration <= 0.f)
	{
		combo = 0;
		lastCombo = 0;
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(timer, this,
	   &AMainCharacter_CPP::ContinueCombo, duration - 0.3f);
}

void AMainCharacter_CPP::SpecialAttack(const FInputActionValue& value)
{
	if (GetCharacterMovement()->IsFalling() || death)
	{
		return;
	}
	
	DisableColliders();
	combo = 3;
	lastCombo = 3;
	PlayAnimMontage(specialAttackAnimMontage);
	GetWorld()->GetTimerManager().SetTimer(timer, this,
	   &AMainCharacter_CPP::ContinueCombo, specialAttackAnimMontage->GetPlayLength() - 0.3f);
}

void AMainCharacter_CPP::Jumping(const FInputActionValue& value)
{
	if (death)
	{
		return;
	}
	
	if (combo<1)
	{
		Jump();
		
		USoundManager_CPP* audioManager = GetGameInstance()->GetSubsystem<USoundManager_CPP>();
		if (IsValid(audioManager))
		{
			audioManager->PlaySFX(stepsCue, GetActorLocation());
		}
		
		//UGameplayStatics::PlaySoundAtLocation(this, stepsCue, GetActorLocation());
		//UGameplayStatics::PlaySound2D(this, stepsCue);
		
		//UAudioComponent* audio = UGameplayStatics::SpawnSound2D(this, stepsCue);
		//UAudioComponent* audio2 = UGameplayStatics::SpawnSoundAtLocation(this, stepsCue, GetActorLocation());
		//UAudioComponent* audio3 = UGameplayStatics::SpawnSoundAttached(stepsCue, leftPunch);
	}
}

void AMainCharacter_CPP::Crouching(const FInputActionValue& value)
{
	if (death || GetCharacterMovement()->IsFalling())
	{
		return;
	}
	
	if (!IsCrouched())
	{
		Crouch();
		Camera->SetRelativeLocation(FVector(0, 700, 128));
	}
}

void AMainCharacter_CPP::StopCrouching(const FInputActionValue& value)
{
	if (death || GetCharacterMovement()->IsFalling())
	{
		return;
	}
	
	if (IsCrouched())
	{
		UnCrouch();
		Camera->SetRelativeLocation(FVector(0, 700, 80));
	}
}

void AMainCharacter_CPP::Pause(const FInputActionValue& value)
{
	if (death)
	{
		return;
	}
}

void AMainCharacter_CPP::OnAttackBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	 AEnemyController_CPP* enemy = Cast<AEnemyController_CPP>(otherActor);
	 if(!IsValid(enemy))
	 {
	 	return;
	 }
	if (combo == 3)
	{
		enemy->TakeDamage(specialDamage);
	}
	else
	{
		enemy->TakeDamage(damage);
	}
	 
}

void AMainCharacter_CPP::ActivateColliders()
{
	leftPunch->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	rightPunch->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	kick->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AMainCharacter_CPP::DisableColliders()
{
	leftPunch->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	rightPunch->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	kick->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMainCharacter_CPP::TakeDamage(float _damage)
{
	if (death)
	{
		return;
	}
	
	UMyGameInstance_CPP* gameInstance = Cast<UMyGameInstance_CPP>(GetGameInstance());
	if(!IsValid(gameInstance))
	{
		return;
	}
	
	gameInstance->life -= _damage;
	
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!IsValid(playerController))
	{
		return;
	}
	DisableInput(playerController);
	combo = 0;
	lastCombo = 0;
	
	if (gameInstance->life <= 0)
	{
		death = true;
		DisableColliders();
		StopAnimMontage(attack1AnimMontage);
		StopAnimMontage(attack2AnimMontage);
		StopAnimMontage(attack3AnimMontage);
		StopAnimMontage(specialAttackAnimMontage);
		//Acceder a UI de muerte
	}
	else
	{
		DisableColliders();
		StopAnimMontage(attack1AnimMontage);
		StopAnimMontage(attack2AnimMontage);
		StopAnimMontage(attack3AnimMontage);
		StopAnimMontage(specialAttackAnimMontage);
		PlayAnimMontage(hitAnimMontage);
		isHit = true;
		GetWorld()->GetTimerManager().SetTimer(timer, this,
				&AMainCharacter_CPP::StopHit, hitAnimMontage->GetPlayLength());
	}
	
	gameplayWidget->UpdateLifeBar();
}

void AMainCharacter_CPP::StopHit()
{
	isHit = false;
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!IsValid(playerController))
	{
		return;
	}
	EnableInput(playerController);
}

void AMainCharacter_CPP::ResetInstance()
{
	UMyGameInstance_CPP* gameInstance = Cast<UMyGameInstance_CPP>(GetGameInstance());
	if (IsValid(gameInstance))
	{
		gameInstance->life = gameInstance->lifeMax;
		gameInstance->collectables = 0;
	}
}

void AMainCharacter_CPP::GetCollectable(ACollectableTube_CPP* collectable)
{
	UMyGameInstance_CPP* gameInstance = Cast<UMyGameInstance_CPP>(GetGameInstance());
	if (IsValid(gameInstance))
	{
		gameInstance->collectables += 1;
		gameplayWidget->UpdateCollectableText();
	}
}

void AMainCharacter_CPP::GetHeal()
{
	UMyGameInstance_CPP* gameInstance = Cast<UMyGameInstance_CPP>(GetGameInstance());
	if (IsValid(gameInstance))
	{
		gameInstance->life += healAmount;
		
		if (gameInstance->life >= gameInstance->lifeMax)
		{
			gameInstance->life = gameInstance->lifeMax;
		}
		
		gameplayWidget->UpdateLifeBar();
	}
}

