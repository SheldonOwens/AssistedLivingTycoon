// MemoryComponent.cpp

#include "Residents/MemoryComponent.h"

UMemoryComponent::UMemoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UMemoryComponent::AddMemory(FDateTime Date, FName EventTag, const FText& Description)
{
	FResidentMemoryEntry Entry;
	Entry.Date = Date;
	Entry.EventTag = EventTag;
	Entry.Description = Description;
	Memories.Add(Entry);
}

TArray<FResidentMemoryEntry> UMemoryComponent::GetMemoriesByTag(FName EventTag) const
{
	return Memories.FilterByPredicate([EventTag](const FResidentMemoryEntry& Entry)
	{
		return Entry.EventTag == EventTag;
	});
}
