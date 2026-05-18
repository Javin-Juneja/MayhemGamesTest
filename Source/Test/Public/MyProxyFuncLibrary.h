#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MyProxyFuncLibrary.generated.h"

class UMyProxyAnimInstance;

UCLASS()
class TEST_API UMyProxyFuncLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category="Animation|Proxy")
	static float GetProxySpeed(const UMyProxyAnimInstance* AnimInstance);
};
