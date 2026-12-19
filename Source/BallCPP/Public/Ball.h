// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Ball.generated.h"

class UArrowComponent;
class ABall;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeadEvent, ABall*, Ball);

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
		Speed = 60;
		Scale = 0.4f;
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
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components, meta = (AllowPrivateAccess = "true"))
	UArrowComponent* Arrow = nullptr;

	

	int32 Power = 1;
	float Speed = 60;
	FVector Direction = FVector::ZeroVector;
	EState State = EState::Idle;

public:	
	// Sets default values for this actor's properties
	ABall();
	void OnConstruction(const FTransform& Transform);
	FORCEINLINE int32 GetPower() const { return Power; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void Destroyed() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Settings")
	FInitParams Params;

	UFUNCTION(BlueprintCallable, Category = "Ball")
	void Move(const float DeltaTime);

	FTimerHandle PowerTimer;
	
public:	
	virtual void Tick(float DeltaTime) override;
	void SetBallState(const EState NewState);

	UPROPERTY(BlueprintAssignable)
	FOnDeadEvent OnDeadEvent;
	
	void SlowBall(const float Value);
	void IncreasePower(const float Duration, const float Value);
	void SetDefaultPower();
	TArray<ABall*> Triple();

	void SetDirection(FVector NewDirection);
};
