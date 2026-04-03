#pragma once

#include "CoreMinimal.h"
#include "Toolkits/BaseToolkit.h"
#include "ScatterSettings.h"

class FScatterToolEditorModeToolkit : public FModeToolkit
{
public:
    FScatterToolEditorModeToolkit();

    virtual void Init(const TSharedPtr<IToolkitHost>& InitToolkitHost) override;
    virtual FName GetToolkitFName() const override { return FName("ScatterTool"); }
    virtual FText GetBaseToolkitName() const override { return NSLOCTEXT("ScatterTool", "ToolkitName", "Scatter Tool"); }
    virtual TSharedPtr<SWidget> GetInlineContent() const override;
    virtual FEdMode* GetEditorMode() const override;

private:
    void BuildWidget(FScatterSettings* Settings);
    TSharedPtr<SWidget> ToolkitWidget;
    TSharedPtr<STextBlock> ClassNameText;
};