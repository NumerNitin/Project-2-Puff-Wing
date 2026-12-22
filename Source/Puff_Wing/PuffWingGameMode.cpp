// Fill out your copyright notice in the Description page of Project Settings.


#include "PuffWingGameMode.h"
#include "PuffWingCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "PipeObstacle.h"
#include "GamePlayWidget.h"
#include "PlayerInterface.h"
#include "GameFramework/PlayerController.h"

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

	if (PuffWingCharacter) 
	{
		PlayerInterface = Cast<IPlayerInterface>(PuffWingCharacter);

		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

		if (PlayerController) {

			PlayerController->Possess(PuffWingCharacter);

			PlayerController->bShowMouseCursor = false;

			FInputModeGameOnly InputMode;
			PlayerController->SetInputMode(InputMode);

			int ViewPortSizeX, ViewPortSizeY;

			PlayerController->GetViewportSize(ViewPortSizeX, ViewPortSizeY);

			FVector2D ScreenMiddle = FVector2D(ViewPortSizeX / 2, ViewPortSizeY / 2);

			FVector WorldLocation;
			FVector WorldDirection;

			PlayerController->DeprojectScreenPositionToWorld(ScreenMiddle.X, ScreenMiddle.Y, WorldLocation, WorldDirection);

			FVector CurrentLocation = PuffWingCharacter->GetActorLocation();
			FVector NewLocation = FVector(CurrentLocation.X, CurrentLocation.Y, WorldLocation.Z);
			PuffWingCharacter->SetActorLocation(NewLocation);
		}
	}

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APipeObstacle::StaticClass(), PipeObstacles);

	PipeObstacles.Sort(
		[](const AActor& A, const AActor& B)
		{
			return A.GetActorLocation().X <
				B.GetActorLocation().X;
		}
	);

	if (!PipeObstacles.IsEmpty()) 
	{
		FVector CurrentLocation = PipeObstacles[0]->GetActorLocation();
		PipeObstacles[0]->SetActorLocation(FVector(CurrentLocation.X, CurrentLocation.Y, 100.0f));
	}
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

void APuffWingGameMode::StartGame()
{
	for (AActor* PipeActor : PipeObstacles) 
	{
		APipeObstacle* PipeObstacle = Cast<APipeObstacle>(PipeActor);

		if (PipeObstacle)
		{
			PipeObstacle->ActivateMovementComponent();
		}
	}

	if (PlayerInterface)
	{
		PlayerInterface->SetGravityScale(GravityScale);
	}
}
