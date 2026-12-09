# System Architecture

## 1. High-level data flow

The prototype follows this sequence:

1. NavMesh

2. UDiffusionNavigationGraph with nodes and edges

3. ADiffusionManager: 
finds active UInfluenceSourceComponent instances, samples their strength and radius onto graph nodes and then runs diffusion iterations


4. Influence value stored on each graph node

5. Debug visualisation      

6. ADiffusionNPC
choose higher-influence neighbouring graph node

7. AAIController::MoveToLocation


The manager coordinates the system
The graph stores connectivity and values
Influence components describe sources of influence in the world
NPCs use the graph's influence values to choose their next waypoint


## 2. Graph data: DiffusionTypes.h

The project uses an FDiffusionNode structure

NodeID: node identifier

WorldPosition: node's position in the world space

GridCoordinate: coordinate of the sample in the original grid

NeighbourNodeIDs: nodes directly connected to this node

Ifluence: the current influence value used by navigation and visualisation

NextInfluence: temp value used during a diffusion iteration


SourceStrength: source contribution fixed onto this node

bBlocked: whether the node is blocked/cannot be traverserd



FDiffusionEdge 
stores the endpoints of a connection, its connectiondistance, and a blocked flag:

StartNodeID: node identfier for startpoint
EndNodeID: node itefier for endpoint
ConnectionDistance: distacne between nodes
bBlocked: whether connection is blocked off

The edge list is hanby for graph-wide operations and rendering
Neighbour IDs on each node are used for local traversal



## 3. Graph generation: UDiffusionNavigationGraph

The graph is generated from the NavMesh rather than from world-space points.

The process is:

1.  Clear the existing node and edge arrays
2.  Lay out a regular sample grid across the confugured graph
3.  Project each position onto the NavMesh using UNavigationSystemV1::ProjectPointToNavigation

4.  Create a node for each successful projection
5.  Connect suitable neighbouring samples (using right and upper grid neighbours at the moment)
6.  Add the connections in both directions so the graph is traversable in either direction


The connection process includes checks to avoid invalid or unsuitable connections
The implementation uses:
- index and self-connection checks
- duplicate-connection checks
- a max connection-distance check (currently as 225 units)
- a navigation raycast check;
- a path query and rejection of any invalid or partial paths


### Graph generation settings

The manager currently uses these settings:

GraphCenter: centre of the sampling region, currently `(0, 0, 0)`

GraphExtent: Half-size / extent used to define the sampling region; currently(1000, 1000, 100)


SampleSpacing: Grid interval; currently 150


ProjectionExtent; the vertical and hrzontal search  extent for NavMesh projection currently (50, 50, 200)


The test level generated 166 nodes and 285 edges
This count depends on the NavMesh shape and the sampling settings and isnt a fixed result for every level


## 4. Diffusion management: ADiffusionManager

ADiffusionManager owns the UDiffusionNavigationGraph instance and controls the diffusion process

Its main responsibilities are:

-   generate the graph at startup
-   discover and sample influence sources
-   run diffusion iterations
-   periodically refresh source positions using timer
-   draw static graph connections and dynamic node spheres

The manager's BeginPlay() sequence is:

1.  Generate the graph when bGenerateOnBeginPlay is enabled.
2.  Rebuild source strengths
3.  Run the initial diffusion iterations
4.  Draw graph connections and node spheres if graph debugging is enabled



The manager has a dynamic update interval
The implementation uses bUpdateInfluenceDynamically and
InfluenceUpdateInterval
the initial test interval ius approx 0.2 seconds
Tick() incrmeents elapsed time and, when the interval is reached, rebuilds source strengths and runs the diffusion

### Source refresh and field persistence

The source refresh clears SourceStrength on every node before sampling the actors again
It deliberately doesnt clear Influence or NextInfluence

important because:
SourceStrength represents the sources current contribution
Influence represents the field accumulated and updated by the simulation

Because the old influence field is retained, any influence left behind by a
moving source can fade over updates instead of disapearing instantly


## 5. Diffusion calculation

For each iteration, the simulation calculates a new value for each unblocked node using the previous iteration's neighbour values
The implementation uses a temporary `NextInfluence` value so nodes are updated gradually rather than allowing earlier nodes in the same pass to affect later nodes immediately


The calculation is:

NeighbourAverage = average(Influence of valid, unblocked neighbours)

NextInfluence = SourceStrength + (NeighbourAverage * DiffusionRate * (1.0f - DecayRate))


After all the nodes have had NextInfluence calculated, the manager copies the temp values back into Influence

The manager exposes: 
DiffusionRate:  controls how strongly neighbour influence contributes

DecayRate: reduces propagatedinfluence

DiffusionIterations: the number of passes per update


## 6. Debug visualisation

Rendering is separated into two functions:

DrawGraphConnections():  draws graph edges once after generation (lines are persistent)

DrawGraphNodes(): draws temp spheres coloured according to the current node influence. This is called after diffusion updates

The node colour is derived by normalising influence against the max influence in the graph and adding from blue to red, with red being strongest influence and blue is no influence

This avoids remaking every graph connection on every influence update
It also means connections can be redrawn only when graph topology or edge state changes

## 7. Ownership and references

The manager owns the graph object
The NPC reads the graph through the manager's public getter, GetNavigationGraph()Influence source components are attached to actors and discovered by the manager at runtime

The is no separate graph instance for each NPC
All agents read the same shared graph and influence field but later design will introduce per-agent fields or traversal-specific views
