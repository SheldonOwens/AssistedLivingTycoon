// QualityOfCareComponent.h
// Tracks the three visible Quality of Care axes (GDD Section 8): Medical, Dignity, Social.
// These are dashboard-visible bars — UI binds directly to the getters here.
// Environment (8.4) is deliberately NOT included — it's tracked but never surfaced,
// so it lives on its own UEnvironmentComponent to keep "visible vs inferred" a clean split.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "QualityOfCareComponent.generated.h"

UENUM(BlueprintType)
enum class EQualityAxis : uint8
{
	Medical,
	Dignity,
	Social
};

/**
 * Medical / Dignity / Social scores for a Resident. Visible dashboard bars (GDD 8).
 * External systems (Events, Intake, hospice engagement, etc.) call AdjustAxis —
 * this component does not read other components or drive any logic on its own.
 */
UCLASS(ClassGroup = (Resident), meta = (BlueprintSpawnableComponent))
class ASSISTEDLIVINGTYCOON_API UQualityOfCareComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UQualityOfCareComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "QualityOfCare", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Medical = 0.7f; // placeholder starting value — design to tune

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "QualityOfCare", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Dignity = 0.7f; // placeholder starting value — design to tune

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "QualityOfCare", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Social = 0.7f; // placeholder starting value — design to tune

	/** Applies Delta to the given axis, clamped to [0,1]. Single entry point so all score changes are traceable. */
	UFUNCTION(BlueprintCallable, Category = "QualityOfCare")
	void AdjustAxis(EQualityAxis Axis, float Delta);

	UFUNCTION(BlueprintPure, Category = "QualityOfCare")
	float GetAxisValue(EQualityAxis Axis) const;
};
