#pragma once

#include "CoreMinimal.h"
#include "Interaction/Interactable.h"
#include "inspects.generated.h"

class APlayerController;
UENUM(BlueprintType)
enum class InspectItemType : uint8
{
	Tool,
	Paper,
	Key
};

/*
UCLASS()
class ATHINGOFTHEPAST_API AInspects : public AInteractable
{
	GENERATED_BODY()

public:
	AInspects();

	virtual void Tick(float DeltaTime) override;
	virtual void OnInteraction_Implementation(AActor* Player) override;

	//Makes it so start and stopinspect can be called from blueprints to link up to the game.

	UFUNCTION(BlueprintCallable)
	void StartInspect(AActor* Player);

	UFUNCTION(BlueprintCallable)
	void StopInspect();

	UPROPERTY(BlueprintReadWrite, Category = "Inspect Animation")
	bool InspectanimPlaying = false;

	//Create variables for the item.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Details")
	FString ItemName = "Item";

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Details")
	FString ItemDescription = "";

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float DistancefromCamera = 150.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Settings")
	bool Inspecting = false;



	// Item type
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
	bool bHasDurability = false;

	// Current durability
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		Category = "Durability",
		meta = (EditCondition = "bHasDurability", ClampMin = "0"))
	float Durability = 100.0f;

	// Maximum durability
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		Category = "Durability",
		meta = (EditCondition = "bHasDurability", ClampMin = "1"))
	float MaxDurability = 100.0f;

	// Text written on paper
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		Category = "Paper",
		meta = (MultiLine = true))
	FText PaperContents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		Category = "Rotation")
	float RotationSpeed = 1.0f;

	UFUNCTION (BlueprintCallable, Category = "Rotation")
	void RotateItem(float mouseX, float mouseY);

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void CameraLockWhenInspecting(bool Locked);
private:
	void MoveObjectPosition();
	// Stores where the item was before inspection
	FVector OGLocation;
	FRotator OGRotation;
	bool collisionEnabled = true;

	// Stores the controller so the camera and player movement can be accessed
	APlayerController* InspectController = nullptr;
};*/