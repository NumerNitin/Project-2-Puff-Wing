// Fill out your copyright notice in the Description page of Project Settings.


#include "PuffWingGameMode.h"
#include "PuffWingCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "PipeObstacle.h"
#include "GamePlayWidget.h"

void APuffWingGameMode::BeginPlay()
{
	Super::BeginPlay();

	if(GamePlayWidgetClass)

	{ 
		GamePlayWidget = CreateWidget<UGamePlayWidget>(GetWorld(), GamePlayWidgetClass);

		if (GamePlayWidget)
		{
			GamePlayWidget->AddToViewport();
		}
	}
	APuffWingCharacter* PuffWingCharacter = Cast<APuffWingCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), APuffWingCharacter::StaticClass()));

	if (PuffWingCharacter) {
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

		if (PlayerController) {

			PlayerController->Possess(PuffWingCharacter);
		}
	}

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APipeObstacle::StaticClass(), PipeObstacles);
}

void APuffWingGameMode::ReuseObstacle(APipeObstacle* PipeToReuse)
{

	int Index = PipeObstacles.IndexOfByKey(PipeToReuse);

	if (Index != INDEX_NONE) {

		AActor* LastPipeActor = PipeObstacles.Last();
		APipeObstacle* LastPipe = Cast<APipeObstacle>(LastPipeActor);

		if (LastPipe) {

			FVector LastIndexLocation = LastPipe->GetActorLocation();
			FVector NewLocation = LastIndexLocation + FVector(1000.0f, 0.0f, 0.0f);
			PipeToReuse->SetActorLocation(NewLocation);
			PipeToReuse->InitializePipe();

		}

		PipeObstacles.RemoveAt(Index);
		PipeObstacles.Add(PipeToReuse);
	}
}

void APuffWingGameMode::StopPipesMovement()
{
	for (AActor* PipeActor : PipeObstacles) 
	{
		APipeObstacle* PipeObstacle = Cast<APipeObstacle>(PipeActor);
		if (PipeObstacle) 
		{
			PipeObstacle->DeactivateMovementComponent();
		}
	}
}

void APuffWingGameMode::GameRestart()
{
	RestartGame();
}
