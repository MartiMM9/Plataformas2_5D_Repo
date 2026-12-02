// Fill out your copyright notice in the Description page of Project Settings.


#include "WinUI_CPP.h"

#include "MyGameInstance_CPP.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UWinUI_CPP::NextLevelButtonClicked()
{
	
}

void UWinUI_CPP::RestartButtonClicked()
{
	UGameplayStatics::OpenLevel(this, FName(UGameplayStatics::GetCurrentLevelName(this)));
}

void UWinUI_CPP::MainMenuButtonClicked()
{
	UGameplayStatics::OpenLevel(this, "MainMenu");
}

void UWinUI_CPP::ExitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}

void UWinUI_CPP::ShowCollectables(float _maxCollectables)
{
	UMyGameInstance_CPP* gameInstance = Cast<UMyGameInstance_CPP>(GetGameInstance());
	if (IsValid(gameInstance))
	{
		const FText texto = FText::Format(
	NSLOCTEXT("WinUI", "WinCollectables", "{0} / {1}"),
			FText::AsNumber(gameInstance->collectables),
			FText::AsNumber(_maxCollectables));
		
		CollectablesText->SetText(texto);
	}
}
