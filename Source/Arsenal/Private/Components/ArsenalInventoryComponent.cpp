// MIT


#include "Components/ArsenalInventoryComponent.h"


// Sets default values for this component's properties
UArsenalInventoryComponent::UArsenalInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UArsenalInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UArsenalInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

// HELPER: Screen space to Grid space
FIntPoint UArsenalInventoryComponent::GetTileAtPosition(FVector2D LocalPos, float TileSize) const {
	return FIntPoint(FMath::FloorToInt(LocalPos.X / TileSize), FMath::FloorToInt(LocalPos.Y / TileSize));
}

bool UArsenalInventoryComponent::CanPlaceItemInGrid(const FArsenalInventoryItem& Item, const FArsenalInventoryGrid& TargetGrid, FIntPoint TopLeft, FGuid IgnoreItemID) {
	TArray<FArsenalIntPointWithGuid> Shape = Item.GetTransformedShape();
    
	// 1. Build an occupancy map, optionally ignoring an item (if moving it)
	TArray<bool> Occupancy;
	Occupancy.Init(false, TargetGrid.Width * TargetGrid.Height);
    
	for (auto& Pair : TargetGrid.Items) {
		if (Pair.Key == IgnoreItemID) continue;
        
		FIntPoint Anchor = TargetGrid.ItemLocations[Pair.Key];
		for (const FArsenalIntPointWithGuid& Offset : Pair.Value.GetTransformedShape()) {
			FIntPoint Cell = Anchor + Offset.Point;
			if (Cell.X >= 0 && Cell.X < TargetGrid.Width && Cell.Y >= 0 && Cell.Y < TargetGrid.Height) {
				Occupancy[Cell.Y * TargetGrid.Width + Cell.X] = true;
			}
		}
	}

	// 2. Check if item cells overlap occupied cells or bounds
	for (const FArsenalIntPointWithGuid& Offset : Shape) {
		FIntPoint TargetCell = TopLeft + Offset.Point;

		// Bounds Check
		if (TargetCell.X < 0 || TargetCell.X >= TargetGrid.Width || 
			TargetCell.Y < 0 || TargetCell.Y >= TargetGrid.Height) {
			return false;
			}

		// Occupancy Check
		if (Occupancy[TargetCell.Y * TargetGrid.Width + TargetCell.X]) {
			return false;
		}
	}

	return true;
}

// ACTION: Place the item
bool UArsenalInventoryComponent::TryPlaceItem(FArsenalInventoryItem Item, UPARAM(ref) FArsenalInventoryGrid& TargetGrid, FIntPoint TopLeft) {
	if (CanPlaceItemInGrid(Item, TargetGrid, TopLeft)) {
		// TargetGrid.Items.Add(Item.UniqueID, Item);
		// TargetGrid.ItemLocations.Add(Item.UniqueID, TopLeft);
		return true;
	}
	return false;
}
