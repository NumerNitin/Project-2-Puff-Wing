// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameModeInterface.h"
#include "GameFramework/GameMode.h"
#include "PuffWingGameMode.generated.h"

class APipeObstacle;
class UGamePlayWidget;
class IPlayerInterface;

UCLASS()
class PUFF_WING_API APuffWingGameMode : public AGameMode, public IGameModeInterface
{
	GENERATED_BODY()
	
public:

	virtual void BeginPlay() override;

	virtual void ReuseObstacle(APipeObstacle* PipeToReuse) override;

	virtual UGamePlayWidget* GetGamePlayWidgetReference() override
	{ 
		return GamePlayWidget;
	}

	virtual void StopPipesMovement() override;

	virtual void GameRestart() override;

	virtual IPlayerInterface* GetPlayerInterface() override
	{
		return PlayerInterface;
	}

	virtual void StartGame() override;

private:

	TArray<AActor*> PipeObstacles;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UGamePlayWidget> GamePlayWidgetClass;

	UGamePlayWidget* GamePlayWidget;

	IPlayerInterface* PlayerInterface;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters")
	float GravityScale = 3.0f;
};
