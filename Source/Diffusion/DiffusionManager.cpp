
#include "DiffusionManager.h"
#include "DrawDebugHelpers.h"

// Rebuild the influence contributions from all active sources in the world
#include "Influence/InfluenceSourceComponent.h"
#include "EngineUtils.h"



/*
Sequence of operations for diffusion simulation:
1. Generate the navigation graph from the NavMesh.
2. Discover all active influence source components in the world.
3. For each source, find all graph nodes within its influence radius.
4. For each node within a source's radius, calculate the distance-weighted contribution and add
    it to the node's SourceStrength.
5. Run the diffusion algorithm for a specified number of iterations:
    a. For each node, calculate the average influence of its neighbors.
    b. Update the node's influence based on its SourceStrength and the average neighbor influence,
        applying the diffusion rate and decay rate.
6. Visualize the graph and influence values for debugging purposes. 



*/



ADiffusionManager::ADiffusionManager()
{
    PrimaryActorTick.bCanEverTick = true; // Enable ticking for dynamic influence updates
}

void ADiffusionManager::BeginPlay()
{
    Super::BeginPlay();

    if (bGenerateOnBeginPlay)
    {
        GenerateGraph();
    }


    // If the graph is valid, rebuild influence sources and run the diffusion simulation
    if (NavigationGraph && !NavigationGraph->Nodes.IsEmpty())
    {
        RebuildInfluenceSources();

        RunDiffusion(DiffusionIterations);

        if (bDrawGraph)
        {
            // DrawGraphDebug();
            DrawGraphConnections();
            DrawGraphNodes();
        }
    }



}

void ADiffusionManager::GenerateGraph()
{
    if (!NavigationGraph)
    {
        NavigationGraph =
            NewObject<UDiffusionNavigationGraph>(this);
    }

    const bool bSuccess =
        NavigationGraph->GenerateFromNavMesh(
            GetWorld(),
            GraphCenter,
            GraphExtent,
            SampleSpacing,
            ProjectionExtent
        );

    if (!bSuccess)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("Diffusion graph generation failed. Check NavMesh and graph bounds.")
        );
    }

    // REMOVED 
    /*
    if (bDrawGraph && bSuccess)
    {
        DrawGraphDebug();
    }
    */
}

// Draw the entire graph, including nodes and connections, for debugging purposes
// OLD 

