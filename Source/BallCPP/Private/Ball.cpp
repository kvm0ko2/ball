// Fill out your copyright notice in the Description page of Project Settings.


#include "Ball.h"
#include "Components/ArrowComponent.h"
#include "Kismet/KismetMathLibrary.h"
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

void ABall::Destroyed()
{
	OnDeadEvent.Broadcast(this);

	Super::Destroyed();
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

void ABall::SlowBall(const float Value)
{
	if (Value)
	{
		Speed = FMath::Max(Params.Speed, Speed - Speed * Value);
	}
}

void ABall::IncreasePower(const float Duration, const float Value)
{
	if (!GetWorld()->GetTimerManager().IsTimerActive(PowerTimer))
	{
		Power = FMath::RoundToInt32(
			FMath::GetMappedRangeValueClamped<float>(
				TRange<float>(0.0f, 1.0f), 
				TRange<float>(1.0f, 4.0f), 
				Value));
	}
	GetWorld()->GetTimerManager().SetTimer(PowerTimer, this, &ABall::SetDefaultPower, Duration, false);
}

void ABall::SetDefaultPower()
{
	Power = Params.Power;
}

TArray<ABall*> ABall::Triple()
{
	const FRotator RRotation = FRotator(GetActorRotation().Pitch, GetActorRotation().Yaw + 45.0f, GetActorRotation().Roll);
	const FRotator LRotation = FRotator(GetActorRotation().Pitch, GetActorRotation().Yaw - 45.0f, GetActorRotation().Roll);

	const float Offset = GetActorScale3D().X;
	const FVector ROffset = FVector(Offset, Offset, 0.0f);
	const FVector LOffset = FVector(Offset, -Offset, 0.0f);

	const FTransform T(GetActorTransform());
	const FVector RightPlace = T.TransformPosition(ROffset);
	const FVector LeftPlace = T.TransformPosition(LOffset);

	ABall* Right = GetWorld()->SpawnActor<ABall>(GetClass(), RightPlace, RRotation);
	ABall* Left = GetWorld()->SpawnActor<ABall>(GetClass(), LeftPlace, LRotation);
	TArray<ABall*> Balls;
	if (Right)
	{
		Right->SetBallState(EState::Moving);
		//Right->SetDirection(RRotation);
		Balls.Add(Right);
	}
	if (Left) 
	{
		Left->SetBallState(EState::Moving);
		//Left->SetDirection(LRotation);
		Balls.Add(Left);
	}
	return Balls;
}

void ABall::SetDirection(FVector NewDirection)
{
	Direction = NewDirection;
}

// Called every frame
void ABall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (State == EState::Moving)
	{
		Move(DeltaTime);
	}
}