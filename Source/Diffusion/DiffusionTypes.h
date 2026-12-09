// This file defines the data structures used for representing nodes and edges in a diffusion navigation graph. Each node represents a point in space with associated properties, while edges represent connections between nodes. The structures are designed to be compatible with Unreal Engine's reflection system, allowing them to be used in Blueprints and other engine systems.
#pragma once

#include "CoreMinimal.h"
#include "DiffusionTypes.generated.h"

USTRUCT(BlueprintType)
struct FDiffusionNode
{
    GENERATED_BODY()

    // Unique identifier for this node
    UPROPERTY(BlueprintReadOnly)
    int32 NodeID = -1;

    // Position within the world
    UPROPERTY(BlueprintReadOnly)
    FVector WorldPosition = FVector::ZeroVector;

    // Original grid coordinate used during sampling
    UPROPERTY(BlueprintReadOnly)
    FIntPoint GridCoordinate = FIntPoint::ZeroValue;

    // IDs of directly connected nodes
    UPROPERTY(BlueprintReadOnly)
    TArray<int32> NeighbourNodeIDs;

    // Current propagated influence
    UPROPERTY(BlueprintReadWrite)
    float Influence = 0.0f;

    // Temporary value for the next iteration
    UPROPERTY(BlueprintReadWrite)
    float NextInfluence = 0.0f;

    // Influence contributed by a source
    UPROPERTY(BlueprintReadWrite)
    float SourceStrength = 0.0f;

    // Whether this node can participate in navigation
    UPROPERTY(BlueprintReadWrite)
    bool bBlocked = false;
};


USTRUCT(BlueprintType)
struct FDiffusionEdge
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    int32 StartNodeID = -1;

    UPROPERTY(BlueprintReadOnly)
    int32 EndNodeID = -1;

    UPROPERTY(BlueprintReadOnly)
    float ConnectionDistance = 0.0f;

    UPROPERTY(BlueprintReadWrite)
    bool bBlocked = false;
};
