// Fill out your copyright notice in the Description page of Project Settings.


#include "PipeObstacle.h"
#include "Gameframework/ProjectileMovementComponent.h"
#include "kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"
#include "PlayerInterface.h"
#include "GameModeInterface.h"
#include "GameFramework/GameModeBase.h"

// Sets default values
APipeObstacle::APipeObstacle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent->SetMobility(EComponentMobility::Movable);

	TopTube = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TopTube"));
	TopTube->SetupAttachment(RootComponent);
	TopTube->SetRelativeScale3D(FVector(1.3f, 1.3f, 6.0f));

	TopCap = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TopCap"));
	TopCap->SetupAttachment(TopTube);
	TopCap->SetUsingAbsoluteScale(true);
	TopCap->SetWorldScale3D(FVector(2.0f, 2.0f, 0.25f));

	BottomTube = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BottomTube"));
	BottomTube->SetupAttachment(RootComponent);
	BottomTube->SetRelativeScale3D(FVector(1.3f, 1.3f, 6.0f));

	BottomCap = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BottomCap"));
	BottomCap->SetupAttachment(BottomTube);
	BottomCap->SetUsingAbsoluteScale(true);
	BottomCap->SetWorldScale3D(FVector(2.0f, 2.0f, 0.25f));

	MovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("MovementComponent"));
	MovementComponent->ProjectileGravityScale = 0.0f;	
	MovementComponent->InitialSpeed = MoveSpeed;
	MovementComponent->MaxSpeed = MoveSpeed;
	MovementComponent->Velocity = FVector(-1.0f, 0.0f, 0.0f);
	MovementComponent->SetAutoActivate(false);

	ScoreBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("ScoreBox"));
	ScoreBoxComponent->SetupAttachment(RootComponent);
	ScoreBoxComponent->OnComponentEndOverlap.AddDynamic(this, &APipeObstacle::OnScoreBoxEndOverlap);

	TopTube->OnComponentBeginOverlap.AddDynamic(this, &APipeObstacle::OnOverlapBegin);
	BottomTube->OnComponentBeginOverlap.AddDynamic(this, &APipeObstacle::OnOverlapBegin);
}

// Called when the game starts or when spawned
void APipeObstacle::BeginPlay()
{
	Super::BeginPlay();
	SetActorTickEnabled(false);
	
	if (GetWorld()) 
	{
		AGameModeBase* GameMode = GetWorld()->GetAuthGameMode();

		if (GameMode)
		{
			GameModeInterface = Cast<IGameModeInterface>(GameMode);
		}
	}

	InitializePipe();
}

void APipeObstacle::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(OtherActor && OtherActor->Implements<UPlayerInterface>())
	{ 
		IPlayerInterface* PlayerInterface = Cast<IPlayerInterface>(OtherActor);

		if (PlayerInterface)
		{
			PlayerInterface->Die();
		}
	}		 
}

// Called every frame
void APipeObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsInView())
	{
		if (GameModeInterface)
		{
			GameModeInterface->ReuseObstacle(this);
			SetActorTickEnabled(false);//reuse obstacle
		}
		}
		

}

void APipeObstacle::InitializePipe()
{
	FVector PipeLocation = GetActorLocation();
	PipeLocation.Z = 0.0f;
	PipeLocation.Z = FMath::RandRange(MinRandomZLocation, MaxRandomZLocation);
	SetActorLocation(PipeLocation);

}

void APipeObstacle::DeactivateMovementComponent()
{
	if (MovementComponent)
	{
		MovementComponent->Deactivate();
	}
}

void APipeObstacle::ActivateMovementComponent()
{
	if (MovementComponent)
	{
		MovementComponent->Activate();
	}
}

void APipeObstacle::ChangeGapSize()
{
	FVector TopTubeLocation = TopTube->GetRelativeLocation();
	TopTubeLocation.Z = GapSize;
	TopTube->SetRelativeLocation(TopTubeLocation);
}

void APipeObstacle::OnScoreBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor->Implements<UPlayerInterface>()) {

		IPlayerInterface* PlayerInterface = Cast<IPlayerInterface>(OtherActor);

		if (PlayerInterface) {
			if(PlayerInterface->IncrementScore()) SetActorTickEnabled(true);
		}
	}

}

bool APipeObstacle::IsInView() const
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (!PlayerController) {
		
		return false;
	}

	APlayerCameraManager* CameraManager = PlayerController->PlayerCameraManager;

	if (!CameraManager) {
		
		return false;
	}

	FVector ActorLocation = GetActorLocation();
	FVector2D ScreenPosition;
	bool bIsOnScreen = UGameplayStatics::ProjectWorldToScreen(PlayerController, ActorLocation, ScreenPosition);

	if (bIsOnScreen) {

		int ScreenWidth, ScreenHeight;
		PlayerController->GetViewportSize(ScreenWidth, ScreenHeight);

		if (ScreenPosition.X >= 0 && ScreenPosition.X <= ScreenWidth && ScreenPosition.Y >= 0 && ScreenPosition.Y <= ScreenHeight) 
		{
			return true;//pipe is in view
		}
		 
		}
	        return false; //pipe is not in view

}

