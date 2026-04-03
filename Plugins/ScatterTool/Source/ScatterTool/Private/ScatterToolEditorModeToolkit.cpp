#include "ScatterToolEditorModeToolkit.h"
#include "ScatterToolEditorMode.h"
#include "EditorModeManager.h"
#include "Widgets/Input/SSpinBox.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSeparator.h"
#include "Widgets/SBoxPanel.h"
#include "ClassViewerModule.h"
#include "Widgets/Input/SComboButton.h"
#include "Widgets/Views/SListView.h"

#define LOCTEXT_NAMESPACE "ScatterToolkit"

FScatterToolEditorModeToolkit::FScatterToolEditorModeToolkit()
{
}

void FScatterToolEditorModeToolkit::Init(const TSharedPtr<IToolkitHost>& InitToolkitHost)
{
    FScatterToolEditorMode* Mode = static_cast<FScatterToolEditorMode*>(
        GLevelEditorModeTools().GetActiveMode(FScatterToolEditorMode::EM_ScatterToolEditorModeId));

    if (Mode)
        BuildWidget(&Mode->Settings);
    
    FModeToolkit::Init(InitToolkitHost);
}

TSharedPtr<SWidget> FScatterToolEditorModeToolkit::GetInlineContent() const
{
    return ToolkitWidget;
}

FEdMode* FScatterToolEditorModeToolkit::GetEditorMode() const
{
    return GLevelEditorModeTools().GetActiveMode(FScatterToolEditorMode::EM_ScatterToolEditorModeId);
}

void FScatterToolEditorModeToolkit::BuildWidget(FScatterSettings* Settings)
{
    // Helper lambda for a label + widget row
    auto Row = [](const FText& Label, TSharedRef<SWidget> Content) -> TSharedRef<SWidget>
    {
        return SNew(SHorizontalBox)
            + SHorizontalBox::Slot()
            .VAlign(VAlign_Center)
            .FillWidth(0.45f)
            [
                SNew(STextBlock)
                .Text(Label)
            ]
            + SHorizontalBox::Slot()
            .FillWidth(0.55f)
            [
                Content
            ];
    };

    ToolkitWidget = SNew(SBox)
        .Padding(FMargin(12.f))
        [
            SNew(SVerticalBox)

            // --- Class Picker ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("ActorClass", "Actor class"),
                    SNew(SComboButton)
                    .OnGetMenuContent_Lambda([Settings, this]() -> TSharedRef<SWidget>
                    {
                        FClassViewerInitializationOptions Options;
                        Options.Mode = EClassViewerMode::ClassPicker;
                        Options.bIsActorsOnly = true;

                        return FModuleManager::LoadModuleChecked<FClassViewerModule>("ClassViewer")
                            .CreateClassViewer(Options, FOnClassPicked::CreateLambda([Settings, this](UClass* PickedClass)
                            {
                                Settings->ActorClass = PickedClass;
                                if (PickedClass && ClassNameText.IsValid())
                                {
                                    ClassNameText->SetText(FText::FromString(PickedClass->GetName()));
                                }
                                FSlateApplication::Get().DismissAllMenus();
                            }));
                    })
                    .ButtonContent()
                    [
                        SAssignNew(ClassNameText, STextBlock)
                        .Text_Lambda([Settings]()
                        {
                            return Settings->ActorClass
                                ? FText::FromString(Settings->ActorClass->GetName())
                                : LOCTEXT("NoneSelected", "None");
                        })
                    ])
            ]

            // --- Radius ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("Radius", "Radius"),
                    SNew(SSpinBox<float>)
                    .MinValue(10.f)
                    .MaxValue(5000.f)
                    .Value_Lambda([Settings]() { return Settings->Radius; })
                    .OnValueChanged_Lambda([Settings](float Val) { Settings->Radius = Val; }))
            ]

            // --- Count ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("Count", "Count"),
                    SNew(SSpinBox<int32>)
                    .MinValue(1)
                    .MaxValue(200)
                    .Value_Lambda([Settings]() { return Settings->Count; })
                    .OnValueChanged_Lambda([Settings](int32 Val) { Settings->Count = Val; }))
            ]

            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 8)
            [ SNew(SSeparator) ]

            // --- Scale min ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("ScaleMin", "Scale min"),
                    SNew(SSpinBox<float>)
                    .MinValue(0.01f)
                    .MaxValue(100.f)
                    .Value_Lambda([Settings]() { return Settings->ScaleRange.X; })
                    .OnValueChanged_Lambda([Settings](float Val) { Settings->ScaleRange.X = Val; }))
            ]

            // --- Scale max ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("ScaleMax", "Scale max"),
                    SNew(SSpinBox<float>)
                    .MinValue(0.01f)
                    .MaxValue(100.f)
                    .Value_Lambda([Settings]() { return Settings->ScaleRange.Y; })
                    .OnValueChanged_Lambda([Settings](float Val) { Settings->ScaleRange.Y = Val; }))
            ]

            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 8)
            [ SNew(SSeparator) ]

            // --- Yaw min ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("YawMin", "Yaw min"),
                    SNew(SSpinBox<float>)
                    .MinValue(0.f)
                    .MaxValue(360.f)
                    .Value_Lambda([Settings]() { return Settings->YawRange.X; })
                    .OnValueChanged_Lambda([Settings](float Val) { Settings->YawRange.X = Val; }))
            ]

            // --- Yaw max ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("YawMax", "Yaw max"),
                    SNew(SSpinBox<float>)
                    .MinValue(0.f)
                    .MaxValue(360.f)
                    .Value_Lambda([Settings]() { return Settings->YawRange.Y; })
                    .OnValueChanged_Lambda([Settings](float Val) { Settings->YawRange.Y = Val; }))
            ]

            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 8)
            [ SNew(SSeparator) ]

            // --- Align to normal ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("AlignNormal", "Align to normal"),
                    SNew(SCheckBox)
                    .IsChecked_Lambda([Settings]()
                    {
                        return Settings->bAlignToNormal ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
                    })
                    .OnCheckStateChanged_Lambda([Settings](ECheckBoxState State)
                    {
                        Settings->bAlignToNormal = (State == ECheckBoxState::Checked);
                    }))
            ]
            // --- Adjust floor height based on collision ---
            + SVerticalBox::Slot()
            .AutoHeight()
            .Padding(0, 4)
            [
                Row(LOCTEXT("AdjustFloorHeightBasedOnCollidingComponents", "Adjust Floor Height Based On Colliding Components"),
                    SNew(SCheckBox)
                    .IsChecked_Lambda([Settings]()
                    {
                        return Settings->bAdjustFloorHeightBasedOnCollidingComponents ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
                    })
                    .OnCheckStateChanged_Lambda([Settings](ECheckBoxState State)
                    {
                        Settings->bAdjustFloorHeightBasedOnCollidingComponents = (State == ECheckBoxState::Checked);
                    }))
            ]
        ];
}

#undef LOCTEXT_NAMESPACE