// Fill out your copyright notice in the Description page of Project Settings.


#include "GameInfoInstance.h"
#include "kismet/Gameplaystatics.h"
#include "GameSave.h"

void UGameInfoInstance::SaveHighScore(int NewHighScore)
{
	UGameSave* SaveGameInstance;

	SaveGameInstance = Cast<UGameSave>(UGameplayStatics::CreateSaveGameObject(UGameSave::StaticClass()));

	if (SaveGameInstance)
	{
		SaveGameInstance->SetHighScore(NewHighScore);
		UGameplayStatics::SaveGameToSlot(SaveGameInstance, SaveSlotName, 0);
	}
}

int UGameInfoInstance::LoadHighScore()
{
	UGameSave* SaveGameInstance;

	if (!UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
	{
		return 0; //no save game exists, return highscore = 0;
	}

	SaveGameInstance = Cast<UGameSave>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0));

	if (SaveGameInstance)
	{
		return SaveGameInstance->HighScore;
	}
	return 0;
}

