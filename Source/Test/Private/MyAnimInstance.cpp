// Fill out your copyright notice in the Description page of Project Settings.


#include "MyAnimInstance.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UMyAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	MyCharacter = Cast<ACharacter>(TryGetPawnOwner());
}

void UMyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	ACharacter* _Char = MyCharacter;
	if (!_Char)
	{
		_Char = Cast<ACharacter>(TryGetPawnOwner());
		MyCharacter = _Char;
	}

	if (!_Char)
	{
		Speed = 0.0f;
		Direction = 0.0f;
		bIsFalling = false;
		Velocity = FVector::ZeroVector;
		return;
	}

	const FVector _Velocity = _Char->GetVelocity();
	const float _Speed = _Velocity.Size();
	
	Velocity = _Velocity;
	Speed = _Speed;

	const FRotator ActorRotation = MyCharacter->GetActorRotation();
	Direction = UKismetAnimationLibrary::CalculateDirection(Velocity, ActorRotation);

	bIsFalling = _Char->GetCharacterMovement() ? _Char->GetCharacterMovement()->IsFalling() : false;
}
