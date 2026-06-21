# Third-Party Material

The MIT license in this repository applies only to material owned by the Folly author. Third-party components retain their own licenses.

## SDL

The tree contains SDL 1.2-era headers, import libraries, and DLLs under `cpp/Game/SDL` and `cpp/Bin`.

The bundled headers state that SDL is available under the GNU Lesser General Public License version 2.1 or later. Before public release, the exact binary version and corresponding license/source obligations should be verified.

## SDL_ttf

The tree contains SDL_ttf 2.0.11-era headers and binaries. Its header includes the zlib-style SDL_ttf license notice. That notice must remain with source distributions.

## FreeType and zlib

`libfreetype-6.dll` and `zlib1.dll` are bundled as transitive SDL_ttf runtime dependencies. Their exact versions, licenses, and required notices need verification.

## Verdana

`cpp/Bin/verdana.ttf` is a Microsoft font and is not project-owned. It should be removed from the public repository and replaced with a font whose redistribution license permits bundling.

## Historical executables

The repository contains executables built in 2013 and 2025. These binaries incorporate or depend on third-party libraries. Public releases should preferably build from source and attach only binaries whose dependency and redistribution status has been checked.

## Project assets

The bitmap tiles, sprites, configuration, and map files appear to be part of the Folly project. As sole project author, Mirek Marcinkowski licenses project-owned assets under the repository license. Any asset later found to originate elsewhere must be removed or documented separately.
