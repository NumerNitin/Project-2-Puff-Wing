// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlayWidget.h"
#include "Components/TextBlock.h"
#include "GameModeInterface.h"
#include "GameFramework/GameModeBase.h"
#include "Components/Button.h"
#include "GameInstanceInterface.h"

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
}
