// CareNeedsComponent.h
// Tracks the specific care needs that gate Intake decisions (GDD Section 6, step 1
// "Intake" and Section 8.1 "Medical"). This is the data Corporate wants filled fast
// and the player has to judge honestly against actual capacity to serve well.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CareNeedsComponent.generated.h"

/** Level-of-care tiers. Gate what a facility can legally/safely admit (GDD 8.1). */
UENUM(BlueprintType)
enum class ECareTier : uint8
{
	Independent		UMETA(DisplayName = "Independent"),
	AssistedStandard	UMETA(DisplayName = "Assisted - Standard"),
	MemoryCare		UMETA(DisplayName = "Memory Care"),
	HighAcuity		UMETA(DisplayName = "High Acuity"),
	Hospice			UMETA(DisplayName = "Hospice")
};

/**
 * Care needs profile for a single Resident.
 * Attached to AResident; queried by Intake logic and Facility capability checks.
 */
UCLASS(ClassGroup = (Resident), meta = (BlueprintSpawnableComponent))
class ASSISTEDLIVINGTYCOON_API UCareNeedsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCareNeedsComponent();

	/** Required level-of-care tier. Hard gate at Intake — see GDD 8.1. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds")
	ECareTier RequiredCareTier = ECareTier::Independent;

	/** Mobility need, 0 (fully independent) to 1 (full assistance required). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MobilityNeed = 0.f;

	/** Memory care need, 0 to 1. Distinct from RequiredCareTier == MemoryCare — this is severity within that tier. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MemoryCareNeed = 0.f;

	/** Medical intensity, 0 to 1 — how much ongoing medical attention this resident requires. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MedicalIntensity = 0.f;

	/** Social temperament tag (e.g. "Independent-Sharp", "Withdrawn") — feeds Dignity threshold, GDD 8.2. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds")
	FName SocialTemperamentTag;

	/**
	 * Checks whether the given facility care tier capability can serve this resident's
	 * RequiredCareTier. Intake logic calls this — it does NOT decide admission by itself;
	 * the player still judges bed availability vs. actually serving the resident well.
	 */
	UFUNCTION(BlueprintPure, Category = "CareNeeds")
	bool IsCareTierSatisfiedBy(ECareTier FacilityMaxTier) const
	{
		return static_cast<uint8>(FacilityMaxTier) >= static_cast<uint8>(RequiredCareTier);
	}
};
