# Folly

Folly is a small personal C++ game and pathfinding experiment originally written in 2002–2003. It uses SDL 1.2-era APIs to render a tile world where a player-controlled character moves through terrain while wolves navigate toward it using A*.

This repository preserves the original project and the later work required to build it with a modern Visual Studio toolchain. It is published as personal software archaeology, not as a modern game framework.

## What it demonstrates

- a 2D tile-based world;
- A* graph search and path reconstruction;
- threaded pathfinding;
- terrain costs and excluded terrain types;
- autonomous walkers pursuing a moving target;
- sprite loading and color-key transparency;
- camera tracking over a larger world surface;
- SDL event handling and frame limiting;
- bitmap terrain assets and map-file loading;
- simple text rendering through SDL_ttf.

Left-clicking a traversable location sends the main character there. The wolves continually recalculate paths toward the character while avoiding water.

## History

Most original source files date from 2002 and 2003. The project was revisited in 2013 and reconstructed for current Visual Studio tooling in 2025.

The code is exclusively authored and maintained by Mirek Marcinkowski, apart from the third-party libraries and runtime files identified in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

See [HISTORY.md](HISTORY.md) for the longer timeline.

## Repository status

- Historical personal project.
- Windows and 32-bit (`Win32`) only.
- Visual Studio project currently targets the `v145` toolset.
- Uses SDL 1.2 and SDL_ttf 2.0.11-era interfaces.
- Contains legacy C++, raw pointers, old threading APIs, and known leaks.
- Not expected to be portable or production-ready.

## Layout

```text
cpp/
  Game/
    Astar/        Pathfinding implementation
    SDL/          SDL wrappers, headers, and legacy libraries
    StrClasses/   Older string/tree utility experiments
    Terrain/      Tile world and graph data
    Walker/       Moving agents and navigation
  Bin/            Historical runtime files, maps, and bitmap assets
  Folly.sln       Visual Studio solution
  Folly.vcxproj   Reconstructed Visual Studio project
```

## Building

See [BUILDING.md](BUILDING.md).

## Licensing

Project-owned source and assets are released under the MIT License; see [LICENSE](LICENSE).

Third-party headers, libraries, DLLs, and the currently bundled Verdana font are not covered by that license. The repository should not be made public until [PUBLIC_RELEASE_CHECKLIST.md](PUBLIC_RELEASE_CHECKLIST.md) is complete.

## Contributing

Bug fixes, build restoration, dependency cleanup, documentation, and carefully separated modernization experiments are welcome. See [CONTRIBUTING.md](CONTRIBUTING.md).
