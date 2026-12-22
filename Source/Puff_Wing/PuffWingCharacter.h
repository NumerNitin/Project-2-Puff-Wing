// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlayerInterface.h"
#include "PuffWingCharacter.generated.h"


class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class IGameModeInterface;
class IGameInstanceInterface;

UCLASS()
class PUFF_WING_API APuffWingCharacter : public ACharacter, public IPlayerInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APuffWingCharacter();

	UFUNCTION()
	virtual void Flap() override;
	void HandleFlapInput();
	virtual bool IncrementScore() override;
	virtual void Die() override;
	virtual void SetGravityScale(float NewScale) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	UCameraComponent* Camera;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters")
	float Flapstrength = 900.0f;

	virtual void PossessedBy(AController* NewController) override;

	APlayerController* PlayerController = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* MainMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* FlapAction;

	int Score = 0;
	bool bDead = false;

	IGameModeInterface* GameModeInterface;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters")
	USoundBase* IncrementPointSound;

	float InterSpeed = 2.0f;

	IGameInstanceInterface* GameInstanceInterface;

	int HighScore;

	bool bGameStarted = false;
};


