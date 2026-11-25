// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "MainMenuWidget_CPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS2_5D_API UMainMenuWidget_CPP : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeConstruct() override;
	
public:
	UPROPERTY(meta=(BindWidget))
	UButton* PlayButton;
	UPROPERTY(meta=(BindWidget))
	UButton* ExitButton;
	
	UFUNCTION()
	void PlayButtonClicked();
	UFUNCTION()
	void ExitButtonClicked();
};
