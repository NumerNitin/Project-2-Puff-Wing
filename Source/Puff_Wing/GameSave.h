// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "GameSave.generated.h"

/**
 * 
 */
UCLASS()
class PUFF_WING_API UGameSave : public USaveGame
{
	GENERATED_BODY()

public:

	UPROPERTY(SaveGame)
	int HighScore = 0;

	void SetHighScore(int NewHighScore);
	
};
