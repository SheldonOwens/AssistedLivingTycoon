// Resident.cpp

#include "Residents/Resident.h"
#include "Residents/CareNeedsComponent.h"
#include "Residents/QualityOfCareComponent.h"
#include "Residents/EnvironmentComponent.h"
#include "Residents/MemoryComponent.h"
#include "Residents/StaffBondComponent.h"
#include "Residents/DeclineStateComponent.h"

AResident::AResident()
{
	PrimaryActorTick.bCanEverTick = false;

	ResidentID = FGuid::NewGuid();

	CareNeeds = CreateDefaultSubobject<UCareNeedsComponent>(TEXT("CareNeeds"));
	QualityOfCare = CreateDefaultSubobject<UQualityOfCareComponent>(TEXT("QualityOfCare"));
	Environment = CreateDefaultSubobject<UEnvironmentComponent>(TEXT("Environment"));
	Memory = CreateDefaultSubobject<UMemoryComponent>(TEXT("Memory"));
	StaffBonds = CreateDefaultSubobject<UStaffBondComponent>(TEXT("StaffBonds"));
	DeclineState = CreateDefaultSubobject<UDeclineStateComponent>(TEXT("DeclineState"));
}

void AResident::BeginPlay()
{
	Super::BeginPlay();
}
