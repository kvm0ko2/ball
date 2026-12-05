// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Ball.generated.h"

class UArrowComponent;

USTRUCT(BlueprintType)
struct FInitParams
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "Starting speed"))
	float Speed;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "Starting scale"))
	float Scale;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "Starting power"))
	int32 Power; 
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "Max speed"))
	float MaxSpeed;

	FInitParams()
	{
		Speed = 10.0f;
		Scale = 1.0f;
		Power = 1;
		MaxSpeed = 500.0f;
	}
};

UENUM(BlueprintType)
enum class EState : uint8
{
	Idle,
	Moving,
};

UCLASS()
class BALLCPP_API ABall : public AActor
{
	GENERATED_BODY()

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UArrowComponent* Arrow = nullptr;

	int32 Power = 1;
	float Speed = 10;
	FVector Direction = FVector::ZeroVector;
	EState State = EState::Moving;
public:	
	// Sets default values for this actor's properties
	ABall();
	void OnConstruction(const FTransform& Transform);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Settings")
	FInitParams Params;

	UFUNCTION(BlueprintCallable, Category = "Ball")
	void Move(const float DeltaTime);


	void SetBallState(const EState NewState);
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
