#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ClimbApiLibrary2.generated.h"

UCLASS()
class CLIMBSAFLEY2_API UClimbApiLibrary2 : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "ClimbSafley")
    static void SendResult(const FString& Name, int32 Mistakes, int32 Age, const FString& Role);
};