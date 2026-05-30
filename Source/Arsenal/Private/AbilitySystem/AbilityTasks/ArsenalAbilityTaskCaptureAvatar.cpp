// MIT


#include "AbilitySystem/AbilityTasks/ArsenalAbilityTaskCaptureAvatar.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "Components/SkeletalMeshComponent.h"
#include "Data/ArsenalGameplayTags.h"
#include "GameFramework/SpringArmComponent.h"

UArsenalAbilityTaskCaptureAvatar::UArsenalAbilityTaskCaptureAvatar(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    bTickingTask = true;
}

UArsenalAbilityTaskCaptureAvatar* UArsenalAbilityTaskCaptureAvatar::CreateLiveCaptureTask(
    UGameplayAbility* OwningAbility, 
    UTextureRenderTarget2D* RenderTarget, 
    FLiveCaptureSettings Settings)
{
    UArsenalAbilityTaskCaptureAvatar* NewTask = NewAbilityTask<UArsenalAbilityTaskCaptureAvatar>(OwningAbility);
    NewTask->TargetRenderTarget = RenderTarget;
    NewTask->CaptureSettings = Settings;
    return NewTask;
}

void UArsenalAbilityTaskCaptureAvatar::Activate()
{
    Super::Activate();
    SetupSceneCapture();
}

void UArsenalAbilityTaskCaptureAvatar::SetupSceneCapture()
{
    if (!AbilitySystemComponent.Get()) return;

    AActor* Avatar = AbilitySystemComponent->GetAvatarActor();
    if (!Avatar) return;

    UWorld* World = Avatar->GetWorld();
    if (!World) return;

    // Allocate Scene Capture and Spring Arm
    SceneCaptureComp = NewObject<USceneCaptureComponent2D>(Avatar, TEXT("InventorySceneCapture"));
    SceneCaptureComp->RegisterComponent();
    SceneCaptureComp->SetVisibility(true);

    // Isolate rendering to ONLY the owning avatar actor
    SceneCaptureComp->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
    SceneCaptureComp->ShowOnlyActors.Add(Avatar);

    if (TargetRenderTarget)
    {
        SceneCaptureComp->TextureTarget = TargetRenderTarget;
        SceneCaptureComp->CaptureSource = ESceneCaptureSource::SCS_SceneColorHDR;
    }

    if (CaptureSettings.Mode == ArsenalGameplayTags::InventorySceneCapture::AttachmentMode::BoomArmComponent)
    {
        SpringArmComp = NewObject<USpringArmComponent>(Avatar, TEXT("InventorySpringArm"));
        SpringArmComp->RegisterComponent();
        
        // SpringArmComp->AttachToComponent(Avatar->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
        // SpringArmComp->AttachToComponent(Avatar->Get, FAttachmentTransformRules::KeepRelativeTransform, CaptureSettings.SocketOrBoneName);

    	USceneComponent* AttachTarget = nullptr;

    	// Check if the owner is a Character to get the Skeletal Mesh
    	if (ACharacter* CharOwner = Cast<ACharacter>(Avatar))
    	{
    		AttachTarget = CharOwner->GetMesh();
    	}
    	else
    	{
    		// Fallback to the Root Component if it's not a Character
    		AttachTarget = Avatar->GetRootComponent();
    	}

    	// Perform the attachment
    	if (AttachTarget)
    	{
    		// Use SetupAttachment in Constructor, or AttachToComponent at Runtime
    		SpringArmComp->AttachToComponent(AttachTarget, FAttachmentTransformRules::KeepRelativeTransform, CaptureSettings.SocketOrBoneName);
    	}

        // Apply Boom configuration
        SpringArmComp->TargetArmLength = CaptureSettings.BoomLength;
        SpringArmComp->SetRelativeLocation(CaptureSettings.BoomOffset);
        SpringArmComp->SetRelativeRotation(CaptureSettings.BoomRotation);

        // Attach Capture Component to Boom
        SceneCaptureComp->AttachToComponent(SpringArmComp, FAttachmentTransformRules::KeepRelativeTransform);
        SceneCaptureComp->SetRelativeLocation(CaptureSettings.CameraOffset);
        SceneCaptureComp->SetRelativeRotation(CaptureSettings.CameraRotation);
    }

    // Capture continuously
    SceneCaptureComp->bCaptureEveryFrame = true;
    SceneCaptureComp->bAlwaysPersistRenderingState = true;
}

void UArsenalAbilityTaskCaptureAvatar::TickTask(float DeltaTime)
{
    Super::TickTask(DeltaTime);

    if (CaptureSettings.Mode == ArsenalGameplayTags::InventorySceneCapture::AttachmentMode::Transform && SceneCaptureComp)
    {
        AActor* Avatar = AbilitySystemComponent->GetAvatarActor();
        if (Avatar)
        {
            // Calculate effective orientation facing backwards so the capture component "sees" the front of the character 
            FVector CamLoc = ExternalTransform.GetLocation() + (ExternalTransform.GetRotation().GetForwardVector() * -CaptureSettings.BoomLength);
            FQuat CamRot = ExternalTransform.GetRotation() * FRotationMatrix::MakeFromX(-ExternalTransform.GetRotation().GetForwardVector()).ToQuat();
            
            SceneCaptureComp->SetWorldLocation(CamLoc);
            SceneCaptureComp->SetWorldRotation(CamRot);
        }
    }
}

void UArsenalAbilityTaskCaptureAvatar::UpdateTransformModeLocation(const FTransform& NewTransform)
{
    ExternalTransform = NewTransform;
}

void UArsenalAbilityTaskCaptureAvatar::EndLiveCapture()
{
    CleanupComponent();
    OnCaptureEnded.Broadcast();
    EndTask();
}

void UArsenalAbilityTaskCaptureAvatar::OnDestroy(bool bInOwnerFinished)
{
    CleanupComponent();
    Super::OnDestroy(bInOwnerFinished);
}

void UArsenalAbilityTaskCaptureAvatar::CleanupComponent()
{
    if (SceneCaptureComp)
    {
        SceneCaptureComp->DestroyComponent();
        SceneCaptureComp = nullptr;
    }
    if (SpringArmComp)
    {
        SpringArmComp->DestroyComponent();
        SpringArmComp = nullptr;
    }
}

