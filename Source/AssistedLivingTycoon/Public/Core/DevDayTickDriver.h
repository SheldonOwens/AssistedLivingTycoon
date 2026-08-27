// DevDayTickDriver.h
//
// *** DEV/TEST SCAFFOLDING — NOT PRODUCTION CODE ***
// This exists only to make UDeclineStateComponent's daily behavior observable
// (stage transitions, decay, death rolls) before the real day-cycle/Events
// system (GDD Section 6) is built. Drop one instance into a test level, hit
// Play, place a few AResident actors nearby, watch the Output Log.
//
// Delete this once the real Events/day-cycle driver exists. It is deliberately
// NOT wired into anything else (no Intake, no Facility, no Corporate pressure) —
// it only proves the DeclineState math behaves the way we designed it to.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DevDayTickDriver.generated.h"

UCLASS()
class ASSISTEDLIVINGTYCOON_API ADevDayTickDriver : public AActor
{
	GENERATED_BODY()

public:
	ADevDayTickDriver();

protected:
	virtual void BeginPlay() override;

public:
	/** Real-world seconds representing one in-game day, for fast testing. */
	UPROPERTY(EditAnywhere, Category = "DevDayTickDriver")
	float SecondsPerDay = 2.f;

	/** If true, logs every resident's effective daily chance each tick. If false, only logs stage changes and deaths. */
	UPROPERTY(EditAnywhere, Category = "DevDayTickDriver")
	bool bVerboseLogging = false;

private:
	FTimerHandle DayTimerHandle;

	/** Tracks last-logged stage per resident so we only log on change (avoids log spam). */
	TMap<TWeakObjectPtr<class AResident>, uint8> LastLoggedStage;

	/** Residents that have already died this test run — skipped on subsequent ticks. */
	TSet<TWeakObjectPtr<class AResident>> DeadResidents;

	void AdvanceDay();
};
