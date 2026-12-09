# NPC Navigation Using the Diffusion Field

## 1. Navigation model

The NPC doesnt ask Unreal to calculate a complete A* route to the influence source
Instead, it uses the diffusion graph to choose a local waypoint to movve to next

The NPC: 
1. Finds the graph node closest to its current position
2. Reads that node's connected neighbours.
3. Selects a valid neighbour whose influence is greater than the current node's influence
4. Requests movement to the selected neighbour's world position through its AI Controller. 
5. Repeats the process 

Unreal AI Controller and NavMesh perform the physical movement to the selected waypoint
Diffusion chooses the waypoint then Unreal own  movement system carries the character there

## 2. ADiffusionNPC

The NPC is an ACharacter so it can use Character Movement and an AI
Controller.

The established class contains these settings:

Settings

DiffusionManager: ref to the manager that owns the shared graph

NavigationUpdateInterval: time between navigation decisions. initial value 0.5 seconds


AcceptanceRadius: distance at which the movement request considers the waypoint reached; initial value 30

MinimumInfluenceDifference: min improvement needed before choosing a neighbour to move to; initial value 0.001


CurrentTargetNodeID: remembers the current waypoint to avoid repeatedly issuing the same request over and opver



The constructor configures AI for actors placed in the world or spawned at runtime and uses AAIController as the controller class


## 3. Navigation functions

### FindClosestNode()

Searches the graph nodes and returns the index of the node closest to the NPCs current world position
any bllocked nodes are skipped
this is a linear search through the node array and is suitable for the current small test graph but a diferent structure might ben needed or adjysted for larger graphs

### FindBestNeighbour(CurrentNodeID)

Reads the current node's NeighbourNodeIDs, skips invalid or blocked neighbours, and chooses the neighbour with the highest influence
The chosen node must exceed the current node influence by the MinimumInfluenceDifference
If no neighbours meet that requirement then the function returns INDEX_NONE

### UpdateDiffusionNavigation()

This function coordinates nav decision:

1.  Checks that the manager and controller are available
2.  Finds the closest graph node
3.  Finds the best higher-influence neighbour
4.  Avoids resubmitting the same target node
5.  Gets the selected node world position
6.  Calls AAIController::MoveToLocation() with the waypoint and acceptance radius
7.  Stores the target node when the request isnt rejected

The function is called immediately at BeginPlay and then repeatedly using a timer



## 4. Setting up an new type of NPC Blueprint

1.  Compile the C++ project
2.  In the Content Browser, create a Blueprint Class
3.  Search for DiffusionNPC as the parent class
4.  Name the Blueprint 
5.  Open it and configure its mesh, capsule and movement settings as needed
6.  Place it on the NavMesh in the level
7.  Select the placed NPC instance
8.  Assign the level's DiffusionManager actor to its DiffusionManager property
9.  Ensure the level has a valid NavMesh covering the NPC and its waypoint region

Note: if NPc is placed and disrupts the navmesh then spawn slightly avove the navmesh instead

The manager ref is an instance reference
Assign the manager actor in the level, not the class asset

## 5. Test procedure

Use a simple flat test area first:

1.  Generate the graph and confirm that nodes and edges appear
2.  Place one stationary influence source at one end of the area
3.  Place one NPC at the other end
4.  Confirm the NPC has an AI Controller
5.  Press P in the viewport to inspect and check the green NavMesh overlay
6.  Play the level
7.  Observe whether the NPC moves from waypoint to waypoint towards an increasing influence
8.  Move the source and check whether the NPC changes its next waypoint after the field updates

The initial test should use one source to staRT with


## 6. Current limitations

### Plateaus and local maxima

The NPC only selects a neighbour with a higher value
If no neighbour is high enoguh in value, it stops
This can happen at a plateau, local maximum, a disconnected region of the navmesh/graph or a location where the field is too weak

### Combined source field

The NPC follows the combined influence field and deosnt  currently select or track a  particular kind of source 

### Repeated waypoint decisions

The NPC remembers its current target node
 More robust handling should consider movement completion, failed path requests, a target that becomes invalid, and to check whether the NPC is stuck (can possibly reverse movements or find alternatve path)

### Waypoint movement still uses NavMesh

MoveToLocation() uses Unreal own AI path following to reach each selected waypoint
This prototype therefore demonstrates diffusion-guided waypoint selection, not  a replacement for Unreals own navigation system

### Graph and node identifiers

The current implementation assumes node IDs correspond to array indices
Keep graph construction consistent with this assumption or add an explicit lookup map before changing node storage

## 7. future improvements

-   Explicit target-source selection and source identity
-   A robust path/gradient following routine that handles plateaus
-   Movement completion and failure callbacks
-   detection for when stuck and recovery
-   Edge blocking and dynamic topology update
-   Agent specific traversal constraints
-   Separate influence channels for scent types, objectives or other kinds of stimuli
-   A comparison against standard NavMesh pathfinding, A* and Dijkstra using consistent test scenarios (already covered in mcmillan, hart, chalmers)
