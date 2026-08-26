// EnvironmentComponent.h
// Tracks the Environment axis (GDD 8.4) — real data, but deliberately never exposed
// as a dashboard bar. Signaled to the player only indirectly: mood bubbles, offhand
// dialogue, visual facility state. Keeping this as tracked-but-hidden data (rather
// than a display-time-only derivation) means it can be queried consistently by
// mood/dialogue systems without those systems re-deriving it themselves.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EnvironmentComponent.generated.h"

/**
 * Environment score for a Resident. NOT bound to any dashboard UI — only consumed
 * by mood/dialogue/visual-state systems that translate it into indirect signals.
 */
UCLASS(ClassGroup = (Resident), meta = (BlueprintSpawnableComponent))
class ASSISTEDLIVINGTYCOON_API UEnvironmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEnvironmentComponent();

	/** Not intended for direct UI binding — see class comment. Read by mood/dialogue systems only. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Environment", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Score = 0.7f; // placeholder starting value — design to tune

	UFUNCTION(BlueprintCallable, Category = "Environment")
	void AdjustScore(float Delta);

	UFUNCTION(BlueprintPure, Category = "Environment")
	float GetScore() const { return Score; }
};
