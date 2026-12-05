// Fill out your copyright notice in the Description page of Project Settings.


#include "KillZone.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"

// Sets default values
AKillZone::AKillZone()
{
	PrimaryActorTick.bCanEverTick = false;
	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Root"));
	SetRootComponent(Scene);

	Arrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow"));
	Arrow->SetupAttachment(Scene);
	Arrow->SetAbsolute(false, false, true);

	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	Box->SetupAttachment(Scene);
	Box->SetBoxExtent(FVector(50.0f, 50.0f, 50.0f));


}



// Called when the game starts or when spawned
void AKillZone::BeginPlay()
{
	Super::BeginPlay();

	
}

void AKillZone::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	if (IsValid(OtherActor) && OtherActor != this)
	{
		OtherActor->Destroy();
	}
}




