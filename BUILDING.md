# Building Folly

## Expected environment

- Windows
- Visual Studio with Desktop development with C++
- `v145` platform toolset
- `Win32` target

The project is not currently configured for x64, Linux, or macOS.

## Build steps

1. Open `cpp/Folly.sln`.
2. Select `Debug | Win32` or `Release | Win32`.
3. Build the `Folly` project.
4. Run from `cpp/Bin`, because the program loads `Folly.cfg`, map files, images, and the font through relative paths.

The Debug configuration writes `cpp/Bin/Folly-Debug.exe`.

## Runtime data

`cpp/Bin/Folly.cfg` currently specifies:

```ini
[Folly]
FontFile=verdana.ttf
TerrainFile=World.map
Wolfs=20
```

The program expects:

- a TrueType font named by `FontFile`;
- the map named by `TerrainFile`;
- bitmap sprites and terrain tiles under `images`;
- SDL, SDL_ttf, FreeType, and zlib runtime DLLs.

## Known issues

- The project is tied to old 32-bit binary dependencies.
- Release output and settings have received less reconstruction testing than Debug.
- The old program uses relative paths and assumes its working directory is `cpp/Bin`.
- The bundled Verdana file should be replaced with a redistributable font before public release.
- The project file and source still contain legacy conventions and deprecated APIs.

When reporting a build result, include the Visual Studio version, platform toolset, configuration, architecture, and any dependency replacements.
