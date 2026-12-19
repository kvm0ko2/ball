// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Paddle.generated.h"

class UBoxComponent;
class UArrowComponent;
class ABall;
class UInputMappingContext;
class UInputAction;

UCLASS()
class BALLCPP_API APaddle : public APawn
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UBoxComponent* Root = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* StaticMesh = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* RightStaticMesh = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* LeftStaticMesh = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UArrowComponent* Arrow = nullptr;

	UPROPERTY()
	TArray<ABall*> CurrentBalls;

	UFUNCTION()
	void SpawnBall();
	UFUNCTION()
	void OnBallDead(ABall* Ball);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings | Input", meta = (AllowPrivateAccess = true))
	UInputMappingContext* MappingContext = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings | Input", meta = (AllowPrivateAccess = true))
	UInputAction* EscapeAction = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings | Input", meta = (AllowPrivateAccess = true))
	UInputAction* ShootBallAction = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings | Input", meta = (AllowPrivateAccess = true))
	UInputAction* MoveAction = nullptr;

	UFUNCTION()
	void ExitGame();
	UFUNCTION()
	void StartGame();
	UFUNCTION()
	void Move(const FInputActionValue& Value);

	UPROPERTY()
	TArray<UStaticMeshComponent*> LiveBalls;
	void SpawnBallLives();
	void UpdateBallLivesLocation();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings | Game", meta = (AllowPrivateAccess = true, ClampMin = "0"))
	int32 Lives = 3;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings | Game", meta = (AllowPrivateAccess = true))
	FVector DefaultScale = FVector(0.4f, 2.4f, 0.5f);
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings | Game", meta = (AllowPrivateAccess = true))
	TSubclassOf<ABall> BallClass = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings | Game", meta = (AllowPrivateAccess = true, ClampMin = "0", ClampMax = "5000"))
	float Speed = 2000;

	FTimerHandle ScaleBonusTimer;

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void SetDefaultPaddleScale();
public:	

	APaddle();
	void BigPaddleBonus(const float duration, const float value);
	void SlowBalls(const float Value);
	void TripleBalls();
	void AddPower(const float Duration, const float Value);
};
