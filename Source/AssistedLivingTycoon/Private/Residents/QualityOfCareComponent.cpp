// QualityOfCareComponent.cpp

#include "Residents/QualityOfCareComponent.h"
#include "Math/UnrealMathUtility.h"

UQualityOfCareComponent::UQualityOfCareComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UQualityOfCareComponent::AdjustAxis(EQualityAxis Axis, float Delta)
{
	switch (Axis)
	{
	case EQualityAxis::Medical:
		Medical = FMath::Clamp(Medical + Delta, 0.f, 1.f);
		break;
	case EQualityAxis::Dignity:
		Dignity = FMath::Clamp(Dignity + Delta, 0.f, 1.f);
		break;
	case EQualityAxis::Social:
		Social = FMath::Clamp(Social + Delta, 0.f, 1.f);
		break;
	}
}

float UQualityOfCareComponent::GetAxisValue(EQualityAxis Axis) const
{
	switch (Axis)
	{
	case EQualityAxis::Medical: return Medical;
	case EQualityAxis::Dignity: return Dignity;
	case EQualityAxis::Social:  return Social;
	default:                    return 0.f;
	}
}
