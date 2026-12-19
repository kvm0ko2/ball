// Fill out your copyright notice in the Description page of Project Settings.


#include "Paddle.h"
#include "Components/ArrowComponent.h"
#include "/Unreal Projects/5.4/BallCPP/Source/BallCPP/Public/Ball.h"
#include <EnhancedInputSubsystems.h>
#include <EnhancedInputComponent.h>
#include <Kismet/GameplayStatics.h>
#include <Components/BoxComponent.h>


// Sets default values
APaddle::APaddle()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<UBoxComponent>(TEXT("Root"));
	Root->SetBoxExtent(FVector(25.0f, 50.0f, 25.0f));
	Root->SetCollisionResponseToAllChannels(ECR_Block);
	SetRootComponent(Root);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Center Mesh"));
	StaticMesh->SetupAttachment(Root);

	RightStaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Right Mesh"));
	RightStaticMesh->SetupAttachment(StaticMesh);
	RightStaticMesh->AddRelativeLocation(FVector(0.0f, -50.0f, 0.0f));
	RightStaticMesh->SetAbsolute(false, false, true);
	
	LeftStaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Left Mesh"));
	LeftStaticMesh->SetupAttachment(StaticMesh);
	LeftStaticMesh->AddRelativeLocation(FVector(0.0f, 50.0f, 0.0f));
	LeftStaticMesh->SetAbsolute(false, false, true);
	
	Arrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow"));
	Arrow->AddRelativeLocation(FVector(110.0f, 0.0f, 0.0f));
	RightStaticMesh->SetAbsolute(false, false, true);
	Arrow->SetupAttachment(Root);
}

void APaddle::BigPaddleBonus(const float duration, const float value)
{
	if (duration && value)
	{
		if (!GetWorld()->GetTimerManager().IsTimerActive(ScaleBonusTimer))
		{
			SetActorScale3D(FVector(DefaultScale.X, DefaultScale.Y + DefaultScale.Y * value, DefaultScale.Z));
		}
		GetWorld()->GetTimerManager().SetTimer(ScaleBonusTimer, this, &APaddle::SetDefaultPaddleScale, duration, false);

	}
}

void APaddle::SlowBalls(const float Value)
{
	for (auto Ball : CurrentBalls)
	{
		if (IsValid(Ball))
		{
			Ball->SlowBall(Value);
		}
	}
}

void APaddle::TripleBalls()
{
	TArray<ABall*> Temp;
	for (auto Ball : CurrentBalls)
	{
		if (IsValid(Ball))
		{
			Temp.Append(Ball->Triple());
		}
	}

	for (auto Ball : Temp)
	{
		Ball->OnDeadEvent.AddDynamic(this, &APaddle::OnBallDead);
	}

	CurrentBalls.Append(Temp);
	
}

void APaddle::AddPower(const float Duration, const float Value)
{
	for (auto Ball : CurrentBalls)
	{
		if (IsValid(Ball))
		{
			Ball->IncreasePower(Duration, Value);
		}
	}
}

void APaddle::SpawnBall()
{
	if (CurrentBalls.Num() == 0 && Lives > 0)
	{
		CurrentBalls.Add(GetWorld()->SpawnActor<ABall>(BallClass, Arrow->GetComponentLocation(), Arrow->GetComponentRotation()));
		if (CurrentBalls[0])
		{
			CurrentBalls[0]->SetOwner(this);
			CurrentBalls[0]->SetBallState(EState::Idle);
			CurrentBalls[0]->OnDeadEvent.AddDynamic(this, &APaddle::OnBallDead);
			CurrentBalls[0]->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
		}
	}
}

void APaddle::OnBallDead(ABall* Ball)
{
	if (Ball)
	{
		CurrentBalls.Remove(Ball);
	}
	if (CurrentBalls.Num() == 0)
	{
		Lives = FMath::Max(0, Lives - 1);

		if (Lives)
		{
			SpawnBall();
			LiveBalls[Lives - 1]->DestroyComponent();
			LiveBalls.RemoveAt(Lives - 1);
			UpdateBallLivesLocation();
		}
	}
}





void APaddle::ExitGame()
{
	UGameplayStatics::OpenLevel(GetWorld(), "Menu", true);
}


void APaddle::StartGame()
{
	if (CurrentBalls[0])
	{
		CurrentBalls[0]->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		CurrentBalls[0]->SetBallState(EState::Moving);
	}
}

void APaddle::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();

	if (IsValid(Controller) && Controller)
	{
		const float Offset = Axis.X * Speed * UGameplayStatics::GetWorldDeltaSeconds(GetWorld());
		AddActorWorldOffset(FVector(0, Offset, 0), true);
	}
}




void APaddle::SpawnBallLives()
{
	UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	UMaterialInterface* Material = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

	if (!Mesh || !Material)
	{
		return;
	}

	for (int8 i = 0; i < Lives - 1; i++)
	{
		auto StaticMeshComponent = NewObject<UStaticMeshComponent>(this, *FString::Printf(TEXT("Lives %d"), i + 1));
		if (StaticMeshComponent)
		{
			StaticMeshComponent->SetStaticMesh(Mesh);
			StaticMeshComponent->SetMaterial(0, Material);
			StaticMeshComponent->SetAbsolute(false, false, true);
			StaticMeshComponent->AttachToComponent(Root, FAttachmentTransformRules::KeepWorldTransform);
			StaticMeshComponent->SetWorldScale3D(FVector(0.3f));
			StaticMeshComponent->RegisterComponent();

			LiveBalls.Add(StaticMeshComponent);
		}
	}
	UpdateBallLivesLocation();
}



void APaddle::UpdateBallLivesLocation()
{ 
	constexpr float BallSpace = 30.0f;

	const int8 BallNum = LiveBalls.Num();
	
	const float TotalWidth = (BallNum - 1) * BallSpace;
	const float StartOffset = -TotalWidth / 2;

	for (int32 i = 0; i < BallNum; i++)
	{
		const float Offset = StartOffset + (TotalWidth * i) / BallNum;

		if (IsValid(LiveBalls[i]))
		{
			LiveBalls[i]->SetRelativeLocation(FVector(-100, Offset, 0));
		}
	}
}



// Called when the game starts or when spawned
void APaddle::BeginPlay()
{
	Super::BeginPlay();
	
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		const auto Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (Subsystem)
		{
			Subsystem->AddMappingContext(MappingContext, 0);
		}
	}

	SpawnBall();
	SpawnBallLives();
}

void APaddle::OnConstruction(const FTransform& Transform)
{
	SetActorScale3D(DefaultScale);
	Root->SetBoxExtent(FVector(25.0f, 50.0f + 20.0f / DefaultScale.Y, 25.0f));
	const FVector TempScale = FVector(GetActorScale().X, GetActorScale().X, GetActorScale().Z);
	LeftStaticMesh->SetWorldScale3D(TempScale);
	RightStaticMesh->SetWorldScale3D(TempScale);
}


// Called to bind functionality to input
void APaddle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	const auto EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(EscapeAction, ETriggerEvent::Started, this, &APaddle::ExitGame);
		EnhancedInputComponent->BindAction(ShootBallAction, ETriggerEvent::Started, this, &APaddle::StartGame);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APaddle::Move);
	}
}

void APaddle::SetDefaultPaddleScale()
{
	SetActorScale3D(DefaultScale);
}

