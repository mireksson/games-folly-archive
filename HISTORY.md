# Project History

## 2002–2003: original development

Folly began as a personal C++ experiment in tile worlds, pathfinding, autonomous movement, and SDL rendering.

Surviving source timestamps place major pieces in 2002:

- string and tree structures from April–June 2002;
- the priority queue and A* work from June–December 2002;
- map, camera, sprite, terrain, and walker code from September–December 2002.

Visual Studio 6 project files were last touched in September 2003.

## What the experiment became

The program loads a bitmap tile set and a map, places a controllable character in the world, and spawns wolves. Clicking a valid destination starts an A* search for the character. Wolves continuously navigate toward the character while excluding water tiles.

Although small, the project combines several subjects that were useful to explore together:

- graph representation of terrain;
- path costs and excluded node types;
- asynchronous A* searches;
- movement interpolated between tile destinations;
- camera and sprite composition;
- configuration and map-file parsing.

## 2013: project-file update

The repository contains executables and solution metadata associated with a 2013 revisit. Some graph and utility files also carry 2013 modification dates.

## 2025: reconstruction

The project was imported into Git and reconstructed for a current Visual Studio environment:

- Visual Studio project files were upgraded;
- SDL headers and libraries were reorganized;
- source folders were cleaned and regenerated;
- frame timing and vector-based movement were adjusted;
- the current `v145` project was made buildable on the maintainer's machine.

The reconstruction retains the old architecture rather than rewriting Folly as a new application.

## 2026: archival public release

The repository is being prepared as a public personal archive. This includes normalizing directory casing, documenting third-party material, removing local machine paths, and separating project-owned work from redistributable dependencies.