void ADiffusionManager::DrawGraphDebug() const
{
    if (!NavigationGraph || !GetWorld())
        return;



    // Determine whether to draw debug visuals persistently or temporarily based on dynamic updates
    const bool bPersistentDebug = !bUpdateInfluenceDynamically;

    const float DebugLifetime =
        bUpdateInfluenceDynamically
        ? InfluenceUpdateInterval * 1.5f
        : -1.0f;



    // Draw connections
    for (const FDiffusionEdge& Edge : NavigationGraph->Edges)
    {
        if (!NavigationGraph->Nodes.IsValidIndex(Edge.StartNodeID) ||
            !NavigationGraph->Nodes.IsValidIndex(Edge.EndNodeID))
        {
            continue;
        }

        const FVector Start =
            NavigationGraph->Nodes[Edge.StartNodeID].WorldPosition
            + FVector(0, 0, DebugNodeHeightOffset);

        const FVector End =
            NavigationGraph->Nodes[Edge.EndNodeID].WorldPosition
            + FVector(0, 0, DebugNodeHeightOffset);

        DrawDebugLine(
            GetWorld(),
            Start,
            End,
            FColor::White,

            // Draw lines for a limited time if dynamic updates are enabled, otherwise draw indefinitely
            /*
            bUpdateInfluenceDynamically,
            bUpdateInfluenceDynamically
                ? InfluenceUpdateInterval * 1.5f
                : -1.0f,
            */

            // updated to address lag
            bPersistentDebug,
            DebugLifetime,
            /*
            true,
            -1.0f,
            */
            0,
            2.0f
        );
    }

    // Draw graph nodes

    /* // old function, draws all nodes in yellow, regardless of influence strength
    for (const FDiffusionNode& Node : NavigationGraph->Nodes)
    {
        const FVector Position =
            Node.WorldPosition
            + FVector(0, 0, DebugNodeHeightOffset);

        DrawDebugSphere(
            GetWorld(),
            Position,
            DebugNodeRadius,
            8,
            FColor::Yellow,
            true,
            -1.0f
        );
    }
      */  

    // Draw graph nodes with colour based on influence strength
    // Find the maximum influence for visualisation.
    // olour nodes based on influence strength, and add a decay factor to reduce influence over time

   
    // Find the maximum influence for visualisation.
    float MaxInfluence = 0.0f;

    for (const FDiffusionNode& Node : NavigationGraph->Nodes)
    {
        MaxInfluence = FMath::Max(
            MaxInfluence,
            Node.Influence
        );
    }

    // Draw nodes using influence intensity.
    for (const FDiffusionNode& Node : NavigationGraph->Nodes)
    {
        const FVector Position =
            Node.WorldPosition +
            FVector(0, 0, DebugNodeHeightOffset);

        const float Intensity =
            MaxInfluence > KINDA_SMALL_NUMBER
            ? FMath::Clamp(Node.Influence / MaxInfluence, 0.0f, 1.0f)
            : 0.0f;

        const FLinearColor NodeColour =
            FLinearColor::LerpUsingHSV(
                FLinearColor(0.05f, 0.1f, 0.8f), // Blue to Red based on
                FLinearColor(1.0f, 0.1f, 0.0f), 
                Intensity
            );

        DrawDebugSphere(
            GetWorld(),
            Position,
            DebugNodeRadius,
            8,
            NodeColour.ToFColor(true),

            // updated to address lag
            bPersistentDebug,
            DebugLifetime


            /*
            true,
            -1.0f
            */
        );
    }


}


// draw graph conections only
void ADiffusionManager::DrawGraphConnections() const
{
    if (!NavigationGraph || !GetWorld())
        return;

    for (const FDiffusionEdge& Edge : NavigationGraph->Edges)
    {
        if (Edge.bBlocked)
            continue;

        if (!NavigationGraph->Nodes.IsValidIndex(Edge.StartNodeID) ||
            !NavigationGraph->Nodes.IsValidIndex(Edge.EndNodeID))
        {
            continue;
        }

        const FVector Start =
            NavigationGraph->Nodes[Edge.StartNodeID].WorldPosition;

        const FVector End =
            NavigationGraph->Nodes[Edge.EndNodeID].WorldPosition;

        DrawDebugLine(
            GetWorld(),
            Start,
            End,
            FColor::White,
            true,
            -1.0f,
            0,
            2.0f
        );
    }
}


// lines are persistent but nodes wil be redrawn every influence update
void ADiffusionManager::DrawGraphNodes() const
{
    if (!NavigationGraph || !GetWorld())
        return;

    float MaxInfluence = 1.0f;

    for (const FDiffusionNode& Node : NavigationGraph->Nodes)
    {
        MaxInfluence = FMath::Max(MaxInfluence, Node.Influence);
    }

    for (const FDiffusionNode& Node : NavigationGraph->Nodes)
    {
        const float NormalisedInfluence =
            FMath::Clamp(Node.Influence / MaxInfluence, 0.0f, 1.0f);

        const FLinearColor NodeColour =
            FLinearColor::LerpUsingHSV(
                FLinearColor::Blue,
                FLinearColor::Red,
                NormalisedInfluence
            );

        const FVector Position =
            Node.WorldPosition +
            FVector(0.0f, 0.0f, DebugNodeHeightOffset);

        const bool bPersistentDebug = false;

        const float DebugLifetime =
            InfluenceUpdateInterval * 1.5f;

        DrawDebugSphere(
            GetWorld(),
            Position,
            DebugNodeRadius,
            6,
            NodeColour.ToFColor(true),
            bPersistentDebug,
            DebugLifetime
        );
    }
}























// Run the diffusion algorithm for a specified number of iterations


