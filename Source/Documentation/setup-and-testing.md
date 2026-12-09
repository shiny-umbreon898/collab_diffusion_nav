# Project Setup, Configuration and Testing

## 1. Development environment

The prototype has been developed in Unreal Engine C++ on Linux

Example project paths from the development setup:

Engine loc: /home/aaron/UE5
Project directory: /home/aaron/Documents/Unreal Projects/Diffusion
Project file: /home/aaron/Documents/Unreal Projects/Diffusion/Diffusion.uproject

These paths are specific to my current development machine and should be changed

## 2. Build command


my command (replace with your own paths)

``` bash
/home/aaron/UE5/Engine/Build/BatchFiles/Linux/Build.sh DiffusionEditor Linux Development -Project="/home/aaron/Documents/Unreal Projects/Diffusion/Diffusion.uproject" -WaitMutex
```

Run this after changing C++ source files
If Unreal Editor is open and has locked build files then close it first before rebuilding

## 3. Level setup checklist

### Navigation

-   Add a NavMeshBoundsVolume
-   Scale it to cover the walkable test environment
-   Build or refresh navigation data
-   Press P in the editor viewport to show the NavMesh
-   Confirm the NPC and all intended waypoints lie on navigable space

### Diffusion manager

-   Place one `DiffusionManager` actor in the level
-   Set the graph centre and extent to cover the test area
-   Adjust sample spacing to balance graph detail and graph size
-   Ensure graph generation on BeginPlay is enabled
-   Enable graph debugging while developing

### Influence source

-   Place an actor with InfluenceSourceComponent
-   Enable the component
-   Set a positive strength and a radius that covers the intended area
-   For moving sources, ensure dynamic updates are enabled on the
    manager

### NPC

-   Place BP_DiffusionNPC in the level
-   Assign the levels DiffusionManager instance
-   Ensure it has a valid character capsule and movement configuration
-   Ensure AI possession is configured
-   Place it on the NavMesh

## 4. Manager settings

The following settings have been established in the manager:


bGenerateOnBeginPlay: controls automatic graph generation at startup

GraphCenter: the centre of the graph sampling region


GraphExtent: the size of the sampling region


SampleSpacing; the distance between grid samples

              
ProjectionExtent: the extent used when projecting samples onto the NavMesh

bDrawGraph: enables the graph debug rendering


DebugNodeRadius: teh debug sphere radius (small visual ppoints on the graph)



DebugNodeHeightOffset: the vertical offset for debug node spheres (how high above ground they float)

DiffusionRate: factor for neighbouring influnce contributions

DecayRate: reduces the propagated influence

DiffusionIterations: no of diffusion passes per update

bUpdateInfluenceDynamically: enables periodic source resampling and diffusion

InfluenceUpdateInterval: time between dynamic updates

 


Initial test values used during development:

-   Graph centre: (0, 0, 0)
-   Graph extent: (1000, 1000, 100)
-   Sample spacing: 150
-   Projection extent: (50, 50, 200)
-   Diffusion rate: 0.5
-   Decay rate: 0.05
-   Diffusion iterations: 10
-   Dynamic influence update interval: 0.2 seconds
-   NPC navigation update interval: 0.5 seconds
-   NPC acceptance radius: 30
-   NPC minimum influence difference: 0.001

These are prototype values so adjust against the scale and NavMesh geometry of the test environment

## 5. Recommended staged tests

### Test A: Graph generation

Expected:
A non-empty array of nodes
Edges connect suitable neighbouring nodes
Debug connections and node spheres appear

recorded result in the current test level: 166 nodes and 285 edges

### Test B: Single stationary source

Expected:
Nodes near the source receive stronger source contributions
Influence is visible as warmer/redder node colours near the source
Influence decreases with distance, subject to graph connectivity and simulation settings

### Test C: Overlapping sources

Expected:
Contributions add at nodes affected by both sources
Increasing one source's strength changes its relative contribution

### Test D: Moving source

Expected:
The source contribution moves with its owning actor
The previous field fades over subsequent updates because Influence is retained while SourceStrength is refreshed

### Test E: NPC navigation

Expected:
NPC finds a nearby graph node
NPC chooses a higher-influence neighbour
AI Controller moves it to that waypoint
NPC repeats the decision on later timer updates

### Test F : Performance

Check:
Camera movement remains smooth
Dynamic influence updates dont cause accumulating persistent debug primitives
Static graph connections arent redrawn on every influence update
Increasing node count and update frequency doesnt cause frame timespikes

## 6. Troubleshooting


No graph generated: check NavMesh bounds, navigation system, graph centre/extent, projection extent

Graph has fewer nodes than expected: check sampling region, sample spacing, NavMesh coverage, projection settings

No influence appears: check source component attached, enabled, positive radius/strength, source within graph extent

Influence doesnt follow actor: check dynamic updates enabled; manager refresh interval; source uses current actor location

Old influence disappears immediately: confirm source refresh clears SourceStrength, not Influence

NPC doesnt move; check manager reference assigned, AI Controller exists, NPC on NavMesh,graph has a rising influence neighbour and isnt flat values


NPC stops early: check for plateaus, local maxima, blocked nodes, graph disconnections or insufficient influence

Camera becomes laggy: disable graph debug drawing temporarily; verify dynamic debug lines arent persistent; reduce update frequency/iteration count

