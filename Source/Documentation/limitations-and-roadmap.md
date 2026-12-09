# Known Limitations and Development Roadmap

## Current prototype

The current project demonstrates a complete basic loop:

1.  Sample walkable space from a NavMesh
2.  Build a graph
3.  Add influence from world actors
4.  Diffuse the combined field
5.  Let an AI character select higher-influence neighbouring nodes
6.  Use Unreal AI movement to reach the selected waypoint



## Known limitations

### 1. Source identity is not retained in the combined field

The manager adds contributions from all enabled sources into one SourceStrength value per node
The diffusion simulation produces one combined Influence value

As a result an NPC cannot currently ask for the field from a particular source
It jus follows the combined field

to add: introduce source identifiers and either separate fields per source or a target-selection mechanism that can construct/query a field associated with a chosen source

### 2. Gradient following can stop

The current NPC selects only neighbours with higher influence than its current node
it can fail on plateaus, local maxes or poorly connected graph regions

To add: robust gradient navigation, local search, plateau handling, source reachability checks and recovery behaviour (when blocked by wall, gap etc)

### 3. Graph topology is mostly static

The graph is generated from the NavMesh at startup
The current dynamic update refreshes source contributions
it doesnt rebuild graph topology whenever the environment changes

To add: mark nodes and edges blocked, update connections
when obstacles change, and redraw the static connection visualisation only when graph topology changes.

### 4. Traversal capabilities arent added yet

The current NPC uses the shared graph and ordinary NavMesh movement
It doesnt yet represent different agent abilities such as climbing, jumping, flying or squeezing through restricted passages

To add; annotate nodes and edges with traversal requirements and let each agent filter connections according to its capabilities

### 5. Performance will need further work at scale

The current source sampling approach iterates actors and graph nodes
The NPC's nearest-node lookup also scans the graph
These approaches may become expensive at larger scales

To add: spatial indexing, source-to-node influence bounds, batched updates, reduced update rates where appropriate, and efficient endering such as instanced meshes or a dedicated debug renderer

### 6. Diffusion parameters need evaluation

The current update rule re-adds source strength on every diffusion iteration and applies a neighbour-average propagation with decay
Behaviour depends on update interval, iteration count, graph connectivity and source configuration

To add: define the desired mathematical model, test numerical stability and normalisation, and compare behaviour under controlled conditions

## Firther development sequence

1.  xplicit target source selection: make an NPC choose which source it is pursuing

2. Reliable arrival and recovery: detect arrival, failed movement, stale targets and being stuck

3. Gradient/path robustness: address plateaus and local maxes
4. Dynamic graph changes: blocked nodes and edges, graph updates and visual refresh

5. Multiple influence channels: distinguish scent, objectives, threats or other stimuli
6. Agent-specific traversal: support asymmetric movement capabilities
7. Performance scaling: profile larger graphs, more sources and more agents
8. Evaluation and comparison: compare route quality, response to moving sources, update cost and robustness against A*, Dijkstra and standard NavMesh pathfinding


## Suggested evaluation measures for later

Record: 
- graph generation time
- node and edge counts
- diffusion update time
- source sampling time
- navigation decision time
- total NPC travel distance
- time to reach the destination
- number of waypoint changes
- failure rate in environments with obstacles or changing sources
- response time after a source moves
- performance as graph size, source count and NPC count increase

wil use repeatable test layouts and consistent starting/target positions when comparing approaches
