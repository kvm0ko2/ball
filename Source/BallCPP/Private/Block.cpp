// Fill out your copyright notice in the Description page of Project Settings.


#include "Block.h"
#include "ActorComponents/LifeComponent.h"
#include <Ball.h>

// Sets default values
ABlock::ABlock()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(Root);

	LifeComponent = CreateDefaultSubobject<ULifeComponent>(TEXT("LifeComponent"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMeshAsset.Succeeded())
	{
		Root->SetStaticMesh(CubeMeshAsset.Object);
	}
}

void ABlock::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	if (auto Ball = Cast<ABall>(Other))
	{
		if (IsValid(LifeComponent))
		{
			LifeComponent->TakeDamage(Ball->GetPower());
			if (!LifeComponent->IsBlockAlive())
			{
				if (BonusClass)
				{
					GetWorld()->SpawnActor<AActor>(BonusClass, GetActorLocation(), GetActorRotation());
				}
				Destroy();
			}
			if (LifeMaterials.IsValidIndex(LifeComponent->GetLifeCount() - 1))
			{
				Root->SetMaterial(0, LifeMaterials[LifeComponent->GetLifeCount() - 1]);
			}
			
		}
		
	}

}

// Called when the game starts or when spawned
void ABlock::BeginPlay()
{
	Super::BeginPlay();
	
	Root->SetMaterial(0, LifeMaterials[LifeComponent->GetLifeCount() - 1]);
}

void ABlock::Init(const FVector NewScale, const int32 NewLife, const TSubclassOf<AActor> Actor)
{
	SetActorScale3D(NewScale);
	LifeComponent->SetLife(NewLife);
	if (Actor)
	{
		BonusClass = Actor;
	}
}



