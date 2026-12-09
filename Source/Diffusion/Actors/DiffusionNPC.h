// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DiffusionNPC.generated.h"

class ADiffusionManager;


UCLASS()
class DIFFUSION_API ADiffusionNPC : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ADiffusionNPC();

protected:
	// called when the game starts or when spawned
	virtual void BeginPlay() override;

	// ref to the diffusion manager in the level
    UPROPERTY(EditInstanceOnly, BlueprintReadWrite,
        Category = "Diffusion Navigation")
    ADiffusionManager* DiffusionManager;

    // how often NPC checks diffusion field
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Diffusion Navigation",
        meta = (ClampMin = "0.05"))
    float NavigationUpdateInterval = 0.5f;

    // how close the NPC gets to waypoints before moving to the next one
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Diffusion Navigation")
    float AcceptanceRadius = 30.0f;

    // minimum influence difference required to move to a neighbour
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Diffusion Navigation")
    float MinimumInfluenceDifference = 0.001f;

    FTimerHandle NavigationTimerHandle;

    int32 CurrentTargetNodeID = INDEX_NONE;

    void UpdateDiffusionNavigation();

    int32 FindClosestNode() const;

    int32 FindBestNeighbour(int32 CurrentNodeID) const;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
