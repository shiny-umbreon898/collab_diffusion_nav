// Diffusion Manager owns graph generation and management. It is responsible for creating the navigation graph and providing access to it for other systems



#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DiffusionNavigationGraph.h"
#include "DiffusionManager.generated.h"




class UInfluenceSourceComponent;

class UDiffusionNavigationGraph; // forward declaration of the navigation graph class

UCLASS()
class DIFFUSION_API ADiffusionManager
    : public AActor
{
    GENERATED_BODY()

public:

    ADiffusionManager();

    // Navigation graph instance
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category="Diffusion")
    TObjectPtr<UDiffusionNavigationGraph> NavigationGraph;

    // Graph generation settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category="Diffusion|Generation")
    FVector GraphCenter = FVector(0, 0, 0);

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category="Diffusion|Generation")
    FVector GraphExtent = FVector(1000, 1000, 100);

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category="Diffusion|Generation")
    float SampleSpacing = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category="Diffusion|Generation")
    FVector ProjectionExtent = FVector(50, 50, 200);

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category="Diffusion|Generation")
    bool bGenerateOnBeginPlay = true;

    UFUNCTION(BlueprintCallable, Category="Diffusion")
    void GenerateGraph();




    // Debug visualization settings
    
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Debug")
    bool bDrawGraph = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Debug")
    float DebugNodeRadius = 12.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Debug")
    float DebugNodeHeightOffset = 20.0f;

    // old 2in1 funtion, draws whole graph in one function
    
    void DrawGraphDebug() const;
    

    // allow for separate drawing of nodes and connections
    void DrawGraphConnections() const; // update once after generatoin
    void DrawGraphNodes() const; // on every influence update



    // Diffusion simulation settings

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Simulation")
    float DiffusionRate = 0.5f; // controls how much influence spreads to neighbours per iteration

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Simulation")
    float DecayRate = 0.05f; // reduces influence over successive iterations

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Simulation")
    int32 DiffusionIterations = 10; // controls how many propagation steps are performed

    UFUNCTION(BlueprintCallable, Category="Diffusion")
    void RunDiffusion(int32 Iterations);



    // clear old source contributions and calculate the current ones
    UFUNCTION(BlueprintCallable, Category="Diffusion")
    void RebuildInfluenceSources();



    // Dynamic influence update settings

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category="Diffusion|Simulation")
    bool bUpdateInfluenceDynamically = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category="Diffusion|Simulation",
        meta=(ClampMin="0.01"))
    float InfluenceUpdateInterval = 0.2f;

    // Internal update timer
    float TimeSinceLastInfluenceUpdate = 0.0f;




    // accessor for other systems to get the navigation graph
    UDiffusionNavigationGraph* GetNavigationGraph() const
    {
        return NavigationGraph;
    }






protected:

    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override; // Called every frame





/*
Manager can:
    Discover active influence components.
    Find graph nodes within each source's radius.
    Inject distance-weighted influence.
    Run diffusion at controlled intervals.
    Display influence strength through debug node colours.*/

};


