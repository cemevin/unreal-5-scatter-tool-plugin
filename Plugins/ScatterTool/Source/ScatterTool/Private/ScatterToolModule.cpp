// Copyright Epic Games, Inc. All Rights Reserved.

#include "ScatterToolModule.h"

#include "EditorModeRegistry.h"
#include "ScatterToolEditorMode.h"
#include "ScatterToolEditorModeCommands.h"

#define LOCTEXT_NAMESPACE "ScatterToolModule"

void FScatterToolModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module

	FScatterToolEditorModeCommands::Register();

	FEditorModeRegistry::Get().RegisterMode<FScatterToolEditorMode>(
	    FScatterToolEditorMode::EM_ScatterToolEditorModeId,
	    LOCTEXT("ScatterToolEditorModeName", "ScatterTool"),
	    FSlateIcon(),
	    true
	);
}

void FScatterToolModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.

	FScatterToolEditorModeCommands::Unregister();
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FScatterToolModule, ScatterTool)
