// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PipeObstacle.generated.h"


class UProjectileMovementComponent;
class UBoxComponent;
class IGameModeInterface;

UCLASS()
class PUFF_WING_API APipeObstacle : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APipeObstacle();

	UFUNCTION(CallInEditor, Category = "Parameters")
	void InitializePipe();

	void DeactivateMovementComponent();

	void ActivateMovementComponent();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* TopCap;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* TopTube;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* BottomCap;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* BottomTube;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UProjectileMovementComponent* MovementComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters")
	float MoveSpeed = 500.0f;

	UFUNCTION(CallInEditor, Category = "Parameters")
	void ChangeGapSize();

	UPROPERTY(EditDefaultsOnly, Category = "Parameters")
	float MinRandomZLocation = -350.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters")
	float MaxRandomZLocation = 750.0f;

	UPROPERTY(EditAnywhere, Category = "Parameters")
	float GapSize = 350.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters")
	UBoxComponent* ScoreBoxComponent;

	IGameModeInterface* GameModeInterface = nullptr;

	UFUNCTION()
	void OnScoreBoxEndOverlap(class UPrimitiveComponent* OverlappedComponent, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	bool IsInView() const;

};
