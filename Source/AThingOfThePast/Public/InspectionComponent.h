
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "inspects.h"
#include "InspectionComponent.generated.h"

class APlayerController;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ATHINGOFTHEPAST_API UInspectionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UInspectionComponent();

protected:
    virtual void BeginPlay() override;

public:
    virtual void TickComponent(
        float DeltaTime,
        ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction
    ) override;

    UFUNCTION(BlueprintCallable, Category = "Inspection")
    void StartInspect(AActor* Player);

    UFUNCTION(BlueprintCallable, Category = "Inspection")
    void StopInspect();

    UFUNCTION(BlueprintCallable, Category = "Rotation")
    void RotateItem(float MouseX, float MouseY);

    UFUNCTION(BlueprintCallable, Category = "Camera")
    void CameraLockWhenInspecting(bool Locked);

    UPROPERTY(BlueprintReadOnly, Category = "Inspection")
    bool Inspecting = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    float DistanceFromCamera = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotation")
    float RotationSpeed = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Details")
    FString ItemName = "Item";

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Details")
    FString ItemDescription = "";

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Information")
    InspectItemType ItemType = InspectItemType::Tool;

    // How the item is used
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Information")
    FText UsageDescription;

    // Does the item have durability?
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Durability")
    bool HasDurability = false;

    // Current durability
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Durability",
        meta = (EditCondition = "HasDurability", ClampMin = "0"))
    float Durability = 100.0f;

    // Maximum durability
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Durability",
        meta = (EditCondition = "HasDurability", ClampMin = "1"))
    float MaxDurability = 100.0f;

    // Text written on paper
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Paper", meta = (MultiLine = true))
    FText PaperContents;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paper", meta = (MultiLine = true))
    FText FrontPageContents;


    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paper",  meta = (MultiLine = true))

    FText BackPageContents;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paper")
    bool showingBack = false;


private:
    void MoveObjectPosition();

    // Original item transform.
    FVector OGLocation;
    FRotator OGRotation;

    // Original collision state.
    bool collisionEnabled = true;

    // Player controller used during inspection.
    UPROPERTY()
    TObjectPtr<APlayerController> InspectController = nullptr;

    // Remember the player's original movement mode.
    UPROPERTY()
    TObjectPtr<UCharacterMovementComponent> SavedMovement = nullptr;

    EMovementMode PreviousMovementMode = MOVE_Walking;
    uint8 PreviousCustomMovementMode = 0;
};
