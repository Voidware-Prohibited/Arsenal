// MIT

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "ArsenalAbilityTaskCaptureAvatar.generated.h"

class USpringArmComponent;

USTRUCT(BlueprintType)
struct FLiveCaptureSettings
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Capture Settings")
	FGameplayTag Mode;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Capture Settings")
	FName SocketOrBoneName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Capture Settings")
	float BoomLength = 300.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Capture Settings")
	FRotator BoomRotation = FRotator::ZeroRotator;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Capture Settings")
	FVector BoomOffset = FVector::ZeroVector;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Capture Settings")
	FRotator CameraRotation = FRotator::ZeroRotator;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Capture Settings")
	FVector CameraOffset = FVector::ZeroVector;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLiveCaptureDelegate);

/**
 * 
 */
UCLASS()
class ARSENAL_API UArsenalAbilityTaskCaptureAvatar : public UAbilityTask
{
	GENERATED_BODY()
public:
	UArsenalAbilityTaskCaptureAvatar(const FObjectInitializer& ObjectInitializer);

	
	UPROPERTY(BlueprintAssignable)
	FLiveCaptureDelegate OnCaptureEnded;

	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DisplayName = "LiveCaptureAvatar", DefaultToSelf = "Ability", HidePin = "Ability", BlueprintInternalUseOnly = "true"))
	static UArsenalAbilityTaskCaptureAvatar* CreateLiveCaptureTask(UGameplayAbility* OwningAbility, UTextureRenderTarget2D* RenderTarget, FLiveCaptureSettings Settings);

	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;
	virtual void OnDestroy(bool bInOwnerFinished) override;

	UFUNCTION(BlueprintCallable, Category = "Capture")
	void UpdateTransformModeLocation(const FTransform& NewTransform);

	UFUNCTION(BlueprintCallable, Category = "Capture")
	void EndLiveCapture();

protected:
	UPROPERTY()
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComp;

	UPROPERTY()
	TObjectPtr<USpringArmComponent> SpringArmComp;

	UPROPERTY()
	TObjectPtr<UTextureRenderTarget2D> TargetRenderTarget;

	FLiveCaptureSettings CaptureSettings;
	FTransform ExternalTransform;
    
	void SetupSceneCapture();
	void CleanupComponent();
};