void ADiffusionManager::RunDiffusion(int32 Iterations)
{
    if (!NavigationGraph || NavigationGraph->Nodes.IsEmpty())
        return;

    TArray<FDiffusionNode>& Nodes = NavigationGraph->Nodes;

    const float Rate = FMath::Clamp(DiffusionRate, 0.0f, 1.0f);
    const float Decay = FMath::Clamp(DecayRate, 0.0f, 1.0f);

    for (int32 Step = 0; Step < Iterations; Step++)
    {
        // Calculate all new values before updating any nodes.
        for (FDiffusionNode& Node : Nodes)
        {
            if (Node.bBlocked)
            {
                Node.NextInfluence = 0.0f;
                continue;
            }

            float NeighbourTotal = 0.0f;
            int32 NeighbourCount = 0;

            for (int32 NeighbourID : Node.NeighbourNodeIDs)
            {
                if (!Nodes.IsValidIndex(NeighbourID))
                    continue;

                const FDiffusionNode& Neighbour = Nodes[NeighbourID];

                if (Neighbour.bBlocked)
                    continue;

                NeighbourTotal += Neighbour.Influence;
                NeighbourCount++;
            }

            const float NeighbourAverage =
                NeighbourCount > 0
                ? NeighbourTotal / NeighbourCount
                : 0.0f;

            Node.NextInfluence =
                Node.SourceStrength +
                (NeighbourAverage * Rate * (1.0f - Decay));
        }

        // Apply updates simultaneously.
        for (FDiffusionNode& Node : Nodes)
        {
            Node.Influence = Node.NextInfluence;
        }
    }
}




// This supports multiple sources. If two sources overlap, their contributions are added together
void ADiffusionManager::RebuildInfluenceSources()
{
    if (!NavigationGraph || !GetWorld())
        return;

    // Clear previous source contributions and simulation values.
    for (FDiffusionNode& Node : NavigationGraph->Nodes)
    {
        Node.SourceStrength = 0.0f;

        // clear source contributions so they can be recalculated
        // preserve propagated influence to allow scent trails
        /*
        Node.Influence = 0.0f;
        Node.NextInfluence = 0.0f;
        */
    }

    // Find all actors containing an influence source component.
    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        AActor* Actor = *It;

        if (!Actor)
            continue;

        UInfluenceSourceComponent* Source =
            Actor->FindComponentByClass<UInfluenceSourceComponent>();

        if (!Source || !Source->bEnabled)
            continue;

        const float Radius = Source->InfluenceRadius;

        if (Radius <= 0.0f)
            continue;

        const FVector SourcePosition = Actor->GetActorLocation();

        const float Strength =
            FMath::Max(0.0f, Source->InfluenceStrength);

        // Apply influence to nodes within the source radius.
        for (FDiffusionNode& Node : NavigationGraph->Nodes)
        {
            if (Node.bBlocked)
                continue;

            const float Distance = FVector::Distance(
                SourcePosition,
                Node.WorldPosition
            );

            if (Distance > Radius)
                continue;

            // Linear falloff: strongest at the source,
            // gradually weaker towards the radius boundary.
            const float Falloff =
                1.0f - (Distance / Radius);

            Node.SourceStrength += Strength * Falloff;
        }
    }
}






// Tick function to handle dynamic influence updates
void ADiffusionManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bUpdateInfluenceDynamically)
        return;

    if (!NavigationGraph || NavigationGraph->Nodes.IsEmpty())
        return;

    TimeSinceLastInfluenceUpdate += DeltaTime;

    if (TimeSinceLastInfluenceUpdate < InfluenceUpdateInterval)
        return;

    TimeSinceLastInfluenceUpdate = 0.0f;

    // Recalculate source contributions at their current positions.
    RebuildInfluenceSources();

    // Propagate influence through the existing graph.
    RunDiffusion(DiffusionIterations);

    // Refresh debug visualisation.
    if (bDrawGraph)
    {
        // DrawGraphDebug();
        DrawGraphNodes();
    }
}