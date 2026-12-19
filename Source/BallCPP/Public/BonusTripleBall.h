// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ParentBonus.h"
#include "BonusTripleBall.generated.h"

/**
 * 
 */
UCLASS()
class BALLCPP_API ABonusTripleBall : public AParentBonus
{
	GENERATED_BODY()
	
	virtual void ApplyBonus(APaddle* Paddle) override;
};
