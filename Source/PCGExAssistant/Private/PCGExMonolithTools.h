// Copyright 2026 Timothé Lapetite and contributors


#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"

#include "PCGExMonolithTools.generated.h"

/**
 * Actions the PCGEx namespace needs on Monolith only, registered beside UPCGExToolset through Monolith's
 * reflection door. Kept off UPCGExToolset and never AICallable, so the Toolset Registry surface stays as it is:
 * that registry serves the skill through its own skill channel, Monolith has none.
 */
UCLASS()
class UPCGExMonolithTools : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * The PCGEx guide. Read it first, before any other action of this namespace, and again when unsure how to
	 * proceed: it carries the grounding rules, the id and placeability conventions, the graph editing and JSON
	 * authoring workflows, and the hosts, actions and per-domain guides this editor binds right now.
	 * @return The guide as plain text, opening with how the tools it names are called here.
	 */
	UFUNCTION(Category = "PCGEx|Guide")
	static FString Guide();
};
