// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GamePlayWidget.generated.h"

class UTextBlock;
class UButton;
class IGameModeInterface;

UCLASS()
class PUFF_WING_API UGamePlayWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	void UpdateScoreText(int Score);

	void ShowRestartButton();

	void SetHighScoreText(int HighScore);

	UFUNCTION()
	void StartGame();

private:

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ScoreText;

	UPROPERTY(meta = (BindWidget))
	UButton* RestartButton;

	UFUNCTION()
	void RestartGame();

	virtual void NativeConstruct() override;

	IGameModeInterface* GameModeInterface;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* HighScoreText;

	UPROPERTY(meta = (BindWidget))
	UButton* StartGameButton;


	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* StartTextAnimation;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters")
	float ScoreFontSize = 150.0f;

};
