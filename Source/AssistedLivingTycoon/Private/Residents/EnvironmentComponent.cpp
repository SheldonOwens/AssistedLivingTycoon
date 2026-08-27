// EnvironmentComponent.cpp

#include "Residents/EnvironmentComponent.h"
#include "Math/UnrealMathUtility.h"

UEnvironmentComponent::UEnvironmentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UEnvironmentComponent::AdjustScore(float Delta)
{
	Score = FMath::Clamp(Score + Delta, 0.f, 1.f);
}
