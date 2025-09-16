// Fill out your copyright notice in the Description page of Project Settings.


#include "MovePlate.h"

// Sets default values
AMovePlate::AMovePlate()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	// Static Mesh Component를 생성하고 Scene Component에 Attach
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);
}

// Called when the game starts or when spawned
void AMovePlate::BeginPlay()
{
	Super::BeginPlay();
	B_MoveDirection = true;
	
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle, this, &AMovePlate::Timer, F_StopTime, true, F_StopTime
	);
}

void AMovePlate::Move(float DeltaTime)
{
	if (B_MoveDirection)AddActorWorldOffset(FVector(0.f, MoveSpeed * DeltaTime, 0.f));
	else AddActorWorldOffset(FVector(0.f, -MoveSpeed * DeltaTime, 0.f));
}

void AMovePlate::Timer()
{
	B_MoveDirection = !B_MoveDirection;
}

// Called every frame
void AMovePlate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Move(DeltaTime);

}

