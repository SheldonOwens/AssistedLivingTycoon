// DeclineStateComponent.cpp

#include "Residents/DeclineStateComponent.h"
#include "Math/UnrealMathUtility.h"

UDeclineStateComponent::UDeclineStateComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDeclineStateComponent::AddOrUpdateMultiplier(FName SourceTag, float Value, bool bDecaysOverTime, float DecayPerDay)
{
	for (FDeclineMultiplier& Existing : ActiveMultipliers)
	{
		if (Existing.SourceTag == SourceTag)
		{
			Existing.Value = Value;
			Existing.bDecaysOverTime = bDecaysOverTime;
			Existing.DecayPerDay = DecayPerDay;
			RecomputeStage();
			return;
		}
	}

	FDeclineMultiplier NewMultiplier;
	NewMultiplier.SourceTag = SourceTag;
	NewMultiplier.Value = Value;
	NewMultiplier.bDecaysOverTime = bDecaysOverTime;
	NewMultiplier.DecayPerDay = DecayPerDay;
	ActiveMultipliers.Add(NewMultiplier);

	RecomputeStage();
}

void UDeclineStateComponent::RemoveMultiplier(FName SourceTag)
{
	ActiveMultipliers.RemoveAll([SourceTag](const FDeclineMultiplier& M) { return M.SourceTag == SourceTag; });
	RecomputeStage();
}

float UDeclineStateComponent::GetAccumulatedMultiplierWeight() const
{
	// Sum of (Value - 1.0) across active multipliers. A multiplier of 1.0 (no effect)
	// contributes 0 weight; multipliers above 1.0 contribute positively.
	float Weight = 0.f;
	for (const FDeclineMultiplier& M : ActiveMultipliers)
	{
		Weight += (M.Value - 1.f);
	}
	return Weight;
}

void UDeclineStateComponent::RecomputeStage()
{
	const float Weight = GetAccumulatedMultiplierWeight();

	if (Weight >= CriticalThreshold)
	{
		CurrentStage = EDeclineStage::Critical;
	}
	else if (Weight >= DecliningThreshold)
	{
		CurrentStage = EDeclineStage::Declining;
	}
	else
	{
		CurrentStage = EDeclineStage::Stable;
	}
}

float UDeclineStateComponent::GetEffectiveDailyChance() const
{
	float CombinedMultiplier = 1.f;
	for (const FDeclineMultiplier& M : ActiveMultipliers)
	{
		CombinedMultiplier *= M.Value;
	}

	return FMath::Clamp(BaseFlatChance * CombinedMultiplier, 0.f, 1.f);
}

bool UDeclineStateComponent::TickDailyDeclineCheck()
{
	// Apply decay to any multiplier flagged to improve on its own.
	for (FDeclineMultiplier& M : ActiveMultipliers)
	{
		if (M.bDecaysOverTime)
		{
			M.Value = FMath::Max(1.f, M.Value - M.DecayPerDay);
		}
	}

	// Drop multipliers that have fully decayed back to no-effect.
	ActiveMultipliers.RemoveAll([](const FDeclineMultiplier& M)
	{
		return M.bDecaysOverTime && FMath::IsNearlyEqual(M.Value, 1.f);
	});

	RecomputeStage();

	const float Chance = GetEffectiveDailyChance();
	const float Roll = FMath::FRand();

	return Roll < Chance;
}
