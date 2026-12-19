// Fill out your copyright notice in the Description page of Project Settings.


#include "BonusPaddle.h"
#include "Paddle.h"

void ABonusPaddle::ApplyBonus(APaddle* Paddle)
{
	Paddle->BigPaddleBonus(Duration, BonusWeight);
	Super::ApplyBonus(Paddle);
}
