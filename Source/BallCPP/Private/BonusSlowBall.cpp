// Fill out your copyright notice in the Description page of Project Settings.


#include "BonusSlowBall.h"
#include "Paddle.h"
void ABonusSlowBall::ApplyBonus(APaddle* Paddle)
{
	Paddle->SlowBalls(BonusWeight);

	Super::ApplyBonus(Paddle);
}
