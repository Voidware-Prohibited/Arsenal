#pragma once

#include "NativeGameplayTags.h"
#include "Components/ArsenalInventoryComponent.h"
#include "ArsenalComponentInterface.generated.h"

UINTERFACE(Blueprintable)
class UArsenalComponentInterface : public UInterface {
	GENERATED_BODY()
};

class ARSENAL_API IArsenalComponentInterface {
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Arsenal Component Interface")
	TSoftObjectPtr<UArsenalInventoryComponent> GetArsenalInventoryComponent();
};