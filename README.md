## Demo Video

[![Watch the video](https://img.youtube.com/vi/AdfbYOzohe4/0.jpg)](https://youtu.be/AdfbYOzohe4)

# Diablo 2-style Multiplayer Inventory System

A multiplayer inventory system built with Unreal Engine C++.

Inspired by Diablo 2-style grid inventory design, featuring replicated inventory state, drag-and-drop interaction, equipment slots, and runtime avatar preview rendering.

## Features

- Grid-based backpack system with multi-cell item occupancy
- Equipment slots with item type validation
- Drag-and-drop item movement
- Server-authoritative inventory operations
- Multiplayer replication using `FFastArraySerializer`
- Owner-only inventory synchronization
- Data-driven item definitions using `UPrimaryDataAsset`
- Runtime avatar preview using `SceneCaptureComponent2D`
- Dynamic RenderTarget and Material Instance creation for multiplayer support

## Networking

Inventory operations are fully server-authoritative.
Client actions such as pickup, drop, and drag are sent through Server RPCs, while inventory state is synchronized using FastArray replication callbacks.
