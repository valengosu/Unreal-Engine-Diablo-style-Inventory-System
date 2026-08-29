## Demo Video

[![Watch the video](https://img.youtube.com/vi/AdfbYOzohe4/0.jpg)](https://youtu.be/AdfbYOzohe4)

# Diablo 2-style Multiplayer Inventory System

A server-authoritative multiplayer inventory and equipment system built in Unreal Engine C++, with a focus on state ownership, efficient replication, and clean separation between gameplay state and presentation.

**The project addresses several practical engineering problems common to multiplayer inventory systems**:

- Maintaining server authority over inventory state without coupling gameplay logic to the UI.
- Synchronizing item-level changes efficiently instead of replicating the entire inventory state.
- Managing multi-cell item placement and transitions between inventory and equipment states.
- Keeping item definitions data-driven and independent from runtime presentation.
- Isolating runtime character-preview resources between multiplayer clients.

## Key Design Decisions

**Server-authoritative state**  
Inventory operations such as pickup, drop, movement, and equipment changes are processed by the server, keeping gameplay-critical state under server authority.

**Incremental replication**  
Inventory state uses `FFastArraySerializer` to replicate item-level changes as deltas, with replication callbacks driving corresponding presentation updates on clients.

**Gameplay / presentation separation**  
Replicated inventory state is owned by gameplay-side components and data structures, while UMG is responsible for interaction and visualization rather than acting as the source of truth.

**Data-driven item definitions**  
Items are defined through `UPrimaryDataAsset`, separating reusable item configuration from inventory logic and presentation.

**Per-client character preview**  
The avatar preview uses runtime RenderTarget and Material Instance resources, preventing presentation resources from being unintentionally shared between multiplayer instances.

## Features

- Diablo-style multi-cell grid inventory
- Drag-and-drop item movement
- Equipment slots and equipment visualization
- Multiplayer pickup and drop
- Server-authoritative inventory operations
- FastArray delta replication
- Owner-only inventory synchronization
- Data-driven item definitions
- Runtime character preview
