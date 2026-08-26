// MemoryComponent.h
// Persistent log of player choices affecting this Resident (GDD Section 9: "remembered
// and referenced... rather than silently folded into a score"). Growing list, not a
// single value — Events, inspection reports, and family reactions query this directly
// rather than reading a derived score.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MemoryComponent.generated.h"

/** A single remembered event tied to this Resident. */
USTRUCT(BlueprintType)
struct FResidentMemoryEntry
{
	GENERATED_BODY()

	/** In-game date the event occurred. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Memory")
	FDateTime Date;

	/** Identifies the kind of event (e.g. "HospiceEngaged_Dignified", "FamilyComplaint"), for querying/filtering. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Memory")
	FName EventTag;

	/** Human-readable summary, for UI/inspection-report/family-dialogue display. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Memory")
	FText Description;
};

/**
 * Append-only memory log for a Resident. Other systems query it (by tag, by date range,
 * or in full) rather than this component deriving any score from its own contents.
 */
UCLASS(ClassGroup = (Resident), meta = (BlueprintSpawnableComponent))
class ASSISTEDLIVINGTYCOON_API UMemoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMemoryComponent();

	UFUNCTION(BlueprintCallable, Category = "Memory")
	void AddMemory(FDateTime Date, FName EventTag, const FText& Description);

	UFUNCTION(BlueprintPure, Category = "Memory")
	const TArray<FResidentMemoryEntry>& GetAllMemories() const { return Memories; }

	UFUNCTION(BlueprintPure, Category = "Memory")
	TArray<FResidentMemoryEntry> GetMemoriesByTag(FName EventTag) const;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Memory")
	TArray<FResidentMemoryEntry> Memories;
};
