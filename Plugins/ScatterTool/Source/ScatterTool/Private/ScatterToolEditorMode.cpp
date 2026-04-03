#include "ScatterToolEditorMode.h"
#include "EditorViewportClient.h"
#include "DrawDebugHelpers.h"
#include "EditorModeManager.h"
#include "ScatterToolEditorModeToolkit.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Toolkits/ToolkitManager.h"

const FEditorModeID FScatterToolEditorMode::EM_ScatterToolEditorModeId = TEXT("EM_ScatterToolEditorMode");

FScatterToolEditorMode::FScatterToolEditorMode()
{
    HitLocation = FVector::ZeroVector;
    HitNormal = FVector::UpVector;
}

FScatterToolEditorMode::~FScatterToolEditorMode()
{
}

void FScatterToolEditorMode::Initialize()
{
}

bool FScatterToolEditorMode::InputKey(FEditorViewportClient* ViewportClient, FViewport* Viewport, FKey Key, EInputEvent Event)
{
    if (Key == EKeys::LeftMouseButton && Event == IE_Pressed && bHitValid)
    {
        ExecuteScatter();
        return true;
    }
    return FEdMode::InputKey(ViewportClient, Viewport, Key, Event);
}

bool FScatterToolEditorMode::MouseMove(FEditorViewportClient* ViewportClient, FViewport* Viewport, int32 x, int32 y)
{
    // Line trace from cursor into world
    FSceneViewFamilyContext ViewFamily(FSceneViewFamily::ConstructionValues(
        ViewportClient->Viewport,
        ViewportClient->GetScene(),
        ViewportClient->EngineShowFlags));

    FSceneView* SceneView = ViewportClient->CalcSceneView(&ViewFamily);

    FVector RayOrigin, RayDirection;
    SceneView->DeprojectFVector2D(FVector2D(x, y), RayOrigin, RayDirection);

    FHitResult Hit;
    FVector TraceEnd = RayOrigin + RayDirection * 100000.f;

    FCollisionQueryParams Params;
    Params.bTraceComplex = false;

    bHitValid = ViewportClient->GetWorld()->LineTraceSingleByChannel( Hit, RayOrigin, TraceEnd, ECC_WorldStatic, Params);

    if (bHitValid)
    {
        HitLocation = Hit.Location;
        HitNormal = Hit.Normal;
    }

    return FEdMode::MouseMove(ViewportClient, Viewport, x, y);
}

void FScatterToolEditorMode::Render(const FSceneView* View, FViewport* Viewport, FPrimitiveDrawInterface* PDI)
{
    if (bHitValid)
    {
        // Draw radius sphere
        DrawWireSphere(PDI, HitLocation, FLinearColor(0.2f, 0.9f, 0.4f, 1.f),
            Settings.Radius, 32, SDPG_Foreground);

        // Draw normal tick so align-to-normal is visually obvious
        PDI->DrawLine(HitLocation, HitLocation + HitNormal * 40.f,
            FLinearColor(0.4f, 0.6f, 1.f, 1.f), SDPG_Foreground);
    }

    FEdMode::Render(View, Viewport, PDI);
}

void FScatterToolEditorMode::Enter()
{
    FEdMode::Enter();

    if (!Toolkit.IsValid())
    {
        Toolkit = MakeShareable(new FScatterToolEditorModeToolkit);
        Toolkit->Init(Owner->GetToolkitHost());
    }
}

void FScatterToolEditorMode::Exit()
{
    if (Toolkit.IsValid())
    {
        FToolkitManager::Get().CloseToolkit(Toolkit.ToSharedRef());
        Toolkit.Reset();
    }

    FEdMode::Exit();
}

void FScatterToolEditorMode::ExecuteScatter()
{
    UWorld* World = GetWorld();
    if (!World || !Settings.ActorClass) return;

    const FScopedTransaction Transaction(NSLOCTEXT("ScatterTool", "ScatterActors", "Scatter Actors"));

    for (int32 i = 0; i < Settings.Count; i++)
    {
        // Random point in circle (rejection sampling)
        FVector2D Offset;
        do
        {
            Offset = FVector2D(
                FMath::FRandRange(-Settings.Radius, Settings.Radius),
                FMath::FRandRange(-Settings.Radius, Settings.Radius));
        }
        while (Offset.SizeSquared() > Settings.Radius * Settings.Radius);

        // Build candidate position
        FVector CandidatePos = HitLocation + FVector(Offset.X, Offset.Y, 100.f);

        // Trace down to find surface
        FHitResult Hit;
        FCollisionQueryParams Params;
        Params.bTraceComplex = false;

        bool bHit = World->LineTraceSingleByChannel(
            Hit, CandidatePos, CandidatePos - FVector(0, 0, 500.f),
            ECC_WorldStatic, Params);

        if (!bHit) continue;

        // Build transform
        float Yaw = FMath::FRandRange(Settings.YawRange.X, Settings.YawRange.Y);
        float Scale = FMath::FRandRange(Settings.ScaleRange.X, Settings.ScaleRange.Y);

        FRotator Rotation;
        if (Settings.bAlignToNormal)
        {
            Rotation = FRotationMatrix::MakeFromZ(Hit.Normal).Rotator();
            FQuat NormalQuat = FQuat(Hit.Normal, FMath::DegreesToRadians(Yaw));
            Rotation = (NormalQuat * Rotation.Quaternion()).Rotator();
        }
        else
        {
            Rotation = FRotator(0.f, Yaw, 0.f);
        }

        FTransform SpawnTransform(Rotation, Hit.Location, FVector(Scale));
        AActor* Actor = World->SpawnActor<AActor>(Settings.ActorClass, SpawnTransform);
        if (Actor)
        {
            Actor->SetActorLocation(Hit.Location);
            FVector Origin, Extent;
            Actor->GetActorBounds(Settings.bAdjustFloorHeightBasedOnCollidingComponents, Origin, Extent);

            // Bottom of bounds relative to actor pivot
            float BottomOffset = Origin.Z - Extent.Z - Actor->GetActorLocation().Z;

            // Raise from the floor
            float CosAngle = FVector::DotProduct(Hit.Normal, FVector::UpVector);
            BottomOffset *= CosAngle;
            Actor->AddActorWorldOffset(FVector(0.f, 0.f, -BottomOffset));

            Params.AddIgnoredActor(Actor);
            bHit = World->LineTraceSingleByChannel(
                Hit, Actor->GetActorLocation(), Actor->GetActorLocation() - FVector::UpVector*0.1f,
                ECC_WorldStatic, Params);

            if (bHit)
            {
                CosAngle = FVector::DotProduct(Hit.Normal, FVector::UpVector);
                BottomOffset *= CosAngle;
                Actor->AddActorWorldOffset(FVector(0.f, 0.f, -BottomOffset));
            }

            Actor->Modify();
        }
    }
}
