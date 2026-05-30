// MIT

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "ArsenalGASSettings.generated.h"

// Pre-defined Attribute Sets Arsenal can manage while in Inventory
USTRUCT(BlueprintType)
struct ARSENAL_API FArsenalGASDynamicAttributeSets
{
	GENERATED_BODY()

public:
	// Attribute Set to be used for managing Health for Items and Equipment
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Points")
	FGameplayAttribute HealthAttribute;

	// Attribute Set to be used for managing Armor for Items and Equipment
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Points")
	FGameplayAttribute ArmorAttribute;

	// Attribute Set to be used for managing Weight for Items and Equipment
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Points")
	FGameplayAttribute WeightAttribute;
};