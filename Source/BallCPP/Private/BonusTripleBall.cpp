// Fill out your copyright notice in the Description page of Project Settings.


#include "BonusTripleBall.h"
#include "Paddle.h"

void ABonusTripleBall::ApplyBonus(APaddle* Paddle)
{
	Paddle->TripleBalls();
	Super::ApplyBonus(Paddle);
}
