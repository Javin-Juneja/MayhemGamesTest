// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "MyAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class TEST_API UMyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;


	UPROPERTY(BlueprintReadOnly, Category = "MyAnimInstance")
	float Speed = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "MyAnimInstance")
	float Direction = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "MyAnimInstance")
	bool bIsFalling = false;

	UPROPERTY(BlueprintReadOnly, Category = "MyAnimInstance")
	FVector Velocity = FVector::ZeroVector;

protected:
	UPROPERTY(Transient)
	ACharacter* MyCharacter = nullptr;

	
};
