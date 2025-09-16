// Fill out your copyright notice in the Description page of Project Settings.


#include "RotatePlate.h"

// Sets default values
ARotatePlate::ARotatePlate()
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
void ARotatePlate::BeginPlay()
{
	Super::BeginPlay();
	B_MoveDirection = true;

	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle, this, &ARotatePlate::Timer, F_StopTime, true, F_StopTime
	);
}

void ARotatePlate::Move(float DeltaTime)
{
	if(B_MoveDirection)AddActorLocalRotation(FRotator(0.f, RotationSpeed * DeltaTime, 0.f));

	UE_LOG(LogTemp, Warning, TEXT("RotationSpeed: %f"), RotationSpeed);
}

void ARotatePlate::Timer()
{
	B_MoveDirection = !B_MoveDirection;
}

// Called every frame
void ARotatePlate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Move(DeltaTime);

}

