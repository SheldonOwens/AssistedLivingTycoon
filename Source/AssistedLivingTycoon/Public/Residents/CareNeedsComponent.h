// CareNeedsComponent.h
// Tracks the specific care needs that gate Intake decisions (GDD Section 6, step 1
// "Intake" and Section 8.1 "Medical"). This is the data Corporate wants filled fast
// and the player has to judge honestly against actual capacity to serve well.
//
// ECareTier is a BITFLAG set, not an ordered ladder. GDD 8.1 lists memory care,
// high-acuity, and hospice-level needs as parallel examples each requiring their
// own "specific staff certifications/equipment/upgrades" — independent capability
// investments, not points on one scale. A facility certified for HighAcuity does
// NOT automatically qualify for MemoryCare, and vice versa. Each must be certified
// separately (see GDD Section 6, step 6 "Expansion").
//
// Hospice is intentionally NOT a tier here. It's a state a resident enters when
// approaching end-of-life, tracked on UDeclineStateComponent, not a facility
// certification gating Intake. (Design call made in prior discussion; this file
// previously still listed Hospice as a tier — that was never corrected until now.)

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CareNeedsComponent.generated.h"

/**
 * Care tier certifications. Bitflags — a facility or resident requirement can
 * combine any subset. NOT ordered; HighAcuity does not imply MemoryCare or
 * AssistedStandard. A resident with no special requirement has an empty mask (0).
 */
UENUM(BlueprintType, meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class ECareTier : uint8
{
	AssistedStandard	UMETA(DisplayName = "Assisted - Standard"),
	MemoryCare		UMETA(DisplayName = "Memory Care"),
	HighAcuity		UMETA(DisplayName = "High Acuity")
};
ENUM_CLASS_FLAGS(ECareTier)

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

	/**
	 * Required care tier(s), as a bitmask. 0 = no special certification required
	 * (fully independent resident). Can combine multiple tiers if a resident's
	 * needs span more than one (e.g. memory care + high acuity simultaneously).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds", meta = (Bitmask, BitmaskEnum = "/Script/AssistedLivingTycoon.ECareTier"))
	int32 RequiredCareTierMask = 0;

	/** Mobility need, 0 (fully independent) to 1 (full assistance required). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MobilityNeed = 0.f;

	/** Memory care need, 0 to 1. Distinct from RequiredCareTierMask containing MemoryCare — this is severity within that tier. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MemoryCareNeed = 0.f;

	/** Medical intensity, 0 to 1 — how much ongoing medical attention this resident requires. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MedicalIntensity = 0.f;

	/** Social temperament tag (e.g. "Independent-Sharp", "Withdrawn") — feeds Dignity threshold, GDD 8.2. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CareNeeds")
	FName SocialTemperamentTag;

	/**
	 * Checks whether a facility's certified tier mask covers ALL tiers this resident
	 * requires (set containment, not a >= comparison — see class comment). Intake
	 * logic calls this; it does NOT decide admission by itself, the player still
	 * judges bed availability vs. actually serving the resident well.
	 */
	UFUNCTION(BlueprintPure, Category = "CareNeeds")
	bool IsCareTierSatisfiedBy(int32 FacilityCertifiedTierMask) const
	{
		return (RequiredCareTierMask & FacilityCertifiedTierMask) == RequiredCareTierMask;
	}
};
