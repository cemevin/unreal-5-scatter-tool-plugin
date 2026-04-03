#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"

struct FScatterSettings
{
    TSubclassOf<AActor> ActorClass = nullptr;
    float Radius = 200.f;
    int32 Count = 10;
    FVector2D ScaleRange = FVector2D(0.8f, 1.2f);
    FVector2D YawRange = FVector2D(0.f, 360.f);
    bool bAlignToNormal = false;
    bool bAdjustFloorHeightBasedOnCollidingComponents = false;
};