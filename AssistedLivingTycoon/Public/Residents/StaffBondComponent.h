// StaffBondComponent.h
// Tracks this Resident's trust/distrust relationships with individual staff (GDD
// Section 10: "a resident who trusts one aide over another"). Keyed by FGuid StaffID
// rather than a direct AStaff object reference, since AStaff does not exist yet —
// once it does, staff-side bond lookup should use the same ID-keyed pattern so both
// sides stay consistent without a hard circular dependency between the two classes.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaffBondComponent.generated.h"

USTRUCT(BlueprintType)
struct FStaffBond
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StaffBond")
	FGuid StaffID;

	/** Trust level, -1 (distrust) to 1 (strong trust). 0 = neutral/unestablished. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StaffBond", meta = (ClampMin = "-1.0", ClampMax = "1.0"))
	float TrustLevel = 0.f;
};

/**
 * Per-Resident staff bond tracker, keyed by StaffID. Events and Operations logic
 * (e.g. "should I restrict her mobility" — GDD 10) query this to find who a
 * resident trusts before attributing weight to a given staffer's judgment call.
 */
UCLASS(ClassGroup = (Resident), meta = (BlueprintSpawnableComponent))
class ASSISTEDLIVINGTYCOON_API UStaffBondComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStaffBondComponent();

	/** Adjusts trust with the given staffer, creating a neutral bond first if none exists. Clamped to [-1,1]. */
	UFUNCTION(BlueprintCallable, Category = "StaffBond")
	void AdjustTrust(FGuid StaffID, float Delta);

	UFUNCTION(BlueprintPure, Category = "StaffBond")
	float GetTrustLevel(FGuid StaffID) const;

	/** Returns the StaffID with the highest trust level, or an invalid FGuid if no bonds exist. */
	UFUNCTION(BlueprintPure, Category = "StaffBond")
	FGuid GetMostTrustedStaff() const;

protected:
	UPROPERTY(VisibleAnywhere, Category = "StaffBond")
	TArray<FStaffBond> Bonds;
};
