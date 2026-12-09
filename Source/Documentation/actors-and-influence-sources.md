# Actors and Influence Sources

## 1. Influence source

An influence source is an actor in the level that contributes a value to
nearby nodes in the diffusion graph
It carries a source compononent which describes how strong its influence
is, how far that influence reaches and whether its currently enabled

The manager discovers these components and translates their world-space
position and settings into graph-node contributions

This component-based approach allows the same influence behaviour to be
added to many different actor types without making each actor implement
its own diffusion logic

## 2. UInfluenceSourceComponent

The component's established properties are:

InfluenceStrength: magnitude of the source contribution

InfluenceRadius: the max distance at which the source affects graph nodes

bEnabled: allows the source to be switched on or off



The component is attached to an actor in the level or to
an actor spawned at runtime

### Adding a source to an actor

The source's position is taken from its owning actors current world
location in the manager implementation. if the acor is moved the source
contribution will be sampled at its new position during the next manager
update.


## 3. How manager samples a source

During RebuildInfluenceSources() the manager:

1.  resets every node's SourceStrength to zero
2.  Iterates actors in the world and looks for a UInfluenceSourceComponent on each actor
(skips actors whose component is disabled, has no usable radius, or has no usable strength)
3.  Gets the actor's current location
4.  Measures the distance from that location to each graph node
5.  Adds a distance-weighted contribution to nodes within the source radius

The established linear falloff is

const float Falloff = 1.0f - (Distance / Radius);
Node.SourceStrength += Strength * Falloff;


At the source centre, the contribution is at max
As distance approaches the radius, the contribution approaches zero
Nodes outside the radius wont erecieve any contribution.

### Overlapping sources

Node.SourceStrength += Strength * Falloff

Therefore, two sources affecting the same node combine rather than overwrite each other
A stronger source contributes proportionally more than a weaker source, assuming the same distance and settings
This scales so two soruces of strength 1 and 2 have same effect as two sources of strength 5 and 10

This is the collaborative aspect of the current field: multiple actors contribute to one shared set of node values

## 4. Example level setups

### A. Stationary destination or point of interest

Use this for a destination that should attract an NPC

1.  Place an actor or suitable Blueprint at the desired destination
2.  Add InfluenceSourceComponent and set bEnabled to true
3.  Give it a positive strength and a radius large enough to cover a useful portion of the graph

The NPC can then follow the resulting field, provided the field has a usable gradient from its starting location

### B. Moving source

Use this for a moving character, player, moving objective or other actor

1.  Add InfluenceSourceComponent to the moving actor
2.  Ensure dynamic source updates are enabled on the manager
3.  Move the actor during play
4.  The manager samples its new position at the next influence update

The previous field is retained, so the old trail fades over subsequent updates
The component itself doesnt need to tick to move the source since the manager performs the periodic sampling

### C. Multiple sources

Add components to multiple actors thenn each enabled source is sampled
independently and contributes to the same graph
any overlap results in additive source strength before the diffusion iterations run

## 5. adjusting source behaviour

Stronger attraction / stronger field contribution: increase InfluenceStrength
                   
Influence covers a larger area: increase InfluenceRadius

Temporarily remove a source: set bEnabled to false

Moving source updates more frequently: reduce manager InfluenceUpdateInterval

Old influence fades more quickly: adjust diffusion decay and update settings together


DecayRate is applied during each iteration, not as a simple fade parameter elasping over time
Its  effect also depends on the number of iterations and update interval

## 6. Source versus destination

An influence source is not yet a formal destination object in the
navigation API. It contributes to a shared scalar field. The current NPC
follows the increasing value of that field.

With multiple sources, the NPC does not currently know which actor
produced a particular part of the combined influence. It follows the
combined field, which may lead it towards a region where several sources
reinforce one another.

If an NPC must pursue a specific actor, the next architectural extension
should identify sources and maintain a field or destination association
for the selected target. Do not assume that a single combined scalar
field can always identify the source responsible for a value.
