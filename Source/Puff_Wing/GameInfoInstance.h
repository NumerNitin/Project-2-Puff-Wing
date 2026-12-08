// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameInstanceInterface.h"
#include "GameInfoInstance.generated.h"

/**
 * 
 */
UCLASS()
class PUFF_WING_API UGameInfoInstance : public UGameInstance, public IGameInstanceInterface
{
	GENERATED_BODY()
	
public:

	virtual void SaveHighScore(int NewHighScore) override;
	virtual int LoadHighScore() override;

private:

	const FString SaveSlotName = "HighScoreSlot";

};
