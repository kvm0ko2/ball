#include "PlayingBoard.h"
// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayingBoard.h"
#include <Kismet/KismetMathLibrary.h>
#include "Block.h"

void APlayingBoard::SpawnBlockActors()
{
	for (UStaticMeshComponent* PreviewMeshComponent : PreviewGroup)
	{
		if (PreviewMeshComponent)
		{
			if (auto CurrentBlock = GetWorld()->SpawnActor<ABlock>(MeshToSpawn, PreviewMeshComponent->GetComponentTransform()))
			{
				const int32 Life = UKismetMathLibrary::RandomBoolWithWeight(GameDifficulty) ? 2 : 1;

				// §°§á§â§Ö§Õ§Ö§Ý§ñ§Ö§Þ, §Ò§å§Õ§Ö§ä §Ý§Ú §Ü§å§Ò §ã§à§Õ§Ö§â§Ø§Ñ§ä§î §Ò§à§ß§å§ã §ß§Ñ §à§ã§ß§à§Ó§Ö BonusChance
				const auto BonusClass = UKismetMathLibrary::RandomBoolWithWeight(BonusChance) ? GetBonusClass() : nullptr;
				CurrentBlock->Init(BlockSize, Life, BonusClass);

				CurrentBlock->AttachToComponent(Root, FAttachmentTransformRules::KeepWorldTransform);
				CurrentBlock->OnDestroyed.AddDynamic(this, &APlayingBoard::OnBlockDestroyed);
				SpawnedBlocks.Add(CurrentBlock);
			}
		}
	}
}

void APlayingBoard::CreatePreviewMeshes()
{
	if (GridSizeX > 0 && GridSizeY > 0)
	{
		const int32 BlockWidth = BlockSize.X * 100;
		const int32 BlockHeight = BlockSize.Y * 100;
		const int32 BlockDepth = BlockSize.Z * 100;

		const int32 TotalSizeX = BlockWidth * GridSizeX + SpacingX * (GridSizeX - 1);
		const int32 TotalSizeY = BlockHeight * GridSizeY + SpacingY * (GridSizeY - 1);

		const FTransform ActorTransform = GetActorTransform();
		const FVector CenterOffset = FVector((TotalSizeX - BlockWidth) / 2, (TotalSizeY - BlockHeight) / 2, 0.0f);

		if (PreviewMesh)
		{
			for (int32 x = 0; x < GridSizeX; x++)
			{
				for (int32 y = 0; y < GridSizeY; y++)
				{
					const int32 XOffset = x * (BlockWidth + SpacingX);
					const int32 YOffset = y * (BlockHeight + SpacingY);

					const FVector PreviewMeshLocation = FVector(XOffset, YOffset, 0.0f) - CenterOffset;
					const FVector WorldPreviewLocation = ActorTransform.TransformPosition(PreviewMeshLocation);

					FCollisionQueryParams CollisionParams;
					CollisionParams.AddIgnoredActor(this);

					const FVector BoxExtents = FVector(BlockWidth, BlockHeight, BlockDepth);

					const bool bIsOverlapping = GetWorld()->OverlapBlockingTestByChannel(
						WorldPreviewLocation, // §®§Ö§ã§ä§à §á§â§à§Ó§Ö§â§Ü§Ú
						ActorTransform.GetRotation(), // §£§â§Ñ§ë§Ö§ß§Ú§Ö §à§Ò§ì§Ö§Ü§ä§Ñ
						ECC_Visibility, // §¬§Ñ§ß§Ñ§Ý §á§â§à§Ó§Ö§â§Ü§Ú §ã§ä§à§Ý§Ü§ß§à§Ó§Ö§ß§Ú§Û
						FCollisionShape::MakeBox(BoxExtents), // §²§Ñ§Ù§Þ§Ö§â §à§Ò§Ý§Ñ§ã§ä§Ú §á§â§à§Ó§Ö§â§Ü§Ú
						CollisionParams
					);
					if (bIsOverlapping)
					{
						DrawDebugBox(GetWorld(), WorldPreviewLocation, BoxExtents, FColor::Red, false, 4.0f);
					}
					else
					{
						UStaticMeshComponent* PreviewMeshComponent = NewObject<UStaticMeshComponent>(this);
						PreviewMeshComponent->AttachToComponent(Root, FAttachmentTransformRules::KeepRelativeTransform);
						PreviewMeshComponent->SetStaticMesh(PreviewMesh);
						PreviewMeshComponent->SetRelativeScale3D(BlockSize);
						PreviewMeshComponent->SetRelativeLocation(PreviewMeshLocation);
						PreviewMeshComponent->RegisterComponent();
						PreviewGroup.Add(PreviewMeshComponent);
					}
				}
			}
		}
	}
}

void APlayingBoard::ClearPreviewMeshes()
{
	for (UStaticMeshComponent* PreviewComponent : PreviewGroup)
	{
		if (PreviewComponent)
		{
			PreviewComponent->DestroyComponent();
		}
	}
	PreviewGroup.Empty();
}

void APlayingBoard::OnBlockDestroyed(AActor* DestroyedBlock)
{
	SpawnedBlocks.Remove(Cast<ABlock>(DestroyedBlock));
}




TSubclassOf<AActor> APlayingBoard::GetBonusClass()
{
	if (BonusTypes.Num() == 0 || !BonusTypes[0].BonusType)
	{
		return nullptr;
	}
	int32 TotalWeight = 0;
	for (const auto Bonus : BonusTypes)
	{
		TotalWeight += Bonus.BonusChance * 100;
	}

	int32 RandomWeight = UKismetMathLibrary::RandomInteger(TotalWeight + 1);

	for (const auto Bonus : BonusTypes)
	{
		if (RandomWeight > Bonus.BonusChance * 100)
		{
			RandomWeight -= Bonus.BonusChance * 100;
		}
		else
		{
			return Bonus.BonusType;
		}
	}
	return nullptr;
}













// Sets default values
APlayingBoard::APlayingBoard()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Root"));
	SetRootComponent(Root);

}

// Called when the game starts or when spawned
void APlayingBoard::BeginPlay()
{
	Super::BeginPlay();
	
	SpawnBlockActors();
	ClearPreviewMeshes();

}

void APlayingBoard::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	ClearPreviewMeshes();
	CreatePreviewMeshes();
}





