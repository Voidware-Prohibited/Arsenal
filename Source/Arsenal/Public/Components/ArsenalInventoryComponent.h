// MIT

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/ArsenalStructs.h"
#include "ArsenalInventoryComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ARSENAL_API UArsenalInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UArsenalInventoryComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// HELPER: Screen space to Grid space
	UFUNCTION(BlueprintCallable)
	FIntPoint GetTileAtPosition(FVector2D LocalPos, float TileSize) const;

	TArray<FArsenalInventoryCompartments> Inventory;

	TArray<FArsenalInventoryCompartments> GetInventory()
	{
		return Inventory;
	};

	UFUNCTION(BlueprintCallable, meta = (AutoCreateRefTerm = "IgnoreItemID"))
	bool CanPlaceItemInGrid(const FArsenalInventoryItem& Item, const FArsenalInventoryGrid& TargetGrid, FIntPoint TopLeft, FGuid IgnoreItemID = FGuid());

	// ACTION: Place the item
	UFUNCTION(BlueprintCallable)
	bool TryPlaceItem(FArsenalInventoryItem Item, UPARAM(ref) FArsenalInventoryGrid& TargetGrid, FIntPoint TopLeft);
};
