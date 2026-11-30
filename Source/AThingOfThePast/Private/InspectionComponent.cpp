
#include "InspectionComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

UInspectionComponent::UInspectionComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UInspectionComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UInspectionComponent::TickComponent(
    float DeltaTime,
    ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (Inspecting)
    {
        MoveObjectPosition();
    }
}

void UInspectionComponent::StartInspect(AActor* Player)
{
   
    if (Inspecting)
    {
        return;
    }

    AActor* Owner = GetOwner();

    if (!Owner)
    {
        return;
    }

   
    APawn* PlayerPawn = Cast<APawn>(Player);

    if (PlayerPawn)
    {
        InspectController = Cast<APlayerController>(
            PlayerPawn->GetController()
        );
    }

  
    if (!InspectController)
    {
        InspectController =
            UGameplayStatics::GetPlayerController(this, 0);
    }

    if (!InspectController)
    {
        return;
    }

 
    OGLocation = Owner->GetActorLocation();
    OGRotation = Owner->GetActorRotation();

    
    collisionEnabled = Owner->GetActorEnableCollision();
    Owner->SetActorEnableCollision(false);

    ACharacter* PlayerCharacter =
        Cast<ACharacter>(InspectController->GetPawn());

    if (PlayerCharacter)
    {
        SavedMovement =
            PlayerCharacter->GetCharacterMovement();

        if (SavedMovement)
        {
           
            PreviousMovementMode = SavedMovement->MovementMode;
            PreviousCustomMovementMode =
                SavedMovement->CustomMovementMode;

            
            SavedMovement->StopMovementImmediately();
            SavedMovement->DisableMovement();
        }
    }

    Inspecting = true;
    SetComponentTickEnabled(true);
}

void UInspectionComponent::StopInspect()
{
    if (!Inspecting)
    {
        return;
    }

    
    SetComponentTickEnabled(false);

    AActor* Owner = GetOwner();

    if (Owner)
    {
       
        Owner->SetActorLocation(OGLocation);
        Owner->SetActorRotation(OGRotation);

        
        Owner->SetActorEnableCollision(collisionEnabled);
    }

  
    if (IsValid(SavedMovement))
    {
        SavedMovement->SetMovementMode(
            PreviousMovementMode,
            PreviousCustomMovementMode
        );
    }

   
    if (IsValid(InspectController))
    {
        InspectController->SetIgnoreLookInput(false);
    }

   
    Inspecting = false;

    SavedMovement = nullptr;
    InspectController = nullptr;
}

void UInspectionComponent::MoveObjectPosition()
{
    if (!IsValid(InspectController))
    {
        return;
    }

    AActor* Owner = GetOwner();

    if (!Owner)
    {
        return;
    }

    FVector CameraLocation;
    FRotator CameraRotation;

    InspectController->GetPlayerViewPoint(
        CameraLocation,
        CameraRotation
    );

    
    FVector InspectingItemLocation =
        CameraLocation +
        (CameraRotation.Vector() * DistanceFromCamera);

    Owner->SetActorLocation(InspectingItemLocation);
}

void UInspectionComponent::RotateItem(float MouseX, float MouseY)
{
    if (!Inspecting)
    {
        return;
    }

    AActor* Owner = GetOwner();

    if (!Owner)
    {
        return;
    }

    float XRotation = MouseX * RotationSpeed;
    float YRotation = MouseY * RotationSpeed;

    FRotator CurrentRotation = Owner->GetActorRotation();

    CurrentRotation.Yaw += XRotation;
    CurrentRotation.Pitch += YRotation;

    Owner->SetActorRotation(CurrentRotation);
}

void UInspectionComponent::CameraLockWhenInspecting(bool Locked)
{
    if (IsValid(InspectController))
    {
        InspectController->SetIgnoreLookInput(Locked);
    }
}
