// Fill out your copyright notice in the Description page of Project Settings.


#include "Ball.h"
#include "Components/ArrowComponent.h"
// Sets default values
ABall::ABall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(Mesh);

	Arrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow"));
	Arrow->SetupAttachment(Mesh);


	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMeshAsset.Succeeded())
	{
		Mesh->SetStaticMesh(SphereMeshAsset.Object);
	}
}

void ABall::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	SetActorScale3D(FVector(Params.Scale));
	Power = Params.Power;

}

// Called when the game starts or when spawned
void ABall::BeginPlay()
{
	Super::BeginPlay();

	Speed = Params.Speed;
	Direction = GetActorForwardVector().GetSafeNormal();
	
}

void ABall::Move(const float DeltaTime)
{
	FVector Offset = Direction * Speed * DeltaTime;
	FHitResult Hit;
	AddActorWorldOffset(Offset, true, &Hit);

	if (Hit.bBlockingHit)
	{
		Direction = Direction - 2 * FVector::DotProduct(Offset, Hit.Normal) * Hit.Normal;
		Direction.Z = 0.0f;
		Direction = Direction.GetSafeNormal();

		if (Speed < Params.MaxSpeed)
		{
			Speed += 50;
			Speed = FMath::Min(Speed, Params.MaxSpeed);
		}
	}
	UE_LOG(LogTemp, Error, TEXT("Ball speed: %f"), Speed);
}

void ABall::SetBallState(const EState NewState)
{
	State = NewState;
}

// Called every frame
void ABall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Move(DeltaTime);

}

