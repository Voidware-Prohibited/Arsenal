// MIT

#pragma once

#include "CoreMinimal.h"
#include "ArsenalGASSettings.h"
#include "Engine/DeveloperSettings.h"
#include "ArsenalEditorSettings.generated.h"

enum class EDataFetchMode : uint8;
/**
 * 
 */
UCLASS(config = Arsenal, DefaultConfig)
class ARSENAL_API UArsenalEditorSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UArsenalEditorSettings();

	UPROPERTY(Config, EditAnywhere, Category = "Data")
	FGameplayTag DataFetchMode {};

	// Pre-defined Attribute Sets Arsenal can manage while in Inventory
	UPROPERTY(Config, EditAnywhere, Category = "GAS")
	FArsenalGASDynamicAttributeSets GASDynamicAttributeSets;

#if WITH_EDITOR
	virtual FName GetCategoryName() const override { return TEXT("Plugins"); }
	virtual FText GetSectionText() const override { return NSLOCTEXT("Arsenal", "ArsenalSectionText", "Arsenal Settings"); }
	virtual FText GetSectionDescription() const override { return NSLOCTEXT("Arsenal", "ArsenalSectionDesc", "Configure Arsenal Editor Settings"); }
#endif
};
