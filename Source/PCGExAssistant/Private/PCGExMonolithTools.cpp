// Copyright 2026 Timothé Lapetite and contributors


#include "PCGExMonolithTools.h"

#include "PCGExAgentSkill.h"
#include "PCGExToolset.h"

#include "UObject/Class.h"
#include "UObject/UnrealType.h"

FString UPCGExMonolithTools::Guide()
{
	// The skill spells tools the Toolset Registry way; Monolith serves them as snake_case actions.
	FString Out =
		TEXT("HOW TO CALL\n")
		TEXT("- Every PCGExAssistant.PCGExToolset tool named below is an action of pcgex_query, spelled in snake_case ")
		TEXT("(SearchKnowledge -> search_knowledge), its params in snake_case too.\n")
		TEXT("- Tools the guide attributes to another toolset (the stock PCG toolset) are not actions of this namespace.\n");

	for (TFieldIterator<UFunction> It(UPCGExToolset::StaticClass(), EFieldIteratorFlags::ExcludeSuper); It; ++It)
	{
		if (const FString* Action = It->FindMetaData(TEXT("MonolithAction"))) { Out += FString::Printf(TEXT("- %s is %s.\n"), *It->GetName(), **Action); }
	}

	// GetDetails is the engine's public route to GeneratePrompt(Instructions), which is protected.
	return Out + TEXT("\n") + GetDefault<UPCGExAgentSkill>()->GetDetails().Instructions;
}
