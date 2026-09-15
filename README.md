# Mini2D Game Engine

A minimal 2D game engine built from scratch in C++ using SDL2.

The project focuses on understanding the core architecture behind a simple game engine, including the game loop, entity lifecycle management, input handling, rendering, basic physics, collision detection, scene management, and resource caching.

The engine is used to implement a playable Flappy Bird–style game.

## Highlights

* Built a custom game loop using delta time
* Implemented an Object / Entity architecture for separating data and behavior
* Implemented dynamic creation and destruction of game objects through a templated Object Manager
* Separated input, rendering, physics, scene, and resource management into independent systems
* Implemented basic velocity-based movement and gravity
* Implemented AABB collision detection
* Implemented scene transitions between gameplay and game-over states
* Implemented texture loading and caching with SDL2_image
* Used CMake and vcpkg for dependency management and builds

## Tech Stack

| Category              | Technology |
| --------------------- | ---------- |
| Language              | C++17      |
| Graphics / Windowing  | SDL2       |
| Image Loading         | SDL2_image |
| Font Rendering        | SDL2_ttf   |
| Build System          | CMake      |
| Dependency Management | vcpkg      |

> This project is intentionally designed as a small experimental engine prototype rather than a production-ready game engine.

## Architecture Overview

The engine follows a simple update-driven architecture centered around the game loop:

```text
Input → Update → Render
```

At a high level, the runtime is organized as:

```text
Game Loop
│
├── Input System
│   └── Collects and processes user input
│
├── Scene System
│   └── Manages the active game state and scene transitions
│
├── Entity / Object System
│   └── Manages game objects and their lifecycles
│
├── Physics System
│   └── Handles movement, gravity, and AABB collision detection
│
├── Render System
│   └── Draws textures and game objects through SDL2
│
└── Image System
    └── Loads and caches texture resources
```

The overall design separates game data, game logic, and rendering responsibilities so that individual systems can remain relatively independent.

The project follows the core idea:

> **Game Engine = Data + Update + Render**

## Object and Entity Model

The engine separates object data from object-specific behavior.

### Object

`Object` is the base data container for shared game object state, including:

* Position
* Velocity
* Render size
* Texture
* Collision volumes

Objects that only need to exist as data do not need to implement their own update logic.

### Entity

`Entity` extends `Object` with behavior and lifecycle management.

Each `Entity` provides its own:

```cpp
update(float dt)
```

implementation and maintains an `alive` state that determines whether it should remain active in the game.

This separation avoids turning the base object class into a single class responsible for every type of game behavior.

### ObjectManager

Game objects are managed through a templated `ObjectManager<T>`.

The manager:

* Stores objects directly in a `std::vector<T>`
* Creates objects in place using variadic templates and perfect forwarding
* Updates all managed objects
* Removes objects whose lifecycle has ended
* Provides access to the managed object collection

The lifecycle flow is:

```text
Spawn
  ↓
Update
  ↓
destroy()
  ↓
alive = false
  ↓
removeDead()
  ↓
Removed from ObjectManager
```

This provides a simple ownership and lifecycle model for dynamically created game objects without requiring a separate manager implementation for each object type.

## Core Modules

### Window

The `Window` class provides a small wrapper around SDL2 window creation and destruction.

Its responsibilities include:

* Initializing SDL video
* Creating the application window
* Providing access to the underlying `SDL_Window`
* Destroying the window during cleanup

The class keeps SDL-specific window management separate from the rest of the engine.

### Input System

The `InputSystem` encapsulates keyboard input handling through SDL2.

It maintains keyboard state across frames and provides three input queries:

* `isKeyHeld()` — checks whether a key is currently held
* `isKeyPressed()` — detects a key pressed during the current frame
* `isKeyReleased()` — detects a key released during the current frame

It also processes SDL quit events and exposes the result through `quitRequested()`.

### Render System

The `RenderSystem` manages the SDL2 renderer and the rendering pipeline.

Its responsibilities include:

* Creating an accelerated SDL2 renderer
* Clearing the render target each frame
* Drawing object textures using their position and render size
* Presenting the completed frame
* Shutting down the renderer

The renderer is also exposed to other systems that need to interact directly with SDL2 rendering resources.

### Physics System

The `PhysicalSystem` provides basic physics functionality for game objects.

It currently handles:

* Velocity-based movement using delta time
* Gravity
* AABB collision detection

Collision detection operates on the collider volumes attached to objects and supports collider position offsets relative to their parent objects.

The system is intentionally simple and focuses on the basic physics required by the game.

### Scene System

The Scene System provides an interface for representing different game states.

`IScene` defines the common interface for scenes, including:

* `update()`
* `render()`
* `reset()`
* Scene status
* Scene ID
* Next scene

`SceneManager` keeps track of registered scenes and the currently active scene.

When a scene reports a `Finished` state, the manager resets the current scene and switches to the scene returned by `nextScene()`.

This allows the game to transition between states such as gameplay and game-over without placing all game logic inside a single scene.

### Image System

The `ImageSystem` handles texture loading and caching using SDL2_image.

Its responsibilities include:

* Initializing PNG image support
* Loading images from disk
* Converting `SDL_Surface` data into `SDL_Texture`
* Caching textures using string IDs
* Retrieving cached textures
* Unloading individual textures
* Clearing all loaded textures during shutdown

The texture cache prevents the same image from being loaded repeatedly when multiple objects use the same resource.

## Game

The engine is currently used to implement a Flappy Bird–style game.

The game demonstrates how the engine systems work together:

```text
Input
  ↓
Player Update
  ↓
Physics
  ↓
Collision Detection
  ↓
Scene State
  ↓
Rendering
```

The game includes:

* Player movement
* Gravity
* Pipe spawning and movement
* Collision detection
* Score tracking
* Gameplay and game-over scenes
* Texture-based rendering
* Basic UI text rendering

## Project Scope

The engine intentionally focuses on a small and complete feature set.

### Included

* 2D rendering
* Input handling
* Entity and object management
* Basic physics
* AABB collision detection
* Scene management
* Texture resource caching
* A playable example game

### Out of Scope

* 3D rendering
* Complex rigid-body physics
* Scripting systems
* Multithreading
* Advanced rendering effects
* Shaders and lighting

The goal is:

> **Small and complete, rather than large and complex.**
