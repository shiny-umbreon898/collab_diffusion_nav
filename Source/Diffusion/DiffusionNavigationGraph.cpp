
#include "DiffusionNavigationGraph.h"

#include "NavigationSystem.h"
#include "NavMesh/NavMeshBoundsVolume.h"


#include "NavigationPath.h"

void UDiffusionNavigationGraph::ClearGraph()
{
    Nodes.Empty();
    Edges.Empty();
}

/*

void UDiffusionNavigationGraph::ConnectNodes(
    int32 NodeA,
    int32 NodeB)
{
    if (!Nodes.IsValidIndex(NodeA) ||
        !Nodes.IsValidIndex(NodeB))
    {
        return;
    }

    if (NodeA == NodeB)
        return;

    FDiffusionNode& A = Nodes[NodeA];
    FDiffusionNode& B = Nodes[NodeB];

    // Avoid duplicate connections
    if (A.NeighbourNodeIDs.Contains(NodeB))
        return;

    // Check for a blocked connection
    FVector HitLocation;

    const bool bObstructed =
        UNavigationSystemV1::NavigationRaycast(
            GetWorld(),
            A.WorldPosition,
            B.WorldPosition,
            HitLocation,
            nullptr,
            nullptr
        );

    if (bObstructed)
        return;

    // Create bidirectional connection
    A.NeighbourNodeIDs.Add(NodeB);
    B.NeighbourNodeIDs.Add(NodeA);

    FDiffusionEdge NewEdge;

    NewEdge.StartNodeID = NodeA;
    NewEdge.EndNodeID = NodeB;

    NewEdge.ConnectionDistance =
        FVector::Distance(
            A.WorldPosition,
            B.WorldPosition
        );

    Edges.Add(NewEdge);
}
*/


void UDiffusionNavigationGraph::ConnectNodes(
    int32 NodeA,
    int32 NodeB)
{
    if (!Nodes.IsValidIndex(NodeA) ||
        !Nodes.IsValidIndex(NodeB))
    {
        return;
    }

    if (NodeA == NodeB)
        return;

    FDiffusionNode& A = Nodes[NodeA];
    FDiffusionNode& B = Nodes[NodeB];

    // Prevent duplicate connections
    if (A.NeighbourNodeIDs.Contains(NodeB))
        return;

    // Reject unexpectedly long connections
    const float Distance = FVector::Distance(
        A.WorldPosition,
        B.WorldPosition
    );

    if (Distance > 225.0f)
        return;

    // Check for a NavMesh obstruction
    FVector HitLocation;

    const bool bObstructed =
        UNavigationSystemV1::NavigationRaycast(
            GetWorld(),
            A.WorldPosition,
            B.WorldPosition,
            HitLocation,
            nullptr,
            nullptr
        );

    if (bObstructed)
        return;

    // Confirm a complete navigation path exists
    UNavigationPath* Path =
        UNavigationSystemV1::FindPathToLocationSynchronously(
            GetWorld(),
            A.WorldPosition,
            B.WorldPosition,
            nullptr,
            nullptr
        );

    if (!Path || !Path->IsValid() || Path->IsPartial())
        return;

    // Create bidirectional connection
    A.NeighbourNodeIDs.Add(NodeB);
    B.NeighbourNodeIDs.Add(NodeA);

    // Store edge information
    FDiffusionEdge NewEdge;

    NewEdge.StartNodeID = NodeA;
    NewEdge.EndNodeID = NodeB;
    NewEdge.ConnectionDistance = Distance;

    Edges.Add(NewEdge);
}


bool UDiffusionNavigationGraph::GenerateFromNavMesh(
    UWorld* World,
    FVector Center,
    FVector Extent,
    float SampleSpacing,
    FVector ProjectionExtent)
{
    ClearGraph();

    if (!World || SampleSpacing <= 0.0f)
        return false;

    UNavigationSystemV1* NavSystem =
        UNavigationSystemV1::GetCurrent(World);

    if (!NavSystem)
        return false;

    // Map grid coordinates to generated node IDs
    TMap<FIntPoint, int32> GridToNode;

    const int32 NumX =
        FMath::FloorToInt((Extent.X * 2.0f) / SampleSpacing) + 1;

    const int32 NumY =
        FMath::FloorToInt((Extent.Y * 2.0f) / SampleSpacing) + 1;

    // STEP 1: Generate nodes
    for (int32 X = 0; X < NumX; X++)
    {
        for (int32 Y = 0; Y < NumY; Y++)
        {
            FVector SamplePosition;

            SamplePosition.X =
                Center.X - Extent.X + (X * SampleSpacing);

            SamplePosition.Y =
                Center.Y - Extent.Y + (Y * SampleSpacing);

            SamplePosition.Z = Center.Z;

            FNavLocation ProjectedLocation;

            const bool bProjected =
                NavSystem->ProjectPointToNavigation(
                    SamplePosition,
                    ProjectedLocation,
                    ProjectionExtent,
                    static_cast<const FNavAgentProperties*>(nullptr),
                    FSharedConstNavQueryFilter()
                );

            if (!bProjected)
                continue;

            FDiffusionNode NewNode;

            NewNode.NodeID = Nodes.Num();

            NewNode.WorldPosition =
                ProjectedLocation.Location;

            NewNode.GridCoordinate =
                FIntPoint(X, Y);

            const int32 NewNodeID = Nodes.Add(NewNode);

            GridToNode.Add(
                FIntPoint(X, Y),
                NewNodeID
            );
        }
    }

    // STEP 2: Connect adjacent grid samples
    // Only connect right and upper neighbours.
    // ConnectNodes creates both directions.

    for (int32 X = 0; X < NumX; X++)
    {
        for (int32 Y = 0; Y < NumY; Y++)
        {
            const FIntPoint Current(X, Y);

            const int32* CurrentID =
                GridToNode.Find(Current);

            if (!CurrentID)
                continue;

            // Right neighbour
            const FIntPoint Right(X + 1, Y);

            if (const int32* RightID = GridToNode.Find(Right))
            {
                ConnectNodes(*CurrentID, *RightID);
            }

            // Upper neighbour
            const FIntPoint Up(X, Y + 1);

            if (const int32* UpID = GridToNode.Find(Up))
            {
                ConnectNodes(*CurrentID, *UpID);
            }
        }
    }

    UE_LOG(
        LogTemp,
        Display,
        TEXT("Diffusion Graph Generated: %d Nodes, %d Edges"),
        Nodes.Num(),
        Edges.Num()
    );

    return Nodes.Num() > 0;
}
