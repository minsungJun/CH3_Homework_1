// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class HOMEWORK5_API AMyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyActor();

	virtual int32 Step();
	virtual float Distance(FVector& beforeLocation, FVector& afterLocation);
	FVector CurrentLocation;
	FVector zeroLocation;
	FRotator CurrentRoation;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	/// Root Scene Component, 에디터에서 볼 수만 있고 수정 불가
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Components")
	USceneComponent* SceneRoot;
	// Static Mesh, 에디터와 Blueprint에서 수정 가능
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Components")
	UStaticMeshComponent* StaticMeshComp;

	// 회전 속도, 클래스 기본값만 수정 가능
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Properties")
	float RotationSpeed;

	UFUNCTION(BlueprintCallable, Category = "Item|Actions")
	virtual void Move();
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
