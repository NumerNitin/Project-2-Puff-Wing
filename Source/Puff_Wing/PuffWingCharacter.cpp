// Fill out your copyright notice in the Description page of Project Settings.


#include "PuffWingCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameModeInterface.h"
#include "GamePlayWidget.h"
#include "GameFramework/GameModeBase.h"
#include "kismet/GameplayStatics.h"
#include "GameInstanceInterface.h"
#include "PlayerInterface.h"
#include "GameFramework/PlayerController.h"
#include "Blueprint/WidgetLayoutLibrary.h"

// Sets default values
APuffWingCharacter::APuffWingCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 2300.0f;
	SpringArm->SetRelativeRotation(FRotator(0.0f, -90.f, 0.0f));
	SpringArm->bDoCollisionTest = false;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	GetCharacterMovement()->GravityScale = 0.0f;

}

void APuffWingCharacter::Flap()
{
	LaunchCharacter(FVector(0.0f, 0.0f, Flapstrength), true, true);
}

void APuffWingCharacter::HandleFlapInput()
{
	if (bDead)
	{
		return;
	}

	if (!bGameStarted)
	{
		if (PlayerController &&
			!PlayerController->WasInputKeyJustPressed(EKeys::LeftMouseButton))
		{
			return;
		}

		if (GameModeInterface)
		{
			UGamePlayWidget* Widget =
				GameModeInterface->GetGamePlayWidgetReference();

			if (Widget)
			{
				bGameStarted = true;
				Widget->StartGame();
			}
		}
	}
	else
	{
		Flap();
	}
}

bool APuffWingCharacter::IncrementScore()
{
	if (!bDead) {
		Score++;

		if (IncrementPointSound)
		{
			UGameplayStatics::PlaySound2D(this, IncrementPointSound);
		}

		if (GameModeInterface)
		{
			GameModeInterface->GetGamePlayWidgetReference()->UpdateScoreText(Score);

			if (Score > HighScore)
			{
				GameModeInterface->GetGamePlayWidgetReference()->SetHighScoreText(Score);
			}
		}
		return true;
	}
	return false;
}

void APuffWingCharacter::Die()
{
	if (GetMesh())
	{
		bDead = true;

		GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		GetMesh()->SetSimulatePhysics(true);

		SetActorTickEnabled(true);

		if (GameModeInterface)
		{
			GameModeInterface->StopPipesMovement();

			UGamePlayWidget* Widget =
				GameModeInterface->GetGamePlayWidgetReference();

			if (Widget)
			{
				Widget->ShowRestartButton();

				if (PlayerController)
				{
					PlayerController->bShowMouseCursor = true;

					FInputModeGameAndUI InputMode;

					InputMode.SetWidgetToFocus(Widget->TakeWidget());

					InputMode.SetLockMouseToViewportBehavior(
						EMouseLockMode::DoNotLock
					);

					PlayerController->SetInputMode(InputMode);
				}
			}
		}

		if (Score > HighScore)
		{
			if (GameInstanceInterface)
			{
				GameInstanceInterface->SaveHighScore(Score);
			}
		}
	}
}


void APuffWingCharacter::SetGravityScale(float NewScale)
{
	GetCharacterMovement()->GravityScale = NewScale;
}


// Called when the game starts or when spawned
void APuffWingCharacter::BeginPlay()
{
	Super::BeginPlay();

	SetActorTickEnabled(false);

	SpringArm->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	if (GetWorld()) {

		AGameModeBase* GameMode = GetWorld()->GetAuthGameMode();

		if (GameMode)
		{
			GameModeInterface = Cast<IGameModeInterface>(GameMode);
		}

		if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
		{
			if (GameInstance)
			{
				GameInstanceInterface = Cast<IGameInstanceInterface>(GameInstance);

				if (GameInstanceInterface)
				{
					HighScore = GameInstanceInterface->LoadHighScore();
				}
			}
		}
	}
	
}

// Called every frame
void APuffWingCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector TargetLocation = FVector(GetMesh()->GetComponentLocation().X, SpringArm->GetComponentLocation().Y, SpringArm->GetComponentLocation().Z);

	FVector CurrentLocation = SpringArm->GetComponentLocation();

	FVector NewLocation = FMath::VInterpTo(CurrentLocation, TargetLocation, DeltaTime, InterSpeed);

	SpringArm->SetRelativeLocation(NewLocation);
}

// Called to bind functionality to input
void APuffWingCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (PlayerController)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(MainMappingContext, 0);

		}
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
		{
			EnhancedInputComponent->BindAction(FlapAction, ETriggerEvent::Started, this, &APuffWingCharacter::HandleFlapInput);
		}
	}
}

void APuffWingCharacter::PossessedBy(AController* NewController)  
{
	Super::PossessedBy(NewController);

	PlayerController = Cast<APlayerController>(NewController);
}

