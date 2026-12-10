// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlayWidget.h"
#include "Components/TextBlock.h"
#include "GameModeInterface.h"
#include "GameFramework/GameModeBase.h"
#include "Components/Button.h"
#include "GameInstanceInterface.h"
#include "PlayerInterface.h"

void UGamePlayWidget::UpdateScoreText(int Score)
{
	if (ScoreText)
	{
		ScoreText->SetText(FText::AsNumber(Score));
	}
}

void UGamePlayWidget::ShowRestartButton()
{
	if (RestartButton) 
	{
		RestartButton->SetVisibility(ESlateVisibility::Visible);
	}
}

void UGamePlayWidget::SetHighScoreText(int HighScore)
{
	if (HighScoreText)
	{
		FString FormattedHighScore = FString::Printf(TEXT("High Score: %d"), HighScore);
		HighScoreText->SetText(FText::FromString(FormattedHighScore));
	}
}

void UGamePlayWidget::RestartGame()
{

	if (GameModeInterface) {
		GameModeInterface->GameRestart();
	}
}

void UGamePlayWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (StartTextAnimation)
	{
		PlayAnimation(StartTextAnimation, 0.0f, 0, EUMGSequencePlayMode::PingPong, 1.0f, false);
	}

	if(GetWorld())
	{
		if (AGameModeBase* GameMode = GetWorld()->GetAuthGameMode())
		{
			GameModeInterface = Cast<IGameModeInterface>(GameMode);
		} 

		if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
		{
			if (GameInstance)
			{
				IGameInstanceInterface* GameInstanceInterface = Cast<IGameInstanceInterface>(GameInstance);

				if (GameInstanceInterface)
				{
					int HighScore = GameInstanceInterface->LoadHighScore();
					SetHighScoreText(HighScore);
				}
			}	
		}
	}

	RestartButton->OnClicked.AddDynamic(this, &UGamePlayWidget::RestartGame);
	StartGameButton->OnClicked.AddDynamic(this, &UGamePlayWidget::StartGame);
}

void UGamePlayWidget::StartGame()
{
	if (GameModeInterface) 
	{
		StartGameButton->OnClicked.RemoveAll(this);

		if (GameModeInterface->GetPlayerInterface())
		{
			IPlayerInterface* PlayerInterface = GameModeInterface->GetPlayerInterface();

			PlayerInterface->Flap();

			StartGameButton->OnPressed.AddDynamic(PlayerInterface, &IPlayerInterface::Flap);
		}

		GameModeInterface->StartGame();
		UpdateScoreText(0);
		StopAnimation(StartTextAnimation);
		FSlateFontInfo FontInfo = ScoreText->GetFont();
		FontInfo.Size = ScoreFontSize;
		ScoreText->SetFont(FontInfo);
		
	}
}
