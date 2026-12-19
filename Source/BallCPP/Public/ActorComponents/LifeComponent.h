// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LifeComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BALLCPP_API ULifeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULifeComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Settings", meta = (ClampMin = "0", ClampMax = "20"))
	int32 LifeCount = 1;
public:	
	UFUNCTION(BlueprintCallable)
	FORCEINLINE int GetLifeCount() const { return LifeCount; }
	UFUNCTION(BlueprintCallable)
	void SetLife(int NewLife);
	UFUNCTION(BlueprintCallable)
	void TakeDamage(int32 Damage);
	UFUNCTION(BlueprintPure)
	bool IsBlockAlive();
};
