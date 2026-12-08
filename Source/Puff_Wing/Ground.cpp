// Fill out your copyright notice in the Description page of Project Settings.


#include "Ground.h"
#include "PlayerInterface.h"

// Sets default values
AGround::AGround()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	GroundMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ground"));
	GroundMesh->SetRelativeScale3D(FVector(5.0f));
	GroundMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GroundMesh->SetCollisionProfileName("BlockAll");

	GroundMesh->OnComponentHit.AddDynamic(this, &AGround::OnHitEvent);
}

// Called when the game starts or when spawned
void AGround::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGround::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGround::OnHitEvent(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor && OtherActor->Implements<UPlayerInterface>())
	{
		IPlayerInterface* PlayerInterface = Cast<IPlayerInterface>(OtherActor);

		if (PlayerInterface)
		{
			PlayerInterface->Die();
		}
	}
}

