// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorComponents/LifeComponent.h"

// Sets default values for this component's properties
ULifeComponent::ULifeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	
}


// Called when the game starts
void ULifeComponent::BeginPlay()
{
	Super::BeginPlay();

	
	
}

void ULifeComponent::SetLife(int NewLife)
{
	LifeCount = NewLife;
}

void ULifeComponent::TakeDamage(int32 Damage)
{
	LifeCount = FMath::Max(0, LifeCount - Damage);
}

bool ULifeComponent::IsBlockAlive()
{
	return LifeCount > 0;
}


