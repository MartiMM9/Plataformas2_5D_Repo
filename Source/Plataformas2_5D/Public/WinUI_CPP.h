// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "WinUI_CPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS2_5D_API UWinUI_CPP : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta=(BindWidget))
	UButton* NextLevelButton;
	UPROPERTY(meta=(BindWidget))
	UButton* RestartButton;
	UPROPERTY(meta=(BindWidget))
	UButton* MainMenuButton;
	UPROPERTY(meta=(BindWidget))
	UButton* ExitButton;
	UPROPERTY(meta=(BindWidget))
	UTextBlock* CollectablesText;
	
	UFUNCTION()
	void NextLevelButtonClicked();
	UFUNCTION()
	void RestartButtonClicked();
	UFUNCTION()
	void MainMenuButtonClicked();
	UFUNCTION()
	void ExitButtonClicked();
	void ShowCollectables(float _maxCollectables);
};
