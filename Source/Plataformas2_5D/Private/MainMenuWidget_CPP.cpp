// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuWidget_CPP.h"

#include "Kismet/GameplayStatics.h"

void UMainMenuWidget_CPP::NativeConstruct()
{
	Super::NativeConstruct();
	
	PlayButton->OnClicked.AddDynamic(this, &UMainMenuWidget_CPP::PlayButtonClicked);
	ExitButton->OnClicked.AddDynamic(this, &UMainMenuWidget_CPP::ExitButtonClicked);
}

void UMainMenuWidget_CPP::PlayButtonClicked()
{
	UGameplayStatics::OpenLevel(this, "1");
}

void UMainMenuWidget_CPP::ExitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
