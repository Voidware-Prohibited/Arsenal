// MIT

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "ArsenalStructs.generated.h"

// FIntPoint with added FGuid field to indicate occupied cells
USTRUCT(BlueprintType)
struct FArsenalIntPointWithGuid
{
	GENERATED_BODY()

	// The FIntPoint component
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Points")
	FIntPoint Point {0,0};

	// The GUID component
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Points")
	FGuid Guid {FGuid()};
};

// Defines the Shape of a Compartment or Item
USTRUCT(BlueprintType)
struct FArsenalInventoryShape {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Width {1};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Height {1};

	// Relative coordinates: (0,0) is top-left, (1,0) is one right, etc.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FArsenalIntPointWithGuid> Cells;

	// Function to calculate the total size (Bounding Box) of the cells
	FIntPoint GetBoundingBox() const
	{
		if (Cells.Num() == 0)
		{
			return FIntPoint(0, 0);
		}

		int32 MinX = Cells[0].Point.X;
		int32 MaxX = Cells[0].Point.X;
		int32 MinY = Cells[0].Point.Y;
		int32 MaxY = Cells[0].Point.Y;

		for (const FArsenalIntPointWithGuid& Cell : Cells)
		{
			if (Cell.Point.X < MinX) MinX = Cell.Point.X;
			if (Cell.Point.X > MaxX) MaxX = Cell.Point.X;
			if (Cell.Point.Y < MinY) MinY = Cell.Point.Y;
			if (Cell.Point.Y > MaxY) MaxY = Cell.Point.Y;
		}

		// Return width and height as a FIntPoint
		return FIntPoint(MaxX - MinX + 1, MaxY - MinY + 1);
	}
};

// Inventory Compartment
USTRUCT(BlueprintType)
struct FArsenalInventoryCompartment {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTagContainer AllowedItemTypes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float WeightCapacity {0.0f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FIntPoint Coordinates  {0, 0};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int ColSpan {0};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int RowSpan {0};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FArsenalInventoryShape Shape;
};

USTRUCT(BlueprintType)
struct FArsenalInventoryCompartments {
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTagContainer AllowedItemTypes;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FArsenalInventoryCompartment> Compartments;
};

USTRUCT(BlueprintType)
struct FArsenalEquipmentSlot {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTagContainer AllowedTypes; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid EquipmentUID;
};

USTRUCT(BlueprintType)
struct FArsenalItemDisplay {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag InventoryDisplayMode {FGameplayTag::EmptyTag};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<USkeletalMesh> SkeletalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UStaticMesh> StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UTexture2D> InventoryImage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag InventoryImageMirroringPolicy {FGameplayTag::EmptyTag};
};

USTRUCT(BlueprintType)
struct FArsenalEquipment {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid UID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTagContainer Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<USkeletalMesh> SkeletalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UStaticMesh> StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag InventoryDisplayMode {FGameplayTag::EmptyTag};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UTexture2D> InventoryImage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag InventoryImageMirroringPolicy {FGameplayTag::EmptyTag};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentWeight {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxWeight {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentArmor {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxArmor {0.0f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentHealth {0.0f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth {0.0f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FArsenalInventoryCompartments Inventory;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> AllowedRotations;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Rotation {0};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeHorizontallyFlipped {false};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeVerticallyFlipped {false};
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHorizontallyFlipped {false};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bVerticallyFlipped {false};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FArsenalEquipmentSlot> Attachments;

