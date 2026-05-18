#include "MyProxyAnimInstance.h"

#include "KismetAnimationLibrary.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UMyProxyAnimInstance::UMyProxyAnimInstance()
	: AnimProxy(this)
{
}

void UMyProxyAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	MyCharacter = Cast<ACharacter>(TryGetPawnOwner());
}

void UMyProxyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!MyCharacter)
		MyCharacter = Cast<ACharacter>(TryGetPawnOwner());

	if (!MyCharacter)
		return;

	const FVector _Velocity = MyCharacter->GetVelocity();
	const float _Speed = _Velocity.Size();

	AnimProxy.Velocity = _Velocity;
	AnimProxy.Speed = _Speed;

	const FRotator _ActorRotation = MyCharacter->GetActorRotation();
	AnimProxy.Direction = UKismetAnimationLibrary::CalculateDirection(_Velocity, _ActorRotation);

	AnimProxy.bIsFalling = MyCharacter->GetCharacterMovement()
		                       ? MyCharacter->GetCharacterMovement()->IsFalling()
		                       : false;
}

FAnimInstanceProxy* UMyProxyAnimInstance::CreateAnimInstanceProxy()
{
	return &AnimProxy;
}

void UMyProxyAnimInstance::DestroyAnimInstanceProxy(FAnimInstanceProxy* Proxy)
{
	// no-op as no heap allocation
	// Super::DestroyAnimInstanceProxy(Proxy);
}
