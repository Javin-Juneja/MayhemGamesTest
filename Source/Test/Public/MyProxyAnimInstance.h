#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimInstanceProxy.h"
#include "MyProxyAnimInstance.generated.h"

USTRUCT()
struct FMyProxyAnimInstanceProxy : public FAnimInstanceProxy
{
	GENERATED_BODY()

public:
	FMyProxyAnimInstanceProxy() : FAnimInstanceProxy()
	{
	}

	FMyProxyAnimInstanceProxy(UAnimInstance* Instance) : FAnimInstanceProxy(Instance)
	{
	}

	float Speed = 0.0f;
	float Direction = 0.0f;
	bool bIsFalling = false;
	FVector Velocity = FVector::ZeroVector;
};

UCLASS()
class TEST_API UMyProxyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected:
	UPROPERTY(Transient)
	TObjectPtr<ACharacter> MyCharacter = nullptr;

	UPROPERTY(Transient)
	FMyProxyAnimInstanceProxy AnimProxy;

public:
	UMyProxyAnimInstance();

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	FORCEINLINE const FMyProxyAnimInstanceProxy& GetProxy() const
	{
		return GetProxyOnAnyThread<FMyProxyAnimInstanceProxy>();
	}

protected:
	virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override;
	virtual void DestroyAnimInstanceProxy(FAnimInstanceProxy* Proxy) override;
};
