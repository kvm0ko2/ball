// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlayingBoard.generated.h"

class ABlock;

USTRUCT(BlueprintType)
struct FBonusTypes
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> BonusType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "1"))
	float BonusChance = 0.2;
};

UCLASS()
class BALLCPP_API APlayingBoard : public AActor
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* Root = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Adjustment", meta = (AllowPrivateAccess = "true"))
	UStaticMesh* PreviewMesh = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Adjustment", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ABlock> MeshToSpawn;
	

	UPROPERTY()
	TArray<UStaticMeshComponent*> PreviewGroup;
	UPROPERTY()
	TArray<ABlock*> SpawnedBlocks;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Game", meta = (AllowPrivateAccess = "true"))
	FVector BlockSize = FVector(0.5f, 0.5f, 0.5f);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Game", meta = (AllowPrivateAccess = "true", ClampMin = "0"))
	int32 GridSizeX = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Game", meta = (AllowPrivateAccess = "true", ClampMin = "0"))
	int32 GridSizeY = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Game", meta = (AllowPrivateAccess = "true", ClampMin = "0"))
	int32 SpacingX = 50;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Game", meta = (AllowPrivateAccess = "true", ClampMin = "0"))
	int32 SpacingY = 50;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Game", meta = (AllowPrivateAccess = "true", ClampMin = "0", ClampMax = "1"))
	float GameDifficulty = 0.5f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Bonus", meta = (AllowPrivateAccess = "true", ClampMin = "0", ClampMax = "1"))
	float BonusChance = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings | Bonus | Bonus Types", meta = (AllowPrivateAccess = "true"))
	TArray<FBonusTypes> BonusTypes;



	void SpawnBlockActors();
	void CreatePreviewMeshes();
	void ClearPreviewMeshes();
	UFUNCTION()
	void OnBlockDestroyed(AActor* DestroyedBlock);

	TSubclassOf<AActor> GetBonusClass();


public:	
	// Sets default values for this actor's properties
	APlayingBoard();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

};
