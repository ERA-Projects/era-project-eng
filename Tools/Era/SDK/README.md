# ERA SDK: structure and usage

The Russian and English editions use the same files and directory layout. Add `Tools/Era/SDK` to the compiler include path.

## File tree

```text
SDK/
├── EraPluginsAPI/       # ERA Project plugin APIs
├── H3API/               # Win32 H3API single header and license
├── JSON/                # ERA JSON adapters, schemas, tables and bundled JSON library
├── Objects/             # Shared object limits required by object APIs
├── WoG/                 # WoG declarations (when included in the edition)
├── Examples/            # C++ and Delphi sample plugins
├── ERM/                 # ERM trigger reference
├── era.h / era.cpp      # ERA runtime API for C++ plugins
├── era.pas              # ERA runtime API for Delphi plugins
├── eramap.h / eramap.cpp # Map-editor API
├── eraModList.hpp       # Optional mod-list API
├── PluginAPIs.md        # Plugin setup and API notes
└── README.md            # This file
```

## How parts fit together

- `H3API/H3API.hpp` supplies Heroes III types, structures and Patcher hooks. Define `_H3API_PATCHER_X86_` before including it when a plugin uses Patcher.
- `era.h` declares the ERA runtime functions and types; compile `era.cpp` into plugins that use its implementation. Use `era.pas` for Delphi plugins.
- `EraPluginsAPI/` contains the plugin interfaces distributed with the build. Include only APIs the plugin uses. Runtime Services declarations that depend on H3API/Patcher require H3API to be included first.
- `Objects/` contains shared declarations required by object API headers. Keep it alongside `EraPluginsAPI/`.
- `JSON/` contains ERA JSON helpers and schemas used by the API headers. Keep it alongside `EraPluginsAPI/`; headers refer to it relatively.
- `eramap.*` is for map-editor plugins. `eraModList.hpp` is optional and intended for mod-list integration.
- `Examples/` contains minimal plugin examples. `ERM/triggers.txt` is a trigger reference.
- `WoG/` is needed only for plugins that use WoG declarations.

`PluginAPIs.md` has setup instructions and a runtime example. The optional Help Dialog API is maintained with plugin sources and is not part of the base SDK.
