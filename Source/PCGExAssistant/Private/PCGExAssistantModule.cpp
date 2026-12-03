// Copyright 2026 Timothé Lapetite and contributors


#include "PCGExAssistantModule.h"

#include "Misc/CoreDelegates.h"
#include "Misc/OutputDeviceRedirector.h"
#include "Modules/ModuleManager.h"
#include "PCGExMonolithTools.h"
#include "PCGExToolset.h"
#include "ToolsetRegistry/UToolsetRegistry.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"

#define LOCTEXT_NAMESPACE "PCGExAssistant"

DEFINE_LOG_CATEGORY_STATIC(LogPCGExAssistant, Log, All);

namespace PCGExAssistantModule
{
	// Monolith's registration door, reached by reflection so nothing links it; false when Monolith is not loaded.
	bool CallMonolith(const FString& Command)
	{
		UClass* Door = UObjectInitialized() ? FindObject<UClass>(nullptr, TEXT("/Script/MonolithCore.MonolithExternalTools")) : nullptr;
		return Door && Door->GetDefaultObject()->CallFunctionByNameWithArguments(*Command, *GLog, nullptr, /*bForceCallWithNonExec*/ true);
	}

	// The toolset goes first: the first class registered gives the namespace its description.
	bool RegisterWithMonolith()
	{
		if (!CallMonolith(TEXT("RegisterToolClass pcgex ") + UPCGExToolset::StaticClass()->GetPathName())) { return false; }
		CallMonolith(TEXT("RegisterToolClass pcgex ") + UPCGExMonolithTools::StaticClass()->GetPathName());
		return true;
	}
}

void FPCGExAssistantModule::StartupModule()
{
	// Not gated on the Toolset Registry. MonolithCore loads in this same phase, in no guaranteed order.
	if (!PCGExAssistantModule::RegisterWithMonolith())
	{
		MonolithRetryHandle = FCoreDelegates::OnAllModuleLoadingPhasesComplete.AddLambda([] { PCGExAssistantModule::RegisterWithMonolith(); });
	}

	// ToolsetRegistry is experimental and NoRedist; the .uplugin dependency
	// guarantees the module exists, but the subsystem may still be unavailable
	// (commandlets, -game, very early loading). Registering with zero valid
	// tools is also silently refused by the registry, so keep an eye on
	// LogToolsetRegistry when adding tools.
	if (!UToolsetRegistry::IsAvailable())
	{
		UE_LOG(LogPCGExAssistant, Warning, TEXT("Toolset Registry unavailable; PCGEx toolset not registered."));
		return;
	}

	UToolsetRegistry::RegisterToolsetClass(UPCGExToolset::StaticClass());
}

void FPCGExAssistantModule::ShutdownModule()
{
	FCoreDelegates::OnAllModuleLoadingPhasesComplete.Remove(MonolithRetryHandle);
	MonolithRetryHandle.Reset();
	PCGExAssistantModule::CallMonolith(TEXT("UnregisterNamespace pcgex"));

	if (UToolsetRegistry::IsAvailable())
	{
		UToolsetRegistry::UnregisterToolsetClass(UPCGExToolset::StaticClass());
	}
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FPCGExAssistantModule, PCGExAssistant)
