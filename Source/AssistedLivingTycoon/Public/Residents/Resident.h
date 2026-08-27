// Resident.h
// Core persistent entity representing an assisted living facility resident.
// See GDD Section 9 (Residents) and Section 12 (Technical Foundation) for design context.
//
// Ownership model:
//   - AResident owns core identity data directly (ID, name, traits, admission date, room ref).
//   - Time-varying / logic-bearing state lives in components (see below).
//   - Family, Facility room grid, and Save orchestration are NOT owned here — referenced only.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Resident.generated.h"

class UCareNeedsComponent;
class UQualityOfCareComponent;
class UEnvironmentComponent;
class UMemoryComponent;
class UStaffBondComponent;
class UDeclineStateComponent;
class ARoom; // Facility-owned room actor; Resident holds a reference only.

/**
 * Core persistent Resident actor. All six GDD-scoped components wired in the constructor.
 */
UCLASS()
class ASSISTEDLIVINGTYCOON_API AResident : public AActor
{
	GENERATED_BODY()

public:
	AResident();

protected:
	virtual void BeginPlay() override;

public:
	// --- Core identity (owned directly, rarely changes after admission) ---

	/** Unique, stable ID for save/load reference. Never reused or repurposed. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Identity")
	FGuid ResidentID;

	/** Generated display name (from modular name pools — see GDD 9). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Identity")
	FText DisplayName;

	/** Personality traits and backstory fragment tags, procedurally combined at generation. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Identity")
	TArray<FName> TraitTags;

	/** In-game date this resident was admitted. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Identity")
	FDateTime AdmissionDate;

	/** Reference only — Facility owns the room grid and assignment logic. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Identity")
	TObjectPtr<ARoom> AssignedRoom;

	// --- Components (time-varying state, each with its own logic) ---

	/** Mobility, memory care, medical intensity, social temperament — gates Intake decisions (GDD 6.1). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Components")
	TObjectPtr<UCareNeedsComponent> CareNeeds;

	/** Medical, Dignity, Social — visible dashboard bars (GDD 8). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Components")
	TObjectPtr<UQualityOfCareComponent> QualityOfCare;

	/** Inferred/tracked only — never exposed to dashboard (GDD 8.4). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Components")
	TObjectPtr<UEnvironmentComponent> Environment;

	/** Persistent log of player choices affecting this resident (GDD 9). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Components")
	TObjectPtr<UMemoryComponent> Memory;

	/** Trust/distrust relationships with individual staff, keyed by StaffID (GDD 10). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Components")
	TObjectPtr<UStaffBondComponent> StaffBonds;

	/** Trajectory toward end-of-life; daily flat-chance roll with persistent multipliers (GDD 9.1, 10.1). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resident|Components")
	TObjectPtr<UDeclineStateComponent> DeclineState;

	// --- Minimal accessors ---

	UFUNCTION(BlueprintPure, Category = "Resident|Identity")
	FGuid GetResidentID() const { return ResidentID; }

	UFUNCTION(BlueprintPure, Category = "Resident|Identity")
	FText GetDisplayName() const { return DisplayName; }
};