	TArray<FArsenalIntPointWithGuid> GetTransformedShape(bool bNormalize = false) const
	{
		for (FArsenalInventoryCompartment Compartment : Inventory.Compartments)
		{
			TArray<FArsenalIntPointWithGuid> TransformedCells;
			TransformedCells.Reserve(Compartment.Shape.Cells.Num());

			// Normalize rotation to 0, 90, 180, 270 bounds
			int32 NormalizedRotation = ((Rotation % 360) + 360) % 360;

			for (const FArsenalIntPointWithGuid& Cell : Compartment.Shape.Cells)
			{
				FIntPoint LocalPoint = Cell.Point;

				// 1. Apply Flips
				if (bHorizontallyFlipped)
				{
					LocalPoint.X = -LocalPoint.X;
				}
				if (bVerticallyFlipped)
				{
					LocalPoint.Y = -LocalPoint.Y;
				}

				// 2. Apply Rotations (Clockwise)
				FIntPoint RotatedPoint = LocalPoint;
				switch (NormalizedRotation)
				{
				case 90:
					RotatedPoint = FIntPoint(-LocalPoint.Y, LocalPoint.X);
					break;
				case 180:
					RotatedPoint = FIntPoint(-LocalPoint.X, -LocalPoint.Y);
					break;
				case 270:
					RotatedPoint = FIntPoint(LocalPoint.Y, -LocalPoint.X);
					break;
				default:
					// 0 degrees or unhandled cases remain unchanged
					break;
				}

				// 3. Store result with original GUID intact
				FArsenalIntPointWithGuid TransformedCell;
				TransformedCell.Point = RotatedPoint;
				TransformedCell.Guid = Cell.Guid;
				TransformedCells.Add(TransformedCell);
			}
			
			// 2. Normalize to Top-Left (0, 0) if requested
			if (bNormalize)
			{
				int32 MinX = TransformedCells[0].Point.X;
				int32 MinY = TransformedCells[0].Point.Y;

				// Find the minimum layout boundaries
				for (int32 i = 1; i < TransformedCells.Num(); ++i)
				{
					if (TransformedCells[i].Point.X < MinX) MinX = TransformedCells[i].Point.X;
					if (TransformedCells[i].Point.Y < MinY) MinY = TransformedCells[i].Point.Y;
				}

				// Offset all points by the negative minimum values
				for (FArsenalIntPointWithGuid& Cell : TransformedCells)
				{
					Cell.Point.X -= MinX;
					Cell.Point.Y -= MinY;
				}
			}

			return TransformedCells;
		}
	}
	
};

// Inventory Item definition
USTRUCT(BlueprintType)
struct FArsenalInventoryAbility
{
	GENERATED_BODY()
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag Ability {FGameplayTag::EmptyTag};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentMagnitude {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxMagnitude {0.0f};
};

USTRUCT(BlueprintType)
struct FArsenalInventoryEffect
{
	GENERATED_BODY()
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag Effect {FGameplayTag::EmptyTag};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentMagnitude {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxMagnitude {0.0f};
};

USTRUCT(BlueprintType)
struct FArsenalInventoryAttributeSet
{
	GENERATED_BODY()
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag AttributeSet {FGameplayTag::EmptyTag};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentValue {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxValue {0.0f};
};

USTRUCT(BlueprintType)
struct FArsenalInventoryItemGASProperties
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FArsenalInventoryAbility> Abilities;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FArsenalInventoryEffect Effects;
	
};

// Inventory Item definition
USTRUCT(BlueprintType)
struct FArsenalInventoryItem {
	GENERATED_BODY()
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid UniqueID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentWeight {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxWeight {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentArmor {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxArmor {0.0f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentHealth {0.0f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth {0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FArsenalInventoryAbility> Abilities;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FArsenalInventoryEffect Effects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<FGameplayAttribute, FArsenalInventoryEffect> AttributeSets;
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FArsenalInventoryShape Shape;
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Rotation {0}; // 0, 90, 180, 270
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeHorizontallyFlipped {false};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeVerticallyFlipped {false};
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHorizontallyFlipped {false};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bVerticallyFlipped {false};

	TArray<FArsenalIntPointWithGuid> GetTransformedShape() const
	{
		TArray<FArsenalIntPointWithGuid> TransformedCells;
		TransformedCells.Reserve(Shape.Cells.Num());

		// Normalize rotation to 0, 90, 180, 270 bounds
		int32 NormalizedRotation = ((Rotation % 360) + 360) % 360;

		for (const FArsenalIntPointWithGuid& Cell : Shape.Cells)
		{
			FIntPoint LocalPoint = Cell.Point;

			// 1. Apply Flips
			if (bHorizontallyFlipped)
			{
				LocalPoint.X = -LocalPoint.X;
			}
			if (bVerticallyFlipped)
			{
				LocalPoint.Y = -LocalPoint.Y;
			}

			// 2. Apply Rotations (Clockwise)
			FIntPoint RotatedPoint = LocalPoint;
			switch (NormalizedRotation)
			{
			case 90:
				RotatedPoint = FIntPoint(-LocalPoint.Y, LocalPoint.X);
				break;
			case 180:
				RotatedPoint = FIntPoint(-LocalPoint.X, -LocalPoint.Y);
				break;
			case 270:
				RotatedPoint = FIntPoint(LocalPoint.Y, -LocalPoint.X);
				break;
			default:
				// 0 degrees or unhandled cases remain unchanged
				break;
			}

			// 3. Store result with original GUID intact
			FArsenalIntPointWithGuid TransformedCell;
			TransformedCell.Point = RotatedPoint;
			TransformedCell.Guid = Cell.Guid;
			TransformedCells.Add(TransformedCell);
		}

		return TransformedCells;
	}

	FIntPoint GetBoundingBox() const
	{
		TArray<FArsenalIntPointWithGuid> TransformedCells = GetTransformedShape();

		if (TransformedCells.Num() == 0)
		{
			return FIntPoint::ZeroValue;
		}

		// Initialize bounds using the first transformed cell
		int32 MinX = TransformedCells[0].Point.X;
		int32 MaxX = TransformedCells[0].Point.X;
		int32 MinY = TransformedCells[0].Point.Y;
		int32 MaxY = TransformedCells[0].Point.Y;

		// Find the extreme points of the shape
		for (int32 i = 1; i < TransformedCells.Num(); ++i)
		{
			const FIntPoint& Pt = TransformedCells[i].Point;
            
			if (Pt.X < MinX) MinX = Pt.X;
			if (Pt.X > MaxX) MaxX = Pt.X;
			if (Pt.Y < MinY) MinY = Pt.Y;
			if (Pt.Y > MaxY) MaxY = Pt.Y;
		}

		// Calculate total grid span (inclusive of the starting tile)
		int32 Width = (MaxX - MinX) + 1;
		int32 Height = (MaxY - MinY) + 1;

		return FIntPoint(Width, Height);
	}
};

USTRUCT(BlueprintType)
struct FInventoryItemInstance {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid UniqueID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FArsenalInventoryShape Shape; // (0,0), (1,0), (0,1) etc.

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Rotation {0}; // 0, 90, 180, 270

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeHorizontallyFlipped {false};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeVerticallyFlipped {false};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHorizontallyFlipped {false};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bVerticallyFlipped {false};

	TArray<FArsenalIntPointWithGuid> GetTransformedShape() const
	{
		TArray<FArsenalIntPointWithGuid> TransformedCells;
		TransformedCells.Reserve(Shape.Cells.Num());

		// Normalize rotation to 0, 90, 180, 270 bounds
		int32 NormalizedRotation = ((Rotation % 360) + 360) % 360;

		for (const FArsenalIntPointWithGuid& Cell : Shape.Cells)
		{
			FIntPoint LocalPoint = Cell.Point;

			// 1. Apply Flips
			if (bHorizontallyFlipped)
			{
				LocalPoint.X = -LocalPoint.X;
			}
			if (bVerticallyFlipped)
			{
				LocalPoint.Y = -LocalPoint.Y;
			}

			// 2. Apply Rotations (Clockwise)
			FIntPoint RotatedPoint = LocalPoint;
			switch (NormalizedRotation)
			{
			case 90:
				RotatedPoint = FIntPoint(-LocalPoint.Y, LocalPoint.X);
				break;
			case 180:
				RotatedPoint = FIntPoint(-LocalPoint.X, -LocalPoint.Y);
				break;
			case 270:
				RotatedPoint = FIntPoint(LocalPoint.Y, -LocalPoint.X);
				break;
			default:
				// 0 degrees or unhandled cases remain unchanged
				break;
			}

			// 3. Store result with original GUID intact
			FArsenalIntPointWithGuid TransformedCell;
			TransformedCell.Point = RotatedPoint;
			TransformedCell.Guid = Cell.Guid;
			TransformedCells.Add(TransformedCell);
		}

		return TransformedCells;
	}

	FIntPoint GetBoundingBox() const
	{
		TArray<FArsenalIntPointWithGuid> TransformedCells = GetTransformedShape();

		if (TransformedCells.Num() == 0)
		{
			return FIntPoint::ZeroValue;
		}

		// Initialize bounds using the first transformed cell
		int32 MinX = TransformedCells[0].Point.X;
		int32 MaxX = TransformedCells[0].Point.X;
		int32 MinY = TransformedCells[0].Point.Y;
		int32 MaxY = TransformedCells[0].Point.Y;

		// Find the extreme points of the shape
		for (int32 i = 1; i < TransformedCells.Num(); ++i)
		{
			const FIntPoint& Pt = TransformedCells[i].Point;
            
			if (Pt.X < MinX) MinX = Pt.X;
			if (Pt.X > MaxX) MaxX = Pt.X;
			if (Pt.Y < MinY) MinY = Pt.Y;
			if (Pt.Y > MaxY) MaxY = Pt.Y;
		}

		// Calculate total grid span (inclusive of the starting tile)
		int32 Width = (MaxX - MinX) + 1;
		int32 Height = (MaxY - MinY) + 1;

		return FIntPoint(Width, Height);
	}
};

USTRUCT(BlueprintType)
struct FArsenalInventoryGrid {
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Width = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Height = 1;

	// Maps a unique ID to its top-left anchor coordinate
	UPROPERTY(BlueprintReadWrite)
	TMap<FGuid, FIntPoint> ItemLocations;

	// Actual item data
	UPROPERTY(BlueprintReadWrite)
	TMap<FGuid, FInventoryItemInstance> Items;

	// Returns a flattened array representing occupied cells (1 = occupied, 0 = free)
	void GetOccupancyMap(TArray<bool>& OutMap) const {
		OutMap.Init(false, Width * Height);
		for (auto& Pair : Items) {
			FIntPoint Anchor = ItemLocations[Pair.Key];
			for (const FArsenalIntPointWithGuid& Offset : Pair.Value.GetTransformedShape()) {
				FIntPoint Cell = Anchor + Offset.Point;
				if (Cell.X >= 0 && Cell.X < Width && Cell.Y >= 0 && Cell.Y < Height) {
					OutMap[Cell.Y * Width + Cell.X] = true;
				}
			}
		}
	}
};

USTRUCT(BlueprintType)
struct FArsenalQuickBarSlot {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag Item {FGameplayTag::EmptyTag}; 
	
	// Relative coordinates: (0,0) is top-left, (1,0) is one right, etc.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int Amount {0}; 
};