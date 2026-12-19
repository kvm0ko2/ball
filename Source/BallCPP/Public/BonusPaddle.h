// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ParentBonus.h"
#include "BonusPaddle.generated.h"


/**
 * 
 */
UCLASS()
class BALLCPP_API ABonusPaddle : public AParentBonus
{
	GENERATED_BODY()

	
protected:
	virtual void ApplyBonus(APaddle* Paddle) override;

};
