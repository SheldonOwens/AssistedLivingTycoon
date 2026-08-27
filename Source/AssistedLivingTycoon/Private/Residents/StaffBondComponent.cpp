// StaffBondComponent.cpp

#include "Residents/StaffBondComponent.h"
#include "Math/UnrealMathUtility.h"

UStaffBondComponent::UStaffBondComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UStaffBondComponent::AdjustTrust(FGuid StaffID, float Delta)
{
	for (FStaffBond& Bond : Bonds)
	{
		if (Bond.StaffID == StaffID)
		{
			Bond.TrustLevel = FMath::Clamp(Bond.TrustLevel + Delta, -1.f, 1.f);
			return;
		}
	}

	FStaffBond NewBond;
	NewBond.StaffID = StaffID;
	NewBond.TrustLevel = FMath::Clamp(Delta, -1.f, 1.f);
	Bonds.Add(NewBond);
}

float UStaffBondComponent::GetTrustLevel(FGuid StaffID) const
{
	for (const FStaffBond& Bond : Bonds)
	{
		if (Bond.StaffID == StaffID)
		{
			return Bond.TrustLevel;
		}
	}
	return 0.f; // No established bond — neutral.
}

FGuid UStaffBondComponent::GetMostTrustedStaff() const
{
	if (Bonds.Num() == 0)
	{
		return FGuid();
	}

	const FStaffBond* Best = &Bonds[0];
	for (const FStaffBond& Bond : Bonds)
	{
		if (Bond.TrustLevel > Best->TrustLevel)
		{
			Best = &Bond;
		}
	}
	return Best->StaffID;
}
