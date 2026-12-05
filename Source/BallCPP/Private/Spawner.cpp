// Fill out your copyright notice in the Description page of Project Settings.


#include "Spawner.h"
#include "Components/ArrowComponent.h"

// Sets default values
ASpawner::ASpawner()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	Arrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow"));
	Arrow->SetupAttachment(SceneRoot);
	Arrow->SetAbsolute(false, false, true);

}

// Called when the game starts or when spawned
void ASpawner::BeginPlay()
{
	Super::BeginPlay();

	SpawnActor();
	
}

void ASpawner::SpawnActor()
{
	if (ActorToSpawn)
	{
		if (const auto World = GetWorld())
		{
			World->SpawnActor<AActor>(ActorToSpawn, this->GetActorLocation(), this->GetActorRotation());
		}
	}
}

