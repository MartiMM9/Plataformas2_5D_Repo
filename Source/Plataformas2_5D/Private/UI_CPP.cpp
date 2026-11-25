// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_CPP.h"

#include "MyGameInstance_CPP.h"

void UUI_CPP::UpdateLifeBar()
{
	UMyGameInstance_CPP* gameInstance = Cast<UMyGameInstance_CPP>(GetGameInstance());
	if (!IsValid(gameInstance))
	{
		return;
	}
	float percent = gameInstance->life / gameInstance->lifeMax;
	LifeBar->SetPercent(percent);
}

void UUI_CPP::UpdateCollectableText()
{
	UMyGameInstance_CPP* gameInstance = Cast<UMyGameInstance_CPP>(GetGameInstance());
	if (!IsValid(gameInstance))
	{
		return;
	}
	Collectable_Text->SetText(FText::AsNumber(gameInstance->collectables));
}
