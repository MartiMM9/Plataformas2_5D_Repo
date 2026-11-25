// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "UI_CPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS2_5D_API UUI_CPP : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UProgressBar* LifeBar;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Collectable_Text;
	
	void UpdateLifeBar();
	void UpdateCollectableText();
};
