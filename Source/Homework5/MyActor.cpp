// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Scene Component를 생성하고 루트로 설정
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	PrimaryActorTick.bCanEverTick = true;
	RotationSpeed = 90.0f;

	// Static Mesh를 코드에서 설정
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Resources/Props/SM_Chair.SM_Chair"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

	// Material을 코드에서 설정
	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("/Game/Resources/Materials/M_Metal_Gold.M_Metal_Gold"));
	if (MaterialAsset.Succeeded())//BasicShapeMaterial
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object);
	}

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	// 위치, 회전, 스케일 설정하기
	// (300, 200, 100) 위치로 이동
	//SetActorLocation(FVector(300.0f, 200.0f, 100.0f));
	// Yaw 방향으로 45도 회전
	//SetActorRotation(FRotator(0.0f, 45.0f, 0.0f));
	// 모든 축을 2배로 스케일
	SetActorScale3D(FVector(2.0f));

	

}

// Called every frame 
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CurrentLocation = GetActorLocation();
	CurrentRoation = GetActorRotation();
	Move();
}

void AMyActor::Move()
{
	//AddActorLocalRotation(FRotator(0.f, 15.f, 0.f));
	//SetActorLocation(NewLocation);
	AddActorLocalOffset(FVector(0.5f, 0.f, 0.f));
	//AddActorWorldOffset(FVector(0.5f, 0.f, 0.f));
}

int32 AMyActor::Step()
{
	return FMath::RandRange(0, 1);
}

float AMyActor::Distance(FVector& beforeLocation, FVector& afterLocation)
{
	return sqrt(pow(afterLocation.X - beforeLocation.X, 2) + pow(afterLocation.Y - beforeLocation.Y, 2));
}
