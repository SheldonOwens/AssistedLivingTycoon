// DevDayTickDriver.cpp
// *** DEV/TEST SCAFFOLDING — see header comment. Not production code. ***

#include "Core/DevDayTickDriver.h"
#include "Residents/Resident.h"
#include "Residents/DeclineStateComponent.h"
#include "Kismet/GameplayStatics.h"

ADevDayTickDriver::ADevDayTickDriver()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADevDayTickDriver::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(DayTimerHandle, this, &ADevDayTickDriver::AdvanceDay, SecondsPerDay, true);

	UE_LOG(LogTemp, Log, TEXT("[DevDayTickDriver] Started. %.1f real seconds = 1 in-game day."), SecondsPerDay);
}

void ADevDayTickDriver::AdvanceDay()
{
	TArray<AActor*> FoundResidents;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AResident::StaticClass(), FoundResidents);

	if (FoundResidents.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("[DevDayTickDriver] No AResident actors found in level. Place at least one to test."));
		return;
	}

	for (AActor* Actor : FoundResidents)
	{
		AResident* Resident = Cast<AResident>(Actor);
		if (!Resident || !Resident->DeclineState)
		{
			continue;
		}

		TWeakObjectPtr<AResident> WeakResident(Resident);

		if (DeadResidents.Contains(WeakResident))
		{
			continue; // Already died this run — stop rolling for this resident.
		}

		const bool bDied = Resident->DeclineState->TickDailyDeclineCheck();
		const EDeclineStage NewStage = Resident->DeclineState->GetCurrentStage();
		const float EffectiveChance = Resident->DeclineState->GetEffectiveDailyChance();

		const FString ResidentLabel = Resident->GetDisplayName().IsEmpty()
			? Resident->GetName()
			: Resident->GetDisplayName().ToString();

		if (bVerboseLogging)
		{
			UE_LOG(LogTemp, Log, TEXT("[DevDayTickDriver] %s — stage: %d, effective daily chance: %.4f"),
				*ResidentLabel, static_cast<uint8>(NewStage), EffectiveChance);
		}

		// Log on stage change, regardless of verbose setting.
		const uint8* PreviousStage = LastLoggedStage.Find(WeakResident);
		if (!PreviousStage || *PreviousStage != static_cast<uint8>(NewStage))
		{
			UE_LOG(LogTemp, Log, TEXT("[DevDayTickDriver] %s — stage changed to %d"),
				*ResidentLabel, static_cast<uint8>(NewStage));
			LastLoggedStage.Add(WeakResident, static_cast<uint8>(NewStage));
		}

		if (bDied)
		{
			UE_LOG(LogTemp, Warning, TEXT("[DevDayTickDriver] %s has DIED. (Actor not destroyed — inspect final state in editor.)"), *ResidentLabel);
			DeadResidents.Add(WeakResident);
		}
	}
}
