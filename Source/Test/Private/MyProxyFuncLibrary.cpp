#include "MyProxyFuncLibrary.h"

#include "MyProxyAnimInstance.h"

float UMyProxyFuncLibrary::GetProxySpeed(const UMyProxyAnimInstance* AnimInstance)
{
	const FMyProxyAnimInstanceProxy& Proxy = AnimInstance->GetProxy();
	return Proxy.Speed;
}
