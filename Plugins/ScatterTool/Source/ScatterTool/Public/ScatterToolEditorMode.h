#pragma once

#include "CoreMinimal.h"
#include "EdMode.h"
#include "ScatterSettings.h"

class FScatterToolEditorMode : public FEdMode
{
public:
    const static FEditorModeID EM_ScatterToolEditorModeId;

    FScatterToolEditorMode();
    virtual ~FScatterToolEditorMode();

    virtual void Initialize() override;
    virtual bool UsesToolkits() const override { return true; }

    // Viewport interaction
    virtual bool InputKey(FEditorViewportClient* ViewportClient, FViewport* Viewport, FKey Key, EInputEvent Event) override;

    virtual bool MouseMove(FEditorViewportClient* ViewportClient, FViewport* Viewport, int32 x, int32 y) override;

    // Debug draw
    virtual void Render(const FSceneView* View, FViewport* Viewport, FPrimitiveDrawInterface* PDI) override;

    virtual void Enter() override;
    virtual void Exit() override;

    FScatterSettings Settings;

private:
    void ExecuteScatter();
    FVector HitLocation;
    FVector HitNormal;
    bool bHitValid = false;
};