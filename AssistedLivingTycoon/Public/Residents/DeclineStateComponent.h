// DeclineStateComponent.h
// Tracks a Resident's one-way trajectory toward end-of-life (GDD Section 9.1) and
// staff burnout's structural mirror ("both build under pressure, both visible before
// crisis" — GDD Section 10). Two death pathways feed one daily roll:
//
//   1. Gradual/telegraphed: persistent multipliers (neglect, poor care, hard events)
//      accumulate and push the resident through visible Decline Stages before death
//      becomes likely. Player gets warning and a chance to intervene.
//   2. Random/unweighted: a flat baseline chance exists at all times, even at Stable,
//      reflecting that some deaths are just age and not a failure of care.
//
// Multipliers are persistent by default but may be marked to decay/improve over time
// (some situations get better on their own; others don't until something fixes them).

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DeclineStateComponent.generated.h"

/** Visible decline staging — mirrors staff burnout's staged-warning pattern (GDD 10.1). */
UENUM(BlueprintType)
enum class EDeclineStage : uint8
{
	Stable		UMETA(DisplayName = "Stable"),
	Declining	UMETA(DisplayName = "Declining"),
	Critical	UMETA(DisplayName = "Critical - Approaching End of Life")
};

/**
 * A single persistent risk multiplier applied to the daily death roll.
 * Sourced by other systems (low Dignity, understaffing, hard events) — this
 * component does not reach into other components to compute these itself.
 */
USTRUCT(BlueprintType)
struct FDeclineMultiplier
{
	GENERATED_BODY()

	/** Identifies the source, so the same source can be found/removed/updated later (e.g. "LowDignity"). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeclineState")
	FName SourceTag;

	/** Multiplier value applied to BaseFlatChance. 1.0 = no effect. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeclineState")
	float Value = 1.f;

	/** If true, this multiplier decays back toward 1.0 on its own (some things improve without intervention). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeclineState")
	bool bDecaysOverTime = false;

	/** Decay applied per in-game day when bDecaysOverTime is true. Ignored otherwise. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeclineState", meta = (EditCondition = "bDecaysOverTime"))
	float DecayPerDay = 0.f;
};

/**
 * Tracks decline trajectory and rolls daily death chance for a Resident.
 * Does NOT read other components directly — other systems push FDeclineMultiplier
 * entries in via AddOrUpdateMultiplier(). Keeps this component decoupled.
 */
UCLASS(ClassGroup = (Resident), meta = (BlueprintSpawnableComponent))
class ASSISTEDLIVINGTYCOON_API UDeclineStateComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDeclineStateComponent();

	// --- Tunable data (design-owned, not hardcoded) ---

	/** Flat baseline daily death chance (0 to 1), applied regardless of stage. "Sometimes it's just age." */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeclineState|Tuning", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float BaseFlatChance = 0.001f; // placeholder — design to tune

	/** Accumulated multiplier weight (sum of active (Value - 1.0)) at or above this crosses into Declining. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeclineState|Tuning")
	float DecliningThreshold = 0.5f; // placeholder — design to tune

	/** Accumulated multiplier weight at or above this crosses into Critical. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeclineState|Tuning")
	float CriticalThreshold = 1.5f; // placeholder — design to tune

	// --- Runtime state ---

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DeclineState")
	EDeclineStage CurrentStage = EDeclineStage::Stable;

	/** Player's choice to bring in a hospice team once Critical — ties to the dignified/extractive event (GDD 9.1). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DeclineState")
	bool bHospiceEngaged = false;

protected:
	UPROPERTY(VisibleAnywhere, Category = "DeclineState")
	TArray<FDeclineMultiplier> ActiveMultipliers;

public:
	/** Adds a new multiplier or updates an existing one with the same SourceTag. */
	UFUNCTION(BlueprintCallable, Category = "DeclineState")
	void AddOrUpdateMultiplier(FName SourceTag, float Value, bool bDecaysOverTime = false, float DecayPerDay = 0.f);

	/** Removes a multiplier by source (e.g. once a corrected condition no longer applies). */
	UFUNCTION(BlueprintCallable, Category = "DeclineState")
	void RemoveMultiplier(FName SourceTag);

	/** Call once per in-game day. Applies decay, recomputes stage, rolls the death check. Returns true if the resident dies this roll. */
	UFUNCTION(BlueprintCallable, Category = "DeclineState")
	bool TickDailyDeclineCheck();

	UFUNCTION(BlueprintPure, Category = "DeclineState")
	EDeclineStage GetCurrentStage() const { return CurrentStage; }

	UFUNCTION(BlueprintPure, Category = "DeclineState")
	float GetEffectiveDailyChance() const;

private:
	float GetAccumulatedMultiplierWeight() const;
	void RecomputeStage();
};
