// Fill out your copyright notice in the Description page of Project Settings.


#include "ParentBonus.h"
#include "Paddle.h"

// Sets default values
AParentBonus::AParentBonus()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	SetRootComponent(StaticMesh);

	StaticMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	StaticMesh->SetCollisionObjectType(ECC_WorldDynamic);
	StaticMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

	if (Mesh.Succeeded())
	{
		StaticMesh->SetStaticMesh(Mesh.Object);
	}
}

void AParentBonus::ApplyBonus(APaddle* Paddle)
{
	Destroy();
}


// Called when the game starts or when spawned
void AParentBonus::BeginPlay()
{
	Super::BeginPlay();

	Direction = Direction.GetSafeNormal();
	
}

void AParentBonus::NotifyActorBeginOverlap(AActor* OtherActor)
{
	if (auto Paddle = Cast<APaddle>(OtherActor))
	{
		if (IsValid(Paddle))
		{
			ApplyBonus(Paddle);
		}
	}
}

// Called every frame
void AParentBonus::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector Offset = Direction * DeltaTime * Speed;

	AddActorWorldOffset(Offset, true);
}

