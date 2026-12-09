# Collaborative Diffusion Navigation Prototype

## Project overview

This project is a C++ proof of concept for navigation
guided by a collaborative diffusion field over a graph sampled from a Navigation Mesh

The prototype separates three responsibilities:

### Navigation graph
Represents walkable space as nodes and connections.
### Diffusion simulation
Distributes influence from actors across the graph.

### Agent navigation 
Lets an AI-controlled character use the influence field to select waypoints and progress movment

Unreal AI movement system still performs the physical movement between
waypoints. The diffusion system supplies the navigation preference for which neighbouring graph node should be visited next



## Current  functionality

-   Samples a grid over a configured region and projects sample
    positions onto the NavMesh
-   Builds graph nodes and bidirectional neighbour connections
-   Supports actor-attached influence source components
-   Combines overlapping source contributions
-   Updates source positions dynamically so influence follows moving actors
-   Retains the previous influence field between updates so old influence fades rather than disappearing immediately (more obvoius on high strength with wide radius)
-   Colours debug nodes according to influence (blue no influence to red high influnece)
-   Draws graph connections once and updates node visualisation separately
-   Moves an AI-controlled character by repeatedly selecting a neighbouring node with greater influence and asking the AI Controller to move to that waypoint

## Main classes and files

### DiffusionTypes.h
Data structures for graph nodes and edges

### DiffusionNavigationGraph.h/.cpp
Stores and generates the navigation graph
in UDiffusionNavigationGraph

### DiffusionManager.h/.cpp
Owns graph generation, source sampling, diffusion updates and debug rendering
in ADiffusionManager


### InfluenceSourceComponent.h/.cpp
Marks an actor as a source of influence and stores its source settings
in InfluenceSourceComponent

### DiffusionNPC.h/.cpp
Finds graph nodes, chooses a higher-influence neighbour and requests AI movement


## Suggested reading order

1.  Read [Architecture](architecture.md) for the relationship between
    the systems
2.  Read [Actors and Influence Sources](actors-and-influence-sources.md)
    how to place and configure sources

3.  Read [NPC Navigation](npc-navigation.md) to understand how the NPC
    follows the field
4.  Read [Setup and Testing](setup-and-testing.md) 
5.  Read [Limitations and Roadmap](limitations-and-roadmap.md)



## Core design

The graph is the shared spatial representation: influence sources contribute to a shared field on that graph then agents inspect that field and make local navigation decisions from it
This makes it possible for several sources to influence the same environment and for different agents to use the resulting field according to their own navigation rules
