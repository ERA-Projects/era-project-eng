### Version 2.309

#### WoG:
- fixed an issue where the "erm_hooker.era" plugin incorrectly passed the index of named functions;


### Version 2.308

- hotfix


## ⚠️ Compatibility warning for mod authors — ERA Project 3.0.0

**ERA Project 3.0.0 is in active development. All WoG objects and WoG scripts are being rewritten for this release. Mod authors who rely on them will soon need to adapt their mods to the new implementations.**

### Version 2.307

#### WoG — map setup and pre-battle decisions in multiplayer

- Updated `ERA_RuntimeServices.era` to 1.0.1-rc1. Scripts can now collect several settings in one dialog. For example, a map author can add one button for garrison density and another for replacement rules. Each button calls its own ERM function and shows the current setting on the right. With only one entry, the plugin calls its function directly.

| ERM export | Usage |
| --- | --- |
| `Erm_ButtonListBegin`, `Erm_ButtonListAdd` | Start a list and add a caption, callback and status text under a unique positive tag. |
| `Erm_ButtonListSetCaption`, `Erm_ButtonListSetText` | Update the button label or the text beside it while the dialog is open. |
| `Erm_ButtonListSetValue`, `Erm_ButtonListGetValue` | Store up to eight integers per tag in slots 0–7. Read the choices before ending the session. |
| `Erm_ButtonListShow`, `Erm_ButtonListEnd` | Show the list, then release it. Show returns 1 on confirmation or direct invocation, 0 on cancellation, −2 for an empty list and −1 on error. |

- Added a way to ask the defending player for a decision before battle data is sent. Both peers register the same tag with `Erm_RegisterBattleChoice` at `OnStartOrLoad`. The attacker calls `Erm_RequestBattleChoice` in `OnBeforeBattleBeforeDataSend` with the player colours, hero IDs and one script-defined integer. The callback on the defending side writes the answer to `x3`. Only one request can be pending at a time, with a 120-second limit. A timeout, an error or a change to the defending army returns −1.
- `Erm_ClearMapVision` clears explored terrain for the players selected by a colour bitmask on both map levels.
- `Erm_WogificationNetworkRole` lets scripts check which peer prepares the map. In network games, `Erm_ReplaceObject` now returns −3 before changing the map if called outside the host's replacement phase. Stop the pass on a negative result. Zero means the candidate was rejected before removal.

#### WoG — random maps and plugin API

- Updated `RMG_CustomizeObjectProperties.era` to 2.7.2. Fixed starting hero selection and portrait previews with extended hero tables. Random maps check campaign status, game edition and the map's hero mask. Authored scenarios can explicitly allow campaign heroes. The selection API ignores the four padding bits after the original 156 heroes.
- `HeroSelectionAPI.hpp` lets a mod register a table provider with `RMG_RegisterHeroTablesProvider` and read the active tables with `RMG_GetHeroTables`. A provider can supply hero and class counts, owners, hiring masks, hero instances and a per-player selection check. Without a provider, RMG uses the game's tables. Unregister the provider before unloading its DLL.
- RMG publishes `ERA.Services.ObjectCatalog.v1` through `ObjectDefinitionsAPI.h`. Mods can distinguish original and added objects by type and subtype, enumerate additions, look up a name and settings page, and request a preview. The caller owns the preview. The settings dialog now links to the [object properties customizer](https://era-projects.github.io/object-properties-customizer/).
- `GraphicsAPI.h` adds `ERA.Services.Graphics.MemoryDef.v1` in `ERA_RuntimeServices.era`. With `GetMemoryDefApi()`, a plugin can build a named DEF in memory from equal-sized `H3LoadedPcx16` images, using cyan for transparency. Retain the DEF with `IncreaseReferences` while a dialog uses it and release it with `Dereference`. `remove` and `clear` skip resources still in use.
- `DialogScrollbarAPI.hpp` adds `SetScrollbarInteraction` and `UpdateScrollbarPanel`. A dialog can limit wheel input to the panel under the cursor, respect disabled controls and let an active drag finish. ERA Help and the combat health bar settings now use these checks.

#### WoG — wogification SDK and adventure map objects

- **For mod authors.** `WogificationAPI.h` now declares the `Options_Wogify*` interface of `ERA_OptionsMenu.era`. Check for the provider and its exports before use. The SDK includes the declarations, but this build does not ship the menu plugin. Mods using the former `RMG_Wogify*` exports need to update their lookup.
- The API can filter sources and targets by group, map kind and level, track limits and weights, and run an ERM initializer after placement. Separate passes cover monsters and artifacts. Scripts can identify quest stacks, filter creature and artifact tiers and decide per spell level whether to keep scrolls or replace them with chests or gold. Runtime Services checks placement geometry.
- `WogificationMenuAPI.h` describes how an external editor can read objects and group rules, check a source and target for compatibility and save the enabled targets. `ReadGroup` takes editor overrides into account. The caller supplies the buffers.
- `Objects_WoGObjectsExtender.era` now includes native visit handlers for 23 WoG subtypes, including the Battle Academy, Market of Time, Adventure Cave and Emerald Tower. The plugin recognizes both the original type 63 and the separate type 141. The regular Pyramid (`63/0`) keeps its original behaviour.
- To avoid granting a reward twice, check `wog_objects.native.plugin_handles.<type>.<subtype>` before running a custom visit script. A value of 1 assigns the visit to the plugin, 0 to ERM. For example, setting `wog_objects.native.plugin_handles.63.51` to 0 gives the old Market of Time to ERM independently of `141/51`. Scripts for type 141 need their own trigger.

#### WoG — battles and interface

- Hiding quick combat animations now preserves the player's spellcasting preference. AI-controlled armies can still cast spells. Improved pre-battle saving when several plugins intercept the same battle call.
- Separated cosmetic and AI evaluation rolls from combat rolls. Opening a preview or evaluating an action no longer advances the random sequence used for damage, morale, luck and spell effects. Combat fixes now identify the acting stack even when it differs from the selected stack.
- Fixed PvP chat display, WoG month generation and the display of AI teleportation through fog of war. Town bonus messages now use the town status panel.

#### Mods and scripts

- **Advanced Classes Mod** has moved out of the base distribution and the full profile. To continue a saved game that uses it, install the mod through the Heroes Launcher Mod Browser or download it from the [mod repository](https://github.com/PerryR-1971/Advanced-Classes-Mod).
- Updated **Difficulty Mod** to 1.2. Progressive Difficulty now applies both scheduled increases even when the AI moves first. Changing settings during a game rejects days already underway and preserves confirmed AI settings when opening the neutral army panel.
- Fixed Mixed Neutrals applying growth retroactively above 4,000 creatures. Doubling a stack during play no longer triggers weekly growth or upgrades. AI Recover Losses restores half the losses against neutrals, rounded up, only for surviving stacks. AI commanders retain their base damage before Payday.
- Fixed Battle Reward chances at 0% and 100%. Skipping a rare reward or receiving an unusable spell now grants experience. Disabled creature banks no longer contribute reward points.
- **Secondary Skills Scrolling** now uses the number of visible slots to calculate pages and rotates the full skill list. **WoG Scripts** keeps hidden skills in order when merging Warfare skills. Map authors can adjust the daily Estates bonus with `WOG_109_ADDITIONAL_GOLD_PER_100000_EXP` in place of `v2333`. The default is 100 gold per 100,000 experience at Expert level.
- **Game Enhancement Mod** now uses the same entrance as the game's mouse-over hint when several objects overlap. Fixed hints for spells and skills already learned and added neutral stack checks on `OnCheckNeutralStacks` and at the start of each day after day one.


### Version 2.306

#### WoG — main-menu background and rendering

- Updated `Interface_MainMenuAPI.era` to 2.5.0. Added the `era.main_menu.background.resize.enabled` option (off by default in the supplied settings). When enabled, it proportionally fits the complete image into the background canvas with a cached bicubic resize; when disabled, it preserves the image's native scale and center-crops overflow. Both modes center the image and fill uncovered areas with black.
- Main-menu layout bounds now account for the black padding around the background canvas. Menu panels, logos and titles, as well as Assembly version labels, align with those bounds.
- Modal dialogs over an enlarged menu canvas now shade the uncovered area around the dialog. After the dialog closes, the menu is recomposed and redrawn to prevent stale background artifacts.

#### WoG — random-map settings

- Updated `RMG_CustomizeObjectProperties.era` to 2.7.0. Generated subtype data now uses compact per-object-type offsets instead of reserving space up to one global maximum, reducing wasted memory for sparse subtype ranges.
- Object previews in the random-map settings dialog now reuse images from a cache keyed by DEF name, render size and color depth. The cache is released when the dialog closes, avoiding repeated image creation.
- Improved Patcher and HD Mod integration. RMG now preserves the shared hook chain when handling map-selection and network messages, and adds HD-specific support for a newer recognized HD_WOG build. RMG's own handlers remain active with unsupported HD builds; HD-specific features require a supported build.
- Added a localized hover hint for the Remember Settings option. Its click handling now allows the game's native map-selection processing to continue.

#### Other plugin fixes

- Updated `Assembly_MainPlugin.era` to 1.14.3. Assembly version labels now follow the padded main-menu background bounds.
- Updated `ERA_HelpDialog.era` with category-caption spacing and dialog-shadow fixes. It now connects to ERA during initialization and saves help-session settings.


### Version 2.305

#### WoG — ERA Help and mod integration

- Added the `ERA_HelpDialog.era` in-game help library. Open it with F1 or the main-menu Help button.
- The library includes searchable guides and hotkeys, plus catalogues for creatures, artifacts, heroes, spells, secondary skills and towns. It shows current game data and opens detailed object cards and previews.
- Added localized help content for ERA, WoG, Game Enhancement Mod and TrainerX. Mods can provide their own JSON guides with categories, formatted text, images, buttons, links and ERM actions.
- Added `HelpDialogAPI.hpp` for C++ plugins. `era_help::ShowDialog` opens a help page, `ShowObject` selects an object in the library, and `ShowObjectHint` opens an object card directly as a right-click popup or modal dialog.

#### Plugin SDK and APIs

- Reorganized `Tools/Era/SDK` into a distributable developer kit with the plugin API headers, H3API, JSON helpers and schemas, object and WoG declarations, C++/Delphi examples, and an ERM trigger reference.
- Added `FireRemoteEvent` to the ERA C++ API. A plugin can send a named event with custom data to one ERA peer or broadcast it to all peers with player ID `-1`.
- Updated `WriteAtCode` to use the calling plugin context and report success. The H3API `CreateOnOffCheckbox` signature now takes a checked state and returns `H3DlgDef`; update existing calls to the new signature.
- Included API headers for the help library and event notifications. `EventNotificationsAPI.h` describes how to enqueue a displayed message and its click text during a map session.

#### WoG — interface and compatibility updates

- Updated the main-menu layout logic so plugin panels use the visible fitted background image as their anchor. If that image is too small to hold a panel, the layout falls back to the native menu area.
- Updated `ERA_LocaleManager` to 3.3.0. The language selector now opens beside its calling button, stays within the visible game window and can use the button's own frame as its background.
- Hardened town and artifact text handling in `ERA_JsonOverrides` and Runtime Services. Extended tables are checked against their actual text counts, preventing reads past available strings and preserving the game's text when an extended entry has no override.
- Added the `ShowCreatureExperienceDialogV1` export to `wog native dialogs.era`, allowing other plugins to open the current creature stack's experience dialog as a normal window or a right-click popup.
- Fixed main-menu music failing to start when the menu had no active music stream. Large creature counts (10,000 and above) are now formatted correctly in hero and town status panels and creature previews.
- Removed the `wog_HotaObjects.txt` and `wog_HotaCreatureBanks.txt` object-list files from the WoG package.

#### Game Enhancement Mod

- Updated `Gameplay_GameplayEnhancementPlugin.era` to 1.15.0. Town building-status indicators now run as an independent optional module and can be enabled with `gem_plugin.modules.building_hints`; it is off by default. Indicators show whether a town can build, cannot afford a building or has already built this turn, across the adventure map, town screens and kingdom overview.
- Replaced the separate GEM help JSON files with localized `era_help_gem.json` content for the shared ERA Help library.

#### ERA Scripts

- Updated the option 879 capture-mills-and-gardens script to remove its persistent-object value writes while retaining its Runtime Services ownership handling.


### Version 2.304

#### WOG:
- `RMG_CustomizeObjectProperties.era` updated to 2.6.2:
    - added asset validation for properties being added via JSON files;
- removed object properties that lacked assets (which caused crashes during map generation);


### Version 2.303

- hotfix


### Version 2.302

#### WoG — main menu and widescreen backgrounds

- Updated `Interface_MainMenuAPI.era` to 2.3.2 and included a rebuilt `Assembly_MainPlugin.era` 1.14.2.
- Reworked the backing layer for custom menu backgrounds. Unused areas now receive a clean grey dialog texture, removing remnants of HD Mod's saved 800 × 600 frame around fitted widescreen pictures.
- With `era.main_menu.background.frame.enabled`, the HD-style frame is drawn around both the game window and the configured background area. Coincident frames are drawn once.
- Full menu redraws now compose the background and controls before presenting the completed screen. Intermediate refreshes, including notification auto-opening, are deferred until composition finishes, reducing visible drawing stages.
- Corrected the credits background for fitted menu pictures and HD Mod's menu position. The initial credits strip and scrolling-text backing now use the same prepared background at the actual dialog coordinates. This also accounts for the installed `credits_unlink.dll`.
- High Scores now has a frame aligned to its actual dialog and a clean surrounding background when a custom menu picture differs from 800 × 600.
- Improved placement of the panel containing buttons registered through `MainMenu_RegisterWidget`. It first uses free space to the right of the configured background area, then the picture's right margin or space after the native menu buttons. The left-hand placement is used when the right side cannot accommodate the panel. Narrow right-hand panels use scroll arrows.
- [MainMenuAPI layout and rendering documentation](https://github.com/daemon1995/h3era_plugins/blob/0f74845163da21a588dfb0ee758850c888791717/Interface_MainMenuAPI/README.md)

#### WoG — combat fixes

- Updated `game bug fixes extended.dll`. Fixed the ammunition check that caused the First Aid Tent to skip healing. Empty-ammunition turn skipping now applies to shooting war machines, allowing the tent to take its healing turn.


### Version 2.301

#### WoG — main menu, video and notifications

- Updated `Interface_MainMenuAPI.era` to 2.3.1 and `Assembly_MainPlugin.era` to 1.14.2. Main-menu controls, logos, notifications and assembly-version labels are restored over BIK/SMK video before each affected screen region is presented.
- Fixed video erasing added buttons, notification text and scrollbars. The button-panel background is drawn around the video area, while its controls are drawn over the video. Opening a modal dialog suspends menu restoration until that dialog closes.
- PNG menu buttons and the New Game/Load Game headings now blend their transparent pixels with the current video frame. Hover and pressed states use a clean frame, preventing accumulated transparency, button trails and patches of the static wallpaper over the video.
- Improved video restoration during pauses, delayed playback and transitions between menu pages, including the campaign-set selector. A full menu redraw restores the cached video image before drawing the controls. Assembly-version text changes request a redraw that clears the previous lettering.
- Buttons registered through `MainMenu_RegisterWidget`, and other visible controls added by plugins after the native menu constructor, participate in automatic video restoration. The obsolete `era.main_menu.rendering.redraw_always` setting has been removed. Video restoration works independently of `era.main_menu.video.position.enabled`.
- The Notifications button now consistently shows the total number of loaded messages, including hidden messages, and reopens the full list. The panel's page counter switches to a smaller font when needed. After a language change, the panel rebuilds its background and layout on the next full menu redraw, then restores its visible state.
- [MainMenuAPI rendering and configuration documentation](https://github.com/daemon1995/h3era_plugins/blob/bc4594cfb70087dca2a7efa8b884fd7e33ed9887/Interface_MainMenuAPI/README.md)

#### WoG — combat interface

- Updated `ERA_SystemOptionsExtension.era` to 1.10.1. The creature-information setting now explicitly offers **Do Not Show**, **All Statistics** and **Only Spells**. Mods can select the same modes through `SetOptionValue("Combat.CreatureInfo", value)`, using `0`, `1` and `2` respectively.
- Added **Progressive HP Colour** to the Health Bar settings. Full health is green, remaining health above 25% is yellow, and 25% or less is red. The lost-health segment uses a dark gradient. This mode starts off by default, and enabling it locks the manual colour and saturation controls.
- The health-bar preview now animates the remaining HP in progressive mode. Reset restores the checkboxes, sliders, hotkey and label position together. The selection is saved as `progressiveColor` in `[Settings.Extra.CombatStackHealthBar]` in `heroes3.ini`.
- Health-bar drawing and damage-display hooks are activated for the visible battle dialog and released when it closes. Displayed HP is reset between actions and attempts, including replays and quick or hidden battles.
- Updated `Interface_EnhancedCreatureInformation.era`. The compact **Only Spells** panel now uses the same twelve spell slots as the full statistics panel, replacing the three large native icons. Both modes show the active effects and their durations from the extended spell table.

#### WoG — random-map generator

- Updated `RMG_CustomizeObjectProperties.era` to 2.6.1. Fixed initialization of object records when generators arrive in descending or sparse subtype order. Every newly allocated entry receives its correct type and subtype, fixing the dwelling list in the RMG settings dialog.

#### Main-menu configuration

- Base menu settings and PNG replacement entries are now collected in `Mods/WoG/lang/main menu.json`, replacing `LegendMenu.json` and the base `lang/era_api.json`. Menu controls use `era.main_menu.widgets`, background settings use `era.main_menu.background`, and PNG entries use `era.png_backs`.
- The supplied configuration enables the background frame and leaves the video-position override disabled. **Random wallpaper** uses the current logo settings and drops the obsolete per-logo `always_draw` fields.


### Version 2.300

#### WoG — ERA Runtime Services

- Added `ERA_RuntimeServices.era` 1.0.0-rc1, a shared plugin for ERM and C++ mods. The new services cover object ownership and map rendering, turn replay, geometry-aware replacement, graphics, text overrides and configuration export.
- The ERM exports use undecorated names and `__stdcall`. With ERA 3.9.29 or later, call them as `SN:F^ERA_RuntimeServices:ExportName^/...` and read the result from `v1`. C++ declarations are in `headers/EraPluginsAPI/ErmFunctionsAPI.h`.

| API | What mods can do |
| --- | --- |
| `Erm_RegisterObjectType`, `Erm_GetObjectOwner`, `Erm_SetObjectOwner`, `Erm_SetObjectOwnerAndSync` | Register a type or subtype and assign a player or neutral owner at the object's entrance. Use subtype `-1` to cover all subtypes. Ownership can recolor flag pixels already present in a DEF and can be shown on the regular and HD minimaps. The synchronized setter sends the change to other ERA clients. Ownership is saved with the map. Register types again on each new or loaded map. |
| `Erm_RegisterReplayEvent`, `Erm_RegisterReplayEventArgs` | Record a custom ERM action alongside the native turn log. Supply a redo function and an optional undo function. The first export records four integers and the second copies up to 16. Ownership changes are recorded automatically and replay uses temporary ownership values. |
| `Erm_GetObjectReplacementApiVersion`, `Erm_GetObjectGeometry`, `Erm_FindObjectReplacement`, `Erm_FindObjectReplacements`, `Erm_ReplaceObject` | Read an object's footprint, look up one or several compatible target prototypes and replace the object at its entrance. Different DEF sizes and offsets are allowed when all blocked cells and entrances match. Placement checks terrain, approaches and neighboring entrances. Replacement API v1 is for local games. |
| `Erm_AddSpecialTerrainsEx`, `Erm_PlaceSpecialTerrain`, `Erm_PlaceSmallestSpecialTerrain` | Generate flat special terrains on a specified map level, place a passable underlay by its DEF's bottom-right coordinate or select the smallest compatible underlay centered on a cell. The centered variant performs a local operation and leaves multiplayer distribution to the calling script. |
| `Erm_SetTerrainMinimapPaletteIndices` | Choose the tileset palette indices for normal and blocked cells of a terrain. Pass `-1` for a native color. Hero and object markers retain priority. |
| `Erm_OrderGarrisonSites` | Order eligible coordinate triples by seeded sampling across map sectors and levels. The caller still checks and places garrisons. |
| `Erm_ReadJsonInt`, `Erm_ReadJsonIntArray` | Read signed integers from the active ERA JSON, with a scalar fallback value or a size query followed by a write into the caller's array. Invalid array elements prevent a partial write. |
| `Erm_SetObjectGlow`, `Erm_SetObjectGlowEnabled`, `Erm_GetObjectGlowEnabled`, `Erm_SetObjectGlowProfiling`, `Erm_GetObjectGlowProfile` | Register types for the unvisited-object particle effect, enable or query the effect and inspect its profiling data. Glow is off by default and must be enabled explicitly through the API. |

- C++ clients discover shared tables through Patcher variables and check the API version and structure size. `ERA.Services.Graphics.v1` (also available through `Erm_GetGraphicsApi`) provides game-resource loading, cached runtime DEF frames and palette-aware rendering. `ERA.Services.TextOverrides.v1` binds localized text to native table entries and reapplies it on language reload. `ERA.Services.ConfigExport` lets plugins supply typed fields while Runtime Services builds, filters and serializes JSON snapshots. The graphics service signals readiness with `OnGraphicsResourcesReady` and exposes an `isReady()` check for clients that connect later.
- The ownership API is used by ERA Scripts option 879. Local ownership changes and the turn replay history are saved separately. On the minimap, ownership follows occupied cells and the actual entrance, including when graphics overlap or a hero stands at the entrance.
- [ERM and C++ API documentation](https://github.com/daemon1995/h3era_plugins/tree/63b169c6cf44e0c29088dfa2ac98659a85700baf/ERA_RuntimeServices)

#### WoG — random maps and object extension

- Updated `RMG_CustomizeObjectProperties.era` to 2.6.0. It now owns map selection and random-map menus, including H (180), XH (216) and G (252) sizes, size filters, template search and alliance setup. Available sizes follow the selected template's limits, including surface, underground and island constraints.
- The new town and hero selector uses paged portraits and supports right-click previews. The local player or host can choose starting heroes for computer players where map rules allow it. The selector respects fixed heroes, banned heroes and heroes already assigned to other players. An optional checkbox remembers town, hero and starting bonus for local random games using the existing `Runtime/PluginSettings/MapSelection.ini`. It starts off when there is no saved setting.
- Update `XXL.era` together with RMG. XXL now handles the adventure-map minimap and WoG route fixes. Without HD Mod, large maps gain a scaled minimap, working viewport frame and mouse navigation. WoG line storage and pathfinding for AI and roaming monsters support maps up to 252 × 252.
- Map and zone limits now work with the engine's generation counters. In `RMG.objectGeneration`, `<type>.map` sets the combined map cap for the type. A global or type-level `zone` supplies a default per subtype. Subtype settings and the user's INI can override individual limits. A zero limit disables generation for the affected entry. The settings dialog saves changes through a temporary file and keeps the previous INI and active settings if saving fails.
- RMG counts spell scrolls by spell level and Pandora's Box reward variants by their own keys. Seer's Huts and prisons use the native generator. Combined-artifact components are excluded from random Seer's Hut quests. Two WoG Dragon Utopia DEF variants were added to the object definitions.
- Mods can set `RMG.objectGeneration.<type>.sound.loop` or override it per subtype. Use a game WAV resource name, or an empty string to silence that object type or subtype.

| RMG API | What mods can do |
| --- | --- |
| `ERA.Services.ObjectExtenders.v2`, `RegisterObjectExtenderEx`, `RegisterObjectVisitObserver` | Register C++ handlers for generation, object hints, visits and related callbacks. An exact type/subtype handler takes precedence over a type-wide fallback. Register extenders before the host finishes loading object definitions. |
| `ERA.Services.ObjectDefinitions.v1`, `GetObjectSubtypeCount` | Read the merged object definitions in the game or map editor through the same C++ contract. The subtype count is the highest loaded subtype plus one, including gaps. Several DEFs for one subtype count as one subtype. |
| `RMG_GetObjectTypeLimits`, `RMG_SetObjectTypeLimits` | Read or change combined type limits for the active generation pass. |
| `RMG_GetObjectLimitsByKey`, `RMG_SetObjectLimitsByKey`, `RMG_GetObjectInfoByKey` | Query settings or change limits for a subtype or Pandora variant. The subtype's map limit remains bounded by the type limit. Limit changes apply to the current map generation and the API is available while its limit tables are active. |
| `RMG_GetWogificationApiVersion`, `RMG_Wogify*` | Query and apply configuration for ERM-driven wogification, including replacement rules and counters, creature and artifact filters, and scroll handling. The separate wogification settings dialog is disabled in this build. |

- `Objects_CommonHotaObjectsPack.era` and `Objects_CreatureBanksExtender.era` use the shared extender dispatch. The creature bank plugin contributes definitions, guard and reward states and configured extra rewards to JSON export.
- [RMG API and configuration documentation](https://github.com/daemon1995/h3era_plugins/tree/63b169c6cf44e0c29088dfa2ac98659a85700baf/RMG_CustomizeObjectProperties)

#### WoG — dwellings, JSON export and map editor

- Added the standalone `ERA_DwellingsExtender.era`. It owns extended dwelling gameplay for type 17 (one creature) and type 20 (up to four creatures). Existing dwelling JSON and saves retain their format. RMG still handles random generation and provides dwelling information in its own dialogs.
- In `RMG.objectGeneration.<type>.<subtype>`, set `creatures.0` through `.3`, a localized `name`, and a Kingdom Overview portrait. Use `frame` for an existing picture or `image` with an optional `imageFrame` for a separate PCX or DEF. Runtime Services assigns and draws the new portraits in memory. The subtype must have a loaded object definition. Creature ID `0` is valid and `-1` disables a slot.
- Dwelling plugins can use `ERA.Services.DwellingData.v1` and the `GetDwellingExportInfo` export for a read-only snapshot. `InitializeDwellings` lets RMG pass the final bounds after object definitions are merged. RMG retains its export adapter for older clients.
- Replaced `EraEditor_JsonOverrides.dll` with `EraEditor_ObjectsExtender.dll`. The map editor now uses a single plugin for JSON object prototypes, names and descriptions across types 0–231, including extended dwelling name tables and artifact overrides. Game and editor share definition keys and merge rules. Artifact IDs can be extended within the editor's configured mask storage.
- Updated `ERA_JsonOverrides.era` to 1.3.0. Hero starting data now supports `era.heroes.<id>.sskills.<slot>.type` and `.level`, `armyType.<slot>`, `creatureAmount.<slot>.lowAmount` and `.highAmount`, along with starting spell, spellbook and portraits. The same schema is used for reading and exporting hero data.
- Updated `ERA_LocaleManager.era` to 3.2.0. The language menu opens the export dialog in translation mode, and **Export configuration** in the main menu opens it in full mode. Plugins can open either through `ERA.Services.ConfigExportUi.v1`. Categories are supplied by providers and support independent Original/Mods and Text/Data filters, live counts, and optional combined text/data output.
- Export can include map objects, dwellings, creature banks, heroes, artifacts and spells with their supported fields, plus text for creatures, towns/buildings and secondary skills. Object definitions are grouped by type/subtype, retaining DEF variants without counting them twice. By default, RMG export omits inherited settings where no override is needed. UTF-8 JSON is written to `Runtime/Exports/<language>/`, `Runtime/Exports/Data/` or `Runtime/Exports/Combined/<language>/` and uses the same keys as the game and editor readers.
- [JSON services and export documentation](https://github.com/daemon1995/h3era_plugins/blob/63b169c6cf44e0c29088dfa2ac98659a85700baf/ERA_RuntimeServices/Docs/CONFIG_SERVICES.md)

#### ERA SDK

- Both language editions include C++ headers in `Tools/Era/SDK/EraPluginsAPI/` for Runtime Services, graphics, JSON export and its dialog, the object catalog, RMG extenders and limits, dwelling data, text overrides and wogification rules. Runtime Services declarations include `Erm_AddSpecialTerrainsEx`.
- The SDK includes the matching Win32 H3API with Patcher support and the shared object headers. `ObjectExtenderAPI.hpp` can still be included from the SDK root. `SystemOptionsAPI.h` now points to `heroes3.ini`.
- The base SDK omits `HelpDialogAPI.hpp`. The header for the optional Help Dialog plugin remains available in the plugin source repository. [Plugin API setup and example](Tools/Era/SDK/PluginAPIs.md)

#### WoG — main menu and mod notifications

- Updated `Interface_MainMenuAPI.era` to 2.3.0. One plugin now handles the menu background, optional logos, video positioning, the extra-button panel and JSON mod notifications.
- The features of `Interface_MainMenuLogo.era`, `Interface_MainMenuGraphics.era` and `Graphics_MainMenuVideoPositioning.era` are included in MainMenuAPI. Remove or disable those separate plugins to avoid duplicate hooks.
- Updated `Assembly_MainPlugin.era` to 1.14.1. It continues to display assembly versions and check for updates; the notification panel and its JSON loading, input handling, language reload and cleanup now belong to MainMenuAPI. Update both plugins together: an older Assembly plugin would create a second notification panel.
- Fixed link-hover cursor flickering. MainMenuAPI and Assembly combine cursor requests and apply the result once after the menu hook chain, in either hook order. Repeated events over the same link keep the hand cursor.
- Mod notifications now work without Assembly and when all assembly-version labels are disabled. Existing notification JSON, translations, graphic resources and hidden-message history remain compatible.
- Improved cooperation with HD Mod. The background is fitted using the artwork's actual dimensions and the available game window. Unused space retains HD Mod's texture. The campaign-set selector uses the same layout and rendering as the main and new/load menus.
- Menu buttons and the New Game/Load Game titles with PNG replacements use a snapshot of the actual background. The plugin composites each frame over the clean background so hover animation leaves no trails. Existing `era.png_backs` entries identify the images. Menu drawing uses the actual item positions, and the rendering hooks are released when the last supported menu closes.
- The background and extra-button panel use consistent layout bounds. The button panel is placed to the right when there is enough room; otherwise it is placed inside the menu area. Fixed its background remaining hidden after the panel was shown again, and guarded visibility changes when no panel was created.
- MainMenuAPI initializes even when no other plugin has registered buttons. Assembly handles both main-menu creation/cleanup paths and uses the same boolean interpretation for `redraw_always`. Fixed copying an assembly version containing `%` characters.
- Heroes Launcher detection was moved with notifications, but its call is commented out. The panel no longer checks AppData to automatically add the Launcher recommendation. The existing JSON text can remain installed; `era.notifications.panel.launcher_path` currently has no effect on this disabled check.

##### Assembly version block

Assembly 1.14.1 displays `Assembly | v1.23 | v1.25` as a single row of native text widgets in smalfont, with a transparent background and distinct free IDs. The row sits at the bottom-right of the fitted menu picture, with ERA at the bottom-left. The latest version is steady green. The installed version turns red when an update is available and is green otherwise. Menu redraw restores the background behind changed text.

Localized captions are under `gem_plugin.main_menu.assembly_version`. `title` defaults to `Assembly`, and `installed_format` and `latest_format` default to `v%s`. Retain `%s`. A leading v/V in a version tag is removed before applying `v%s`. Language reload updates the captions without changing geometry.

Geometry is fixed in code: old block `width`, `title_width`, `row_height`, `x`, `y` and per-version `x`/`y` keys are ignored. Existing `display_version`, `custom_text` and version-source settings remain supported. Disabled version columns are omitted; when both are disabled, the title is omitted. The ERA format setting remains separate. MainMenuAPI image bounds exclude the surrounding canvas, frame and HD texture; the native menu dialog is the fallback if its background renderer is disabled or MainMenuAPI is absent.

The installed version comes from `[Assembly] Version` in `ERA_Project.ini`, with a nonempty `current_version.custom_version` taking priority. Registry access has been removed. Custom display text does not change the comparison. The shipped JSON drops `read_registry`, per-version `x`, `y`, `font`, `length_in_px`, old installed/latest `format`, online `check_online`/`remote_file`, and block geometry keys. Online request parameters come from `[GitHub]` in `ERA_Project.ini`.

##### Main-menu JSON: placement and defaults

Place JSON in a mod's `Lang/` directory; put translated captions in the corresponding language subdirectory, for example `Lang/ru/`. Settings use `era.main_menu`. In the tables below, append each key to this prefix: `background.width` means `era.main_menu.background.width`. Dotted names describe nested JSON objects, as in the example below.

Switches accept `true`/`false` or numeric `1`/`0`. Missing keys use the defaults below; invalid boolean/integer values use the corresponding fallback. All sizes and coordinates are in pixels. Restart the game after changing startup settings, including logo assets, enabled flags or video positioning. Caption language changes are handled through ERA's language reload; this does not rebuild the set of buttons or notification entries.

| Key below `era.main_menu` | Default | Usage |
| --- | --- | --- |
| `background.enabled` | `true` | Draw the loaded `Gamselbk.pcx` using its actual size and the bounds below. `false` leaves background rendering to the game/HD Mod. This PCX is the background, separate from the optional logo. |
| `background.width`, `background.height` | `0`, `0` | Width and height of the inner area for the picture. Each zero or negative dimension independently uses the corresponding PCX dimension. Positive values set the desired area; the available window limits it. |
| `background.frame.enabled` | `false` | Draw an HD-style frame outside the configured background area. Four pixels per side are reserved so that it fits in the window. Applies while custom background rendering is enabled. |
| `widgets.frame.enabled` | `true` | Draw the same HD-style frame around the extra-button panel. Independent of the background frame; does not control the notification panel's own decoration. |
| `widgets.visibility_toggle.enabled` | `true` | Add the hide-panel button where it is needed. It is omitted when it would be the only button, or when the panel is placed outside the background. |
| `widgets.system_options.enabled` | `false` | Add the System Options button. |
| `widgets.wog_options.enabled` | `true` | Add the WoG Options button. |
| `widgets.visibility_toggle.text`, `widgets.system_options.text`, `widgets.wog_options.text` | English captions | Localized captions for those buttons. These keys do not change their registration names in the C++ API. |
| `logos.main.enabled`, `logos.scenario.enabled` | `false`, `false` | Enable the additional PCX logo. `main` covers the main/new/load/campaign menus; `scenario` covers scenario selection. |
| `logos.main.asset`, `logos.scenario.asset` | empty string | PCX resource name. A logo requires both `enabled: true` and a nonempty asset name. |
| `logos.main.x`, `logos.main.y`; `logos.scenario.x`, `logos.scenario.y` | `23`, `23` for each logo | Logo position relative to its dialog, not the whole game window. |
| `logos.main.item_id`, `logos.scenario.item_id` | `666`, `666` | Dialog item identifiers, limited to 1..32767. Choose an ID unused by other items in the same dialog. |
| `rendering.redraw_always` | `false` | Redraw the main-menu logo, assembly-version labels and visible notifications during menu callbacks. Useful for animated-menu compatibility; does not select a background size. |
| `video.position.enabled` | `true` | Enable the former VideoPositioning compatibility adjustment. It applies to menu video 33 only when the relevant video patch is present and the window is at least 808 pixels wide or 608 pixels high. It does not turn video playback on. |
| `video.position.x`, `video.position.y` | `0`, `0` | Coordinates passed to video opening when that compatibility adjustment applies. Independent of PCX/logo positions. |

The picture is centered and fitted proportionally inside its area. With automatic dimensions it keeps its native size if it already fits, and is reduced if necessary. Explicit dimensions can also enlarge it proportionally. The background frame surrounds the configured area, which may be wider than the picture. Both HD-style frames use HD Mod's `hd_fr_*.bmp` resources.

Example: a roughly 16:9 area with both frames enabled:

```json
{
  "era": {
    "main_menu": {
      "background": {
        "enabled": true,
        "width": 1067,
        "height": 600,
        "frame": { "enabled": true }
      },
      "widgets": { "frame": { "enabled": true } }
    }
  }
}
```

An 800x600 PCX in this area stays 800x600 if the window has enough room: HD texture fills the unused sides. To show artwork in 16:9, supply a PCX with those proportions. A larger PCX is reduced proportionally to fit the available area. Changing the bounds does not change the game's resolution or redraw the native menu buttons at new positions.

##### Migration from old menu keys

Old menu aliases are no longer read. Move the values to the new keys; do not leave only the old entries in your mod's JSON.

| Old key/pattern | New key/pattern |
| --- | --- |
| `nmmi.menu_info.main.*` | `era.main_menu.logos.main.*` |
| `nmmi.menu_info.select_scenario.*` | `era.main_menu.logos.scenario.*` |
| Logo fields `enable`, `pcx_name` | `enabled`, `asset`; `x`, `y`, `item_id` retain their names |
| `nmmi.menu_info.main.always_draw` | `era.main_menu.rendering.redraw_always` |
| `era.api.main_menu.widgets.hide.create` | `era.main_menu.widgets.visibility_toggle.enabled` |
| `era.api.main_menu.widgets.hide.text_hide` | `era.main_menu.widgets.visibility_toggle.text` |
| `era.api.main_menu.widgets.system_options.create` | `era.main_menu.widgets.system_options.enabled` |
| `era.api.main_menu.widgets.wog_options.create` | `era.main_menu.widgets.wog_options.enabled` |
| `era.api.main_menu.widgets.{system_options,wog_options}.text` | `era.main_menu.widgets.{system_options,wog_options}.text` |

The old `hide.text_show` key is unused and removed. The temporary `background.widescreen.enabled` test switch is removed; use the PCX dimensions or `background.width`/`height`. The former video plugin had no active JSON settings: `era.acredit_pos` is not an alias for `video.position`. The C++ widget API retains its DLL filename, four exported functions and existing widget registration names. Assembly-version settings under `gem_plugin.main_menu` remain separate and are not renamed to `era.main_menu`.

##### Adding notifications through JSON

No C++ registration is needed. MainMenuAPI reads notifications for active mods using the mod's folder name in lowercase, including spaces: `era.<mod folder>.notification`. The JSON filename is arbitrary; the nested keys identify the mod. Put common text in `Lang/` and translations under `Lang/<language>/`, keeping the same keys.

A single notification uses `name` (heading), `text` (nonempty message) and optional `url` (web address or local file path):

```json
{
  "era": {
    "my mod": {
      "notification": {
        "name": "My mod: changes",
        "text": "Description of the changes.\nSecond line.",
        "url": "mods\\my mod\\readme.txt"
      }
    }
  }
}
```

Replace `my mod` with the actual active mod folder name. Multiple notifications use objects `"0"`, `"1"`, ... `"4"` inside `notification`, each with its own `name`, `text` and optional `url`. Number from zero without gaps. The first missing `.text` key ends enumeration; an empty text is skipped. There are at most five numbered notifications per mod. A nonempty unnumbered `notification.text` takes precedence over all numbered entries. Additions/removals are picked up when the main menu is recreated; language reload updates entries already created.

Click a notification heading with a `url` to open it after confirmation. Local paths may point into the game directory; escape backslashes as `\\` in JSON. Hide/Hide All preserves hidden state in `runtime/era/main_menu_notifications.ini`, keyed by the message text's hash. Changing the text makes the message eligible to appear again on the next menu creation; changing only the heading or URL does not. Clicking the Notifications button can temporarily show hidden messages again without clearing their saved hidden state. Notifications with identical text share the same hidden-state key, even across mods.

Existing panel keys remain unchanged:

| Key | Usage |
| --- | --- |
| `era.notifications.panel.button` | Notifications-button caption; retain `%d` for the total message count, including hidden messages. |
| `era.notifications.panel.title` | Panel heading. |
| `era.notifications.panel.hide_one`, `era.notifications.panel.hide_all` | Hide and Hide All captions. |
| `era.notifications.user.open_web_page`, `era.notifications.user.open_external_file` | Opening-confirmation messages; retain `%s` for the URL/file path. |
| `era.notifications.panel.launcher_path` | Retained for the temporarily disabled Heroes Launcher check; currently does not trigger a check or add a message. |

The notification keys above are not moved under `era.main_menu`. Existing `era_notifications.json` translations and `ntf_*.def` graphic resources continue to be used.


#### WoG — combat and native dialogs

- `Interface_EnhancedCreatureInformation.era` now reads the size of the extended spell table from the game. The creature dialog and combat preview can show effects from spell extenders, including their icon, name, description and remaining duration.
- Combat health bars update with the hit, defense or death animation. Damage is kept in a separate display value until the animation reaches the point where the loss should be shown. Battle Queue continues to use the existing BattleQueue mod.
- `wog native dialogs.era` adds automatic level-up handling for heroes and commanders when several levels are pending. The AI selects the remaining upgrades after the player opts in. The separate instant mode that hides all remaining dialogs is disabled. Dropping an artifact or placing it on the map also refreshes the movement route.
- `game bug fixes extended.dll` fixes duplicate music during battle transitions, backward movement for two-hex creatures, and redraw of the custom town hint bar.

#### Game Enhancement Mod

- Updated `Gameplay_GameplayEnhancementPlugin.era` to 1.14.4. The town **Upgrade all** button now shows the total cost for confirmation. Hold `A` and click a stack or an army area to upgrade that selection. The old `fast upgrade stacks in town.dll` and its disabled copy in WoG were removed.
- The town-upgrade exports return the number of upgraded stacks, `0` if nothing changed and `-1` for an invalid or unavailable operation. In both calls, `townId = -1` selects the open town. `armyMask` is `1` for the garrison, `2` for the visiting hero and `3` for both.

| Export | Usage |
| --- | --- |
| `GEM_UpgradeTownCreatures(townId, armyMask, upgradeSkeletons)` | Upgrade the selected armies without a confirmation dialog. The third argument controls whether skeleton transformations are allowed. |
| `GEM_UpgradeTownSelection(townId, armyMask, slot, confirm)` | Upgrade an entire selection (`slot = -1`) or one stack (`0–6`, one army only). The optional confirmation applies to whole-army selections. |

- The native upgrade module uses `gem_plugin.modules.town_upgrades`. ERM handles the town button, keyboard input and hints. C++ validates the selection, calculates costs and applies the upgrades.
- Mods can provide map DEFs for individual heroes or hero classes under `gem_plugin.map_item_view.54` and town fort/citadel DEFs under `gem_plugin.map_item_view.98`. GEM supplies default graphics for these settings. The GEM help JSON now ships in English and Russian.
- Spell Research handles the extended spell list and uses the localized spell name in the confirmation dialog.
- C++ plugins can call the GEM artifact description through `GEM.ArtifactDescription.Api.1` in Patcher memory. The `show` callback accepts a hero, an artifact and the target equipment slot. Pass `-1` when the slot is unknown.

#### ERA Scripts

- Reworked option 879, **Capture Mills and Gardens**, to use Runtime Services for ownership, multiplayer synchronization, flag coloring, minimap marks and turn replay. The option covers Water Wheels, Windmills, Mystical Gardens and Warehouses. The script still controls capture and rewards.
- Corrected option 795, **Night Scouting**, including the encounter between two groups of creatures and the outcomes of the Syndicate encounter. Text now uses the correct singular or plural creature names for each outcome.

#### Other mods

- **Advanced Classes Mod** now uses `era.heroes` for starting hero data. The old `gem.heroesStartingParameters` file layout has been migrated to the JSON Overrides keys for skills, starting spells, spellbooks and starting armies.
- **Random wallpaper** replaces all existing main-menu backgrounds with images for 16:9 layouts and adds `mm_bg_15.pcx` and `mm_bg_16.pcx` to the rotation. The mod uses MainMenuAPI for the logo. Its separate `Interface_MainMenuLogo.era` was removed.
- **WoG Fix Lite** updated to 2.30.0 with updated graphics archives for objects, towns and creatures, plus updated editor object definitions. WoG's graphics archives were also refreshed and loose legacy `Lib1.res` bitmap resources were removed.
- **TrainerX** avoids rerunning `GetMaxSpellId` when rebuilding the spell panel and uses the already initialized spell limit.


### Version 2.299

#### ERA:
- a stable version of the era.dll kernel, 3.9.31, has been restored;


### Version 2.298

#### Advanced Difficulties Mod:
- Updated to version 1.1:
    - Now Progressive Difficulty Day cannot be set before payday. Changed Dif Mod ingame notification.
    - reworked the neutral difficulty window: options are grouped by theme, labels are aligned and the six main settings have separate modifier checkboxes
    - added Battle Experience from 10% to 200% in 10% steps (default 100%). The checkbox applies the same setting to AI heroes. Learning is included; chests, quests and scripted rewards are unchanged
    - replaced Static Buff with Neutral Start Bonus, levels 0-10: +1 Attack, +1 Defense and +5% HP per level from the first battle. The checkbox gives the same bonus to AI armies
    - Neutral Stack Size now has an Insane II setting with 50% more additional troops than Insane. AI starting troop compensation is only applied when the corresponding checkbox is enabled
    - added the option to apply Neutral Stack Size to creature banks. The additional creatures are distributed among the existing guard stacks, including Perry/TUM bank templates
    - speed from Neutral Scaling Bonus is now optional. Hard/Extreme: +1 from week 13; Insane: +1 from week 9; Insane I/II: +1 from week 9 and +2 total from week 25
    - added Ace to Neutral Exp Gain: neutral creatures start at rank 10 from day 1. The checkbox applies the selected experience progression to AI armies as a minimum in battle, preserving higher experience and normal experience gain
    - Growth Beyond 4000 now has four adjustable limits. Stage 2 keeps the previous limits; stages 1, 3 and 4 use 50%, 150% and 200%. Disabling the option keeps the selected stage
    - Battle Reward now includes the Neutral Start Bonus and reduced battle experience. Its current chance is shown after relevant setting changes, only while Battle Reward is enabled


### Version 2.297

- hotfix

### Version 2.296

#### WoG:
- The "ERA_SystemOptionsExtension.era" plugin has been updated to version 1.8.1:
    - Fixed an issue where spells could not be cast after replaying a battle with the "auto-battle without magic" setting enabled. 
    - Fixed a bug that allowed the quick-battle prompt to appear during a human-vs-human battle.
- The "Objects_CreatureBanksExtender" plugin has been updated:
    - Fixed a rare game crash that occurred when attempting to place an object on the Adventure Map.

#### Game Enhancement Mod:
- The "Gameplay_GameplayEnhancementPlugin.era" plugin has been updated to version 1.13.3:
    - Added a button to the hero level-up window that allows the dialog to close automatically when gaining more than 3 levels in a row.
- Fixed a game crash that occurred when attempting to open the creature info dialog after previewing its upgrade cost in a town (using the "A" key).

#### ERA Scripts:
- "Experience for releasing monsters" option: An experience tooltip is now displayed in the status window.

#### Other:
- Added a dependency on the "ERA ERM Framework" mod for all script-based mods.


### Version 2.295

#### WoG:
- "ERA_SystemOptionsExtension.era" plugin updated to version 1.8.0:
    - pre-battle save mechanics rewritten; 
    - battle type selection mechanics rewritten;
- "wog native dialogs.era" plugin updated:
    - added skill selection via keys 1–6 for the commander level-up dialog;

#### Game Enhancement Mod:
- "Gameplay_GameplayEnhancementPlugin.era" plugin updated to version 1.13.1:
    - fixed mechanics for options dependent on the current player;
- mod settings window rewritten;
- unused settings removed;
- scripts optimized;

#### ERA ERM Framework:
- new constants added;


### Version 2.294

#### WoG:
- "ERA_SystemOptionsExtension.era" plugin updated to version 1.7.1:
    - fixed an issue where the "save before battle" option was not working;

#### Game Enhancement Mod:
- minor fixes to the "Spell Research" mechanic;

#### Random Wallpaper Mod:
- mod plugins updated to the latest versions;


### Version 2.293

#### WoG:
- updated the "game bug fixes extended.dll" plugin:
    - fixed an incompatibility with the "amethyst" plugin that caused the game to crash at the end of any battle;


### Version 2.292

#### WoG:
- added the "Combat_BattleReplay.era" plugin, rewritten from the previous implementation:
    - restores heroes, armies, the town garrison, and players' gold before a replay;
    - resets replay state correctly after leaving a battle or loading a game;
- updated the "ERA_SystemOptionsExtension.era" plugin to version 1.7.0:
    - added the "Save Before Battle" option, which creates a BATTLE! save before a confirmed battle started by your hero on your turn;
- updated the "Interface_EnhancedCreatureInformation.era" plugin:
    - fixed resource cleanup in the creature information panel;
- updated the "game bug fixes extended.dll" plugin:
    - added a dependency on the combat animation speed setting for creature summoning animations; 
    - rewrote the combat sound playback engine:
        - fixed music transitions when entering and exiting combat;
        - combat no longer starts with a delay when music is enabled; 
        - it is no longer necessary to wait for the sound at the start of combat to begin interacting with the game (previously fixed only in HD-mod); 
        - fixed the issue where the same music would play when replaying a battle;
- updated the "Interface_EnhancedCreatureInformation.era" plugin:
    - added display of the "Warlord's Banner" status and hint among active skills; 
    - improved the icon generation algorithm and the positioning of displayed skill icons;
- main menu graphics updated;

#### Game Enhancement Mod:
- updated the "Gameplay_GameplayEnhancementPlugin.era" plugin to version 1.12.1:
    - fixed clipping of Adventure Map hints;
- removed the separate "BattleReplay.era" and "BattleSave.dll" plugins; their features are now provided by the WoG plugins;
- unused code removed;


### Version 2.291

#### WoG:
- updated the "ERA_SystemOptionsExtension.era" plugin to version 1.6.1:
    - the battle animation speed setting now also affects the animation speed of creature summoning spells;
- added missing graphic resources;


### Version 2.290

#### WoG:
- updated the "Interface_EnhancedCreatureInformation.era" plugin:
    - added the ability to toggle the display of inactive creature skills via the settings dialog; 
    - added a gold border for active creature skills to clearly indicate their presence; 
    - added the display of the equipped Commander's Banner alongside Creature Experience skills; 
    - added the display of current health and unit losses to the in-battle monster information panel;

#### Advanced Classes Mod:
- fixed an ERM error occurring at map startup;


### Version 2.289

#### WoG:
- updated the "Interface_EnhancedCreatureInformation.era" plugin:
    - fixed the creature description widget;
    - fixed the creation of active Stack Experience skill icons;

#### Advanced Classes Mod:
- reworked the generation of text regarding commanders' combat skills, fixing a game crash that occurred when attempting to open a creature's dialog during battle;

#### Other:
- updated plugins API SDK in `Tools/Era/SDK/` folder;


### Version 2.288

#### ERA:
- updated to version "3.9.31-port":
    - migrated the core to a modern Delphi compiler;
    - fixed operation under Wine;
    - fixed "W" variable behavior with a nonstandard number of heroes;

#### WoG:
- added the "Interface_EnhancedCreatureInformation.era" plugin:
    - added settings for enhanced creature dialogs in battles, armies, and recruitment;
    - added options to show creature and commander skills, plus an expanded battle panel with creature stats and active spell effects;
- removed the separate "numeric creature stats.era" plugin;
- updated the "RMG_CustomizeObjectProperties.era" plugin:
    - added support for additional two-way monolith networks;
    - added configurable object-generation limits by type and subtype for the map and zones;
    - improved saving of generation settings;
- updated the "ERA_SystemOptionsExtension.era" plugin:
    - improved saving of options through the standard game configuration;
    - added quick battle completion with Q through Quick Combat, restoring the battle settings afterward;
- updated the "ERA_JsonOverrides.era", "EraEditor_JsonOverrides.dll", and "ERA_LocaleManager.era" plugins:
    - improved JSON text overrides, refreshing overrides after language data reloads, locale selection, and text export;
- updated the "Assembly_MainPlugin.era" and "Interface_MainMenuAPI.era" plugins:
    - fixed main-menu plugin loading and improved online version checks and update notifications;
- updated the "wog native dialogs.era" plugin:
    - added scrolling through secondary skills in the NPC dialog;

#### Game Enhancement Mod:
- added "Interface_ArtifactsQuickSwitching.era", replacing the separate "Hero_Artifacts_Dlg.dll" plugin;
- removed "NPC_Skills_Scrolling.dll"; commander-skill scrolling is now included in "wog native dialogs.era";
- removed the obsolete "new_battle_interface_dlg.dll" plugin;
- updated "Gameplay_GameplayEnhancementPlugin.era" to version 1.12.0:
    - improved artifact and adventure-map hints, interface behavior, and resource panels;
    - fixed Mithril display in Creature Banks;

#### ERA Scripts:
- fixed achievement notification dialogs to show the correct achievement rank;
- now achievements for collecting resources and chests should not cause the game to freeze;

#### HD Mod:
- updated to version 5.8 R20;


### Version 2.287

#### WoG:
- updated graphics for random map editor objects;

#### Game Enhancement Mod:
- fixed the pre-battle save timing in the "BattleSave.dll" plugin;

#### ERA ERM Framework:
- variable name fixes;


### Version 2.286

- hotfix


### Version 2.285

#### WoG:
- main menu graphics updated;

#### WoG Scripts:
- "WoGification" mechanism tweaked;
- Metamorphs: script texts moved to JSON format;

#### ERA ERM Framework:
- added function `!?FU(EndTurn);`, allowing the current player's turn to be ended instantly;

#### Other:
> [!NOTE]
> the crash report tool — **Issue Wizard** — has been updated to version 1.4:
> - added the ability to add to comments;
> - attaching save files is now required when submitting a report;
> - text localization fixes;


### Version 2.284

- hotfix


### Version 2.283

#### Mixed Neutrals:
- added configurable battle stack counts and presets

#### Advanced Difficulties Mod:
- Updated to version 1.043:
    - improved neutral creature bonus settings; 
    - fixes for neutral creature bonuses;


### Version 2.282

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 2.3.1:
    - Severely limited the number of prisons on random maps;
    - Fixed a crash when regenerating random maps;
    - Restored the functionality of the "Full randomization of object generation settings" button;

#### ERA ERM Framework:
- Added a new function for instantly removing obstacles on the battlefield:
```
!?FU(Battle_RemoveObstacle);
!#VA(pos:x);
```

#### WoG Scripts:
- "Death Chamber" object: Obstacles on the battlefield now disappear instantly;


### Version 2.281

#### HD Mod:
- Updated to version 5.8 R14;

#### WoG:
- updated the "RMG_CustomizeObjectProperties.era" plugin to version 2.3.0:
    - object-extender registration now uses the versioned `RegisterObjectExtenderEx` API with a callback and explicit record size, stride, and storage format;
    - added safe handling of extenders built with different `UniqueObjectInfo` structure versions, as well as records added after initial registration;
    - added validation of registration data, memory ranges, and duplicate extender registrations;
    - Wagon objects are now displayed under General map objects instead of Treasures;
- updated the "Objects_CommonHotaObjectsPack.era", "Objects_CreatureBanksExtender.era", and "Objects_WoGObjectsExtender.era" plugins for the new object-extender API;

#### Other:
- updated the object-extender API SDK in `Tools/Era/SDK/ObjectExtenderAPI.hpp`;


### Version 2.280

#### WoG:
- updated the "Assembly_MainPlugin.era" plugin to version 1.10.0:
    - added automatic renaming of mod entries in `Mods/list.txt` when mod folders are renamed, followed by a game restart;
    - the new-version indicator now blinks when an update is available;
- updated the "RMG_CustomizeObjectProperties.era" plugin to version 2.2.0:
    - the object-generation settings dialog is now split into categories: general map objects, learning objects, income and resources, Creature Banks, creature dwellings, prisons and quests, WoG objects, treasures and Pandora's Boxes;
    - added separate configuration for Pandora's Box variants (creatures, gold, experience, and spells), including a list of available spells;
    - added separate configuration for prison variants;
    - expanded dialog-page support for objects registered through the object extender API;
- updated the "Objects_CommonHotaObjectsPack.era", "Objects_CreatureBanksExtender.era", and "Objects_WoGObjectsExtender.era" plugins to work with the updated object-generation dialog category API;
- updated the "ERA_LocaleManager.era" plugin to version 3.1.2:
    - improved saving of exported JSON files with correct Windows line endings;
- removed the obsolete `AfterWoG/no prisons on random maps` patches, as prison variant support is now built into the object-generation settings;

#### Advanced Classes Mod:
- updated to version 1.12:
    - fixed a possible crash when viewing an artifact description on the hero screen;
    - fixed the wrong third-upgrade creature name for hero specializations;
    - fixed the wrong commander spell icon for the Brute commander;
    - the mod now loads after "WoG Graphic fix";
- fixed the display of combination-artifact parts without duplicated descriptions;

#### Game Enhancement Mod:
- fixed combination-artifact part descriptions when Advanced Classes Mod is enabled;

#### TrainerX:
- fixed the display of the magic-school label and icon in the interface;
- Shift-clicking the Telescope or a hero portrait now hides the entire map only for the selected player;

#### WoG Scripts:
- fixed the hero's mana being set to 0 on round two of battles with new Creature Banks;


### Version 2.279

#### WoG:
- updated "RMG_CustomizeObjectProperties.era" plugin to version 2.1.1:
    - fixed a rare crash during "Water Mill" object generation; 
    - fixed a rare crash during spell generation; 
    - improved initialization of new object sounds;
- updated "ERA_SystemOptionsExtension.era" plugin to version 1.4.3:
    - enabled changing the state of new options from external scripts/plugins:
    ```
    int (__stdcall *GetOptionValue)( const char *key); 
    int (__stdcall *SetOptionValue)( const char *key, int value); 
    ```
    - improved the battle unit health bar settings dialog; 
    - fixed game loading logic from the battle screen;
- updated "XXL.era" plugin:
    - fixed settings saving for certain random map templates;

#### Game Enhancement Mod:
- updated "prima.dll" plugin:
- fixed a rare bug regarding game startup with heroes having maximum Primary Stats;

#### ERA ERM Framework:
- added initialization of certain values ​​into global variables to simplify script interaction:
    ```
    i^maxSpellId^: stores the index of the last available spell for the spellbook; 
    ```

#### Quick Saving Mod:
- fixed file naming when saving the game via the mod;


### Version 2.278

#### WoG:
- temporary removed the "Extended Object Limits.era" plugin;


### Version 2.277

#### WoG:
- added the "Extended Object Limits.era" plugin, allowing play on maps with an increased standard number of Adventure Map objects;
- updated "game bug fixes extended.dll" plugin:
    - added AI behavior fixes from the SoD_SP plugin; 
    - fixed Necromancy strength for virtual AI battles (SoD_SP);
- updated "RMG_CustomizeObjectProperties.era" plugin to version 2.1.0:
    - all objects in the generation settings dialog are now centered and uniform in size;
- updated "XXL.era" plugin: fixed the display of settings for random map templates;
- updated the "wog native dialogs.era" plugin:
    - changed the WoG options menu style; 
    - fixed an issue preventing the game from starting on some systems;
- updated the "Interface_MainMenuAPI.era" plugin to version 1.11:
    - added support for button styles that depend on the Main Menu's neutral background;

#### Game Enhancement Mod:
- updated "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.10.0:
    - improved the algorithm for displaying object tooltips (triggered by "ALT"); 
    - fixed the display of construction status checkmarks for towns on the Adventure Map when fewer than 7 towns are displayed;
    - fixed incorrect calculation of tooltip background size; 
    - removed unused code; 
    - fixed a rare "Map Drawing Error" that occurred at map startup;


### Version 2.276

#### WoG:
- the "XXL.era" plugin has been updated: the display of random map templates has been fixed;


### Version 2.275

## ATTENTION. The "Era Scripts Eng" mod folder has been renamed, so you must re-enable this mod in the Mod Manager;

#### WoG:
- updated the "wog native dialogs.era" plugin:
    - translation is now available for WoG options added via "zsetup01.txt" and ".ers" files; 
    - simply specifying the key name in the line is enough to trigger the replacement;
- all WoG option text has been converted to JSON format;

#### WoG Scripts:
- all WoG option text has been converted to JSON format;

#### ERA Scripts:
- the Russian and English versions of the mod have been merged into a single version to facilitate localization;
- all WoG option text has been converted to JSON format;


### Version 2.274

#### WoG:
- updated the "ERA_JsonOverrides.era" plugin to version 1.2.1:
    - fixed text replacement for the "Resource Silo" building;

#### Game Enhancement Mod:
- updated the "prima.dll" plugin:
    - fixed an issue where negative values ​​for hero primary stats were occasionally read; 
    - fixed an issue allowing heroes to have Power and Knowledge values ​​lower than 1;

#### ERA Scripts:
- completely replaced all strings from .ert files with JSON values;


### Version 2.273

#### WoG:
- updated the "game bug fixes extended.dll" plugin:
    - all "Resistances" granted by Creature Traits are now considered innate, allowing them to be ignored by the "Sphere of Vulnerability" artifact - @SadnessPower;
- updated the "ERA_LocaleManager.era" plugin to version 3.1.1:
- fixed the code page for the Vietnamese language;
- updated the "RMG_CustomizeObjectProperties.era" plugin to version 2.0.1:
    - fixed a crash occurring when attempting to generate a map containing objects with negative type or subtype values;
- updated the "XXL.era" plugin:
    - fixed an issue where map size settings would randomly reset; 
    - only supported templates and their settings are now available for interaction;


### Version 2.272

#### WoG:
- Updated "wog native dialogs.era" plugin:
    - Fixed a crash when displaying custom image types in dialog boxes above 36, but the maximum value is now set to 100;


### Version 2.271

#### WoG:
- Updated the "ERA_SystemOptionsExtension.era" plugin to version 1.4.2:
    - Fixed restoring quick battle settings;
    - Fixed the ability to "restart" the map and "load the game" during a battle against a remote human player;


### Version 2.270

#### ERA:
    - ATTENTION! Examples of how to use all the new features can be found in the "/Help/Era manual/era iii changelog.txt" file, or simply click on the ERA version in the game's main menu;
- ## era.dll core updated to version 3.9.31:
    - Added the exported function `int (__stdcall* RestartCurrentProcess)()`, allowing you to immediately restart the game client. Returns "FALSE" on failure;
    - Added support for the new HD-Mod tweak <Graphics.NewTrue32>, which sets a 32-bit palette for sprites. Added in HD Mod 5.7 R40 (currently disabled by default);
    - Fixed a bug with frozen attack animations on the adventure map and a battle flag.

#### WoG:
- Updated the "wog native dialogs.era" plugin:
    - Added a search box by option name, number, and description to the WoG options menu:
        - Changed the dialog style to improve readability;
        - Added a search box in the lower left corner, allowing you to instantly find suitable options by name, number, or description text;
        - Clicking on a suitable candidate instantly switches to the option, temporarily highlighting it;
    - Significantly improved the game's native messages:
        - You can now display any def, not just the specified types (0 to 36), by specifying its name directly in the ERM code (for plugins, simply pass the string address or a pointer to it):
        ```
        !!IF:Q2/^zmark1.def^/0/1/^text^;
        ```
        - You can now animate any def by specifying a frame number of "-1" (also works with original types from 0 to 36):
        ```
        !!IF:Q2/^zmgc01.def^/-1/1/^text^;
        ```
        - You can now display any image (pcx) by specifying its name directly in the ERM code (for plugins, simply pass the string address or pointer to it). If the image is of type Pcx16, pass "16" as the second argument:
        ```
        !!IF:Q2/^HPL000KN.PCX^/0/(PIC_TYPE_ART)/1/1/^text^;
        ```
        - It is now possible to display any EXTERNAL image (bmp/jpg/png/pcx/pcx16) by specifying its LOCAL name directly in the ERM code (for plugins, simply pass a string address or pointer to it). The second argument must specify the name of the external file (a relative path also works). The image will be of type Pcx16:
        ```
        !!IF:Q2/^myExtraPic.pcx^/^_HD3_Data\Common\close16.bmp^/1/^text^;
        ```
        - An exported function has been added that allows you to set the text for the next dialog to be displayed. This works for any in-game dialog (0-8 images). After the dialog is displayed, the text is deleted:
        `int (__stdcall* PrepareMessageBoxText)(char** textsBelow,char** rightClickHints, int size);`
    - Numeric bonus/penalty display added to the morale and luck icons;
    - A new message type (11) has been added that displays context in the status bar for a specified time:
        - Accepts the same arguments as MessageBox (IF:Q);
        - Text and up to two images are supported;
        - Displays for 5 seconds (5000 ms);
        - The last pair of arguments can be used to specify the duration and force a re-creation of the dialog;
    - Commander Stone of Might interaction dialogs have been replaced with the original ones, removing the dependency on the "lib1.res/bmp" directory;
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 2.0.0-alfa:
    - The plugin now connects modules to form a unified system, allowing content to be added independently of major changes;
    - The following plugins have now been added as plug-ins:
        - "Objects_WoGObjectsExtender.era" - responsible for generating WoG objects;
        - "Objects_CreatureBanksExtender.era" - responsible for adding, extending, managing, and generating Creature Banks;
        - "Objects_CommonHotaObjectsPack.era" - responsible for adding and generating some basic HotA objects;
    - Added the SDK to the relative path "Tools\Era\SDK\ObjectExtenderAPI.hpp";
- Updated the "ERA_JsonOverrides.era" plugin to version 1.2.0. Added support for replacing city-related names:
    - Replacing the name and description of standard buildings in cities:
    ```
    "era.towns.buildings.[building_id].name": string,
    "era.towns.buildings.[building_id].description": string
    ```
    - Replacing the name and description of unique buildings in cities:
    ```
    "era.towns.[town_type].buildings.[building_id].name": string,
    "era.towns.[town_type].buildings.[building_id].description": string
    ```
    - Replacing the names of city types and random city names on the map:
    ```
    "era.towns.[town_type].name": string,
    "era.towns.[town_type].names.[index]": string
    ```
- Updated the "Assembly_MainPlugin.era" plugin to version 1.9.0:
    - Added a fix for compatibility with the new HD-mod version;
    - functionality restored on Windows XP;
- "ERA_LocaleManager.era" plugin updated to version 3.1.0:
    - now when changing the language in the main menu, the game automatically restarts;

#### HD Mod:
- Updated to version 5.7 R40;

#### Game Enhancement Mod:
- Updated the "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.9.1:
    - Fixed the movement point calculation logic when plotting a path;
- Rewritten the "BattleSave.dll" plugin:
    - Fixed incorrect hero positions and appearance when saving the game when attacking while flying or unloading from a boat;

#### TrainerX:
- Added the ability to view object passability to the "F6" key (similar to the map editor);

#### ERA ERM Framework:
- Added the function `!?FU(AdvMap_SetInfoPanelText);`, which instantly displays text in the status bar (but it's better to use !!IF:M0/11/^text^, since both the font and centering are different):
```
!?FU(AdvMap_SetInfoPanelText);
!#VA(text:x) (timeToDisplay:x);
```
- Added the function `!?FU(AdvMap_SetInfoPanelDef);`, which instantly displays any def and its frame (however, rare visual glitches are possible when selecting multiple resources. I again recommend using
```
!?FU(AdvMap_SetInfoPanelDef);
!#VA(text:x) (defName:x) (defFrameId:x) (timeToDisplay:x);
```
- Added the function `!?FU(PrepareMessageBoxText);`, which sets the text for the next displayed message. The arguments are paired to set the text under the image and on the right mouse button;
```
!?FU(PrepareMessageBoxText);
!#VA(text[16]:x);
```

#### ERA Scripts:
- Achievements: preparing to change achievement notifications;

#### Other:
- Updated APIs relative directory "Tools/Era/SDK/";
- plugin functionality has been restored on Windows XP;


### Version 2.269

#### WoG:
- Added Spanish to the language selection dialog;
- Updated the "game bug fixes extended.dll" plugin:
    - Heroes now immediately learn spells in town after using the "Town Portal" spell;
    - Heroes now automatically exchange spells (using the "Scholar" skill logic) when a town teaches one of them;
    - Disabled spell casting tracking for AI in theoretical battles;
    - Fixed a crash when opening creature dialogue in battle.

#### Other:
- SD Mod Manager updated to version 0.98.83:
    - Fixed mod name display;
    - Moved the category settings button to the lower left corner;


### Version 2.268

#### ERA:
    - ATTENTION! Examples of how to use all the new features can be found in the "/Help/Era manual/era iii changelog.txt" file or simply click on the ERA version in the game's main menu;
- ## era.dll core update without changing the version (3.9.30):
    - fixed double firing of the "OnBattleRegeneratePhase" trigger;
    - fixed a bug that caused the "Frenzy" spell to last forever;

#### WoG:
- updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.6.0:
    - the settings dialog now displays the number, type, and town of units for Creature Dwellings;
    - the settings dialog now displays the number and type of units for Creature Banks;
    - Added controls for the following objects to the settings dialog:
        - Sacrificial Altar;
        - Flotsam;
        - Shipwreck Survivor;
        - Sea Chest;
    - Added the following keys for Creature Banks:
        Reveal a map area to a specified radius after looting:
        ```
        "RMG.objectGeneration.16.13.states.0.revealRadius": int
        ```
        Display text when visiting a Creature Bank that has already been looted:
        ```
        "RMG.objectGeneration.16.13.text.plundered": string
        ```
    - The "Full Randomization" option no longer overwrites the player's selected map generation settings;
    - Fixed the algorithm for replacing object properties with different mods (previously, the object from the lowest-priority mod worked);
    - Fixed the generation algorithm for 4-unit Creature Dwellings (type 20);
- Updated the "ERA_SystemOptionsExtension.era" plugin to version 1.3.1:
    - Fixed a potential stack corruption issue when calling functions from third-party plugins;
- Updated the "game bug fixes extended.dll" plugin:
    - now unit specialization also recursively affects the minimum speed of units when calculating the hero's max movement points;
    - Fixed the luck calculation error when opening the creature information dialog;
    - Added text files that fully anglicize the game;

#### ERA ERM Framework:
- The function ``!?FU(BattleStack_MakeActive);`` now triggers the Regeneration Phase;

#### Game Enhancement Mod:
- Removed deprecated functions;


### Version 2.267

#### WoG Scripts:
- Fixed failing to disable power stones when the option is unchecked in some cases; 

#### Enhanced Henchmen:
- Fixed Centaur cannot get Shooting even if reaching the needed rank;

#### ERA Scripts:
- Zombie-Flesheater: Restored for external mod compatibility;

#### Other:
- SD Mod Manager updated to version 0.98.81:
    - Added zhCN translation (thanks to author: Archer30).
    - Improved legacy mapping for language codes (see .json in lng, let me know if need more than one);
    - Can load translated docs info (from mod.json<.LngCode>.md file);
    - Used fold case for loading information about files in mods (i.e. EraPlugins and eraplugins are the same folder for this feature now);


### Version 2.266

#### WoG:
- The "ERA_SystemOptionsExtension.era" plugin has been updated to version 1.3.0:
    - Scrolling through elements now starts with the first functional button, not the second;
    - Allows registering and deleting buttons via plugins:
        - Registers a callback button for a function without arguments (__cdecl* callback) in the "Other Settings" section. The first argument is the unique key (string) of your button, the second is the button's name in the dialog (JSON keys are supported), the third is the description on the right mouse button (JSON keys are supported), and the fourth is the ID of the ERM function being called. This can be either a number or your named function. You can also use this function to change your button at any time:
        ```cpp
        int (__stdcall *RegisterPluginCallbackButton)( const char *tag, const char *name, const char *description, void (__cdecl*callback)());
        ```
        - removes your (or another) button from the dialog during the game if, for some reason, you no longer need it there;
        ```cpp
        int* (__stdcall *UnregisterPluginCallbackButton)(const char *tag);
        ```
> [!NOTE]
> - Buttons added via plugins are not automatically removed when leaving the map;

#### Advanced Classes Mod:
- Help information updated;

#### Game Enhancement Mod:
- minor fixes;

#### WoG Scripts:
- "Disable Script Messages" added to the new system options dialog;


### Version 2.265

#### ERA:
    - ATTENTION! Examples of how to use all the new features can be found in the file "/Help/Era manual/era iii changelog.txt" or simply click on the ERA version in the game's main menu;
- ## era.dll core update without changing the version (3.9.30):
    - plugins can now read JSON file values ​​at initialization, not just after the "OnAfterWog" event;

#### WoG:
- Updated the "ERA_SystemOptionsExtension.era" plugin to version 1.2.1:
    - Closing the dialog is now possible with the same hotkey as opening it: "O";
    - Minor fixes;


### Version 2.264

#### WoG:
- Updated the "ERA_SystemOptionsExtension.era" plugin to version 1.2.0:
    - Additional ERM buttons for dialog are now displayed in the order they were added;
    - Fixed a critical error in the dialog creation logic that could lead to memory leaks when closing the battle window;
    - Pressing the "Restart" button during a battle no longer closes the dialog (if needed, I'll do the same for the Adventure Map);
- Updated the "ERA_JsonOverrides.era" plugin to version 1.1.0:
    - Rewritten the algorithm for handling JSON keys;
    - Added support for initializing spell data with the following keys:
    ```
    "era.spells.%d.type":                    int,
    "era.spells.%d.soundName":               string,
    "era.spells.%d.animationIndex":          int,
    "era.spells.%d.flags":                   int,
    "era.spells.%d.name":                    string,
    "era.spells.%d.shortName":               string,
    "era.spells.%d.level":                   int,
    "era.spells.%d.school":                  int,
    "era.spells.%d.spEffect":                int,
    "era.spells.%d.manaCost":                int[4],
    "era.spells.%d.baseValue":               int[4],
    "era.spells.%d.chanceToGet":             int[9],
    "era.spells.%d.aiValue":                 int[4],
    "era.spells.%d.description":             string[4]
    ```
    - Fixed incorrect initialization of some artifact parameters;

#### Advanced Classes Mod:
- Added the missing "Combat_BallisticsIncreasesShootingRange.dll" plugin, which increases the range of the straight arrow from the "Ballistics" skill;
- Added the missing "Combat_LeadershipDecreasesFactionsNum.dll" plugin, which virtually reduces the number of factions in the army of a hero with the "Leadership" skill;

#### ERA Scripts:
- "Additional Upgrades" option: no longer disabled if third-party mods add creatures;
- "Non-Neutrals" option: no longer disabled if third-party mods add creatures;


### Version 2.263

#### WoG:
- Updated the "ERA_SystemOptionsExtension.era" plugin to version 1.1.0:
    - Changed graphics for multiple-choice settings;

#### ERA Scripts:
- "Zombie-flesheaters" option: temporarily disabled compatibility with mods that add creatures;


### Version 2.262

#### WoG:
- Updated the "ERA_SystemOptionsExtension.era" plugin to version 1.0.4:
    - Fixed an issue where the battle grid settings would not immediately change;
    - Fixed an issue where the selected Quick Battle mode was incorrectly saved;
    - Fixed ignoring Quick Battle settings;


### Version 2.261

#### WoG:
- Updated the "EraEditor_JsonOverrides.dll" plugin to version 1.1:
    - Added localization support for standard Adventure Map objects;
    - Added localization support for Creature Banks;

#### Game Enhancement Mod:
#### ERA Scripts:
#### WoG Scripts:
- fixed check for HD-Mod presence;


### Version 2.260

#### WoG:
- Updated the "ERA_SystemOptionsExtension.era" plugin to version 1.0.3:
    - The number of registered callback buttons for ERM functions is now not limited to 3 (three). A slider for scrolling them has been added;
    - Fixed a visual error when rendering a 10-element switch;
    - Added exported functions for externally managing the state of new settings. The key names are stored in the "heroes3.ini" and "default heroes3.ini" files in the "[Settings.Extra]" section:
    ```
    int (__stdcall *GetOptionValue)( const char *key);
    int (__stdcall *SetOptionValue)( const char *key, int value);
    ```


### Version 2.259

#### WoG:
- updated translation;

#### WoG Scripts:
- fixed crash when viewing WoG options;

#### Game Enhancement Mod:
- removed phantom message when right-clicking on the Adventure Map;


### Version 2.258

#### WoG:
- The "RMG_CustomizeObjectProperties.era" plugin has been updated to version 1.5.3:
    - added the ability to add and change ambient sounds for decorative objects;
    - fixed AI logic for visiting some new objects;

#### Unleashed Editor:
- disabled update check;


### Version 2.257

#### WoG:
- translation updated;

#### WoG Scripts:
- "Quick Battle Settings" option (233) removed;

#### Game Enhancement Mod:
- obsolete scripts removed;


### Version 2.256

#### WoG:
- Updated the "ERA_SystemOptionsExtension.era" plugin to version 1.0.2:
    - Aligned menu items horizontally;
    - Updated translations;
- Updated the "XXL.era" plugin:
    - Fixed a crash when entering a cheat to open/hide the entire map;
- Added sounds for visiting the "Sphinx" wog object and some wog creature banks;

#### Advanced Classes Mod:
- mod updated to version 1.11:
    - Fixed luck behaviour in combat and description
    - Slightly lowered the max amount of joiners from Diplo skill;
    - Leader Commander now shows scaling of Aura effect in description;
    - Secondary Skill Ballistics now reduced the distance of range penalty for shooters. -3 at GM;
    - Secondary Skill Leadership: removed extra damage after Morale proc;
    - Secondary Skill Leadership: allows mixing more units of foreign alignments in the army. +3 at GM;
    - Adventurer Perk Plunder: Now in 50% of cases refunds movement and in other 50% cases increases picked up resources;


### Version 2.255

#### ERA:
    - ATTENTION! Examples of how to use all the new features can be found in the file "/Help/Era manual/era iii changelog.txt" or simply click on the ERA version in the game's main menu;
- ## era.dll core update to version 3.9.30:
    - Added boolean option to heroes3.ini: "Text.OldClosingBracketOpt". It enables old-style buggy text rendering behaviour, where "}" character used to close all opened tags. It will be removed (unsupported) in Era 4+. Example:
    ```
    "{This is {a gold {message} and this is a white text part".
    ```
    - Added new integer option to heroes3.ini: "CodePage". If set, it specifies custom code page (encoding) to be used for decoding UTF-8 language json files. By default system code page is used. Example: 1251 for Windows-1251 (Cyrillic).
    - Added the following exported functions to era.dll:
        - Returns current language/locale string. The buffer must be freed by calling Era.MemFree:
        ```
        function GetLanguage: {O} pchar; stdcall;
        ```
        - Changes code page (encoding) used to decode UTF-8 strings in language json files:
        ```
        function SetCodePage (NewCodePage: cardinal): TInt32Bool; stdcall;
        ```
        - Returns current code page (encoding), used to decode UTF-8 strings in language json files:
        ```
        function GetCodePage: cardinal; stdcall;
        ```
    - Fixed an issue with incorrect reading of INI files, where a string could be empty;
- Updated the eramap.dll core (for the map editor);
    - "eramap.dll" now supports almost all the same exported functions as era.dll;
    - The map editor now reads the JSON language from the "heroes3.ini" file;
    - Added SDKs: "Tools/Era/SDK/eramap.h" and "Tools/Era/SDK/eramap.cpp";

#### WoG:
- ## Added a completely new plugin for game settings "ERA_SystemOptionsExtension.era":
    - Adds a unified window for all settings, replacing the original "system options" and "battle options" windows (the dialog size is preserved down to the pixel, so access to the main buttons won't affect muscle memory);
    - New options in the settings dialog:
        - Enable/disable smooth scrolling on the Adventure Map;
        - Enable/disable the creature battle queue (cannot be changed in battle);
        - Enable/disable background sounds for objects (looped ones);
        - Enable/disable autosave;
        - Enable/disable alternative mechanics and click sounds;
        - Switch the default quick battle type;
        - Enable/disable and manage creature health bars in battle;
        - Extended range of animation speeds in battle;
        - The dialog also allows you to:
        - exit to any game menu from battle (yes, even load);
        - view WoG options at any time during the game;
        - change the game language (this will not change the text for all game data without restarting);
        - manage the settings of other mods (if the authors add them, yes, yes);
    - provides the following exported functions:
        - Registers a callback button for an ERM function in the "Other Settings" section. The first argument is the unique key (string) of your button, the second is the button name in the dialog (a JSON key is supported), the third is the description on the right mouse button (a JSON key is supported), and the fourth is the ID of the ERM function being called. This can be either a number or your named function. You can also use this function to change your button at any time:
        ```cpp
        int (__stdcall *RegisterErmCallbackButton)( const char *tag, const char *name, const char *description, int ermFunctionId);
        ```
        - removes your (or another) button from the dialog during the game if, for some reason, you no longer need it there;
        ```cpp
        int* (__stdcall *UnregisterErmCallbackButton)(const char *tag);
        ```
- ## added new plugin "XXL.era" (@JackSlatter):
    - rewritten plugin to support high-resolution maps;
    - a huge number of improvements and fixes for the map selection screen and random map generation;
    - added XXL templates for random map generation;
- ## Added a completely new plugin for the MAP EDITOR "EraEditor_JsonOverrides.dll":
    - Replaces strings in some .txt files with JSON values (currently only works with artifacts);
    - Removes the requirement that the text file with the artifact list always be a specific size (the "artraits.txt" file can now be removed from mods);
    - Allows you to completely change the values for artifacts with the following keys:
    ```
    "era.artifacts.%d.name":                    string,
    "era.artifacts.%d.cost":                    int,
    "era.artifacts.%d.position":                int,
    "era.artifacts.%d.type":                    int,
    "era.artifacts.%d.description":             string,
    "era.artifacts.%d.comboArtifactId":         int,
    "era.artifacts.%d.partOfComboArtifactId":   int,
    "era.artifacts.%d.disabled":                bool,
    "era.artifacts.%d.hasSpell":                bool
    ```
- ## The "ERA_MultilingualSupport.era" plugin has been split into two separate plugins:
    - "ERA_LocaleManager.era" - published immediately with the version 3.0:
        - Allows you to select the language for reading JSON keys;
        - Now also changes the encoding (ERA 3.9.30), allowing you to display the correct characters for the selected language if the game mode is not set to "UTF-8";
        - Now allows you to export text from the game to the "/Runtime/Exports/[locale_name]/" subfolder
        - Provides the following exported functions:
        - Calls the language selection dialog at the specified coordinates with a specific style:
        ```cpp
        void (__stdcall *CallLocaleSelectionDlg)( int x, int y, int styleIndex);
        ```
        - Returns the current display name for the language selector (the return value goes to the game's text buffer, so no memory clearing is required);
        ```cpp
        char* (__stdcall *GetDisplayedName)();
        ```
    - "ERA_JsonOverrides.era" - published with version 1.0:
        - replaces strings in some TXT files with JSON values;
        - Allows you to completely change the values for artifacts with the following keys:
        ```
        "era.artifacts.%d.name":                    string,
        "era.artifacts.%d.cost":                    int,
        "era.artifacts.%d.position":                int,
        "era.artifacts.%d.type":                    int,
        "era.artifacts.%d.description":             string,
        "era.artifacts.%d.comboArtifactId":         int,
        "era.artifacts.%d.partOfComboArtifactId":   int,
        "era.artifacts.%d.disabled":                bool,
        "era.artifacts.%d.hasSpell":                bool,
        "era.artifacts.%d.event":                   string
        ```
- Updated the "game bug fixes extended.dll" plugin:
    - Removed extra characters from the random map name that were added when generating it with HD-Mod enabled;
    - Fixed witchcraft in auto-battle, even if the "witchcraft in auto-battle" setting was displayed as disabled;
    - Fixed the display of player settings when viewing maps;
    - Fixed the effect of changing music in battle on the random number generator in battle;
    - Fixed the effect of the "wait" animation on the random number generator in battle;
    - Fixed the effect of viewing dialogue with War Machines on the random number generator in battle;
    - Added a fix for AI behavior set via ERM on large maps;
    - Added a fix for AI behavior in battles against AI;
- Updated the "wog native dialogs.era" plugin:
    - Now the animation plays in the creature information window even when calling it with the right mouse button;
    - An animation now plays in the creature's dwelling preview window;
    - Holding down keyboard keys no longer causes the interface buttons to loop when they are bound;
    - The "mouse click" sound when clicking on commander skills upon leveling up has been removed;
- The "Interface_MainMenuAPI.era" plugin has been updated to version 1.10:
    - Fixed an issue with disabling basic add-on buttons via JSON;
- Some files have been optimized and renamed:
    - "era_main_menu_panel.pac" -> "era_InterfaceAssets.pac";
    - "rmg_settings_dlg.pac" -> "era_InterfaceAssets.pac";
    - The "wog_lang.zip" archive has been updated to the latest version;
    - the order of keys in json files containing creature names has been corrected;

#### Advanced Classes Mod:
- mod updated to version 1.1:
    - Fire Mage kill count is now back to 30% chance with attack and not on kill stack anymore (was steamrolling to fast under some conditions);
    - Corrected Fire Mage description;
    - Slightly lowered Eagle Eye spell acquire chance on early levels (-10% chance);
    - Fixed show Diplo stats in hero screen when clicking on skill, if skill was 9th or 10th;
    - Fixed show Necro select popup in hero screen when clicking on skill, if skill was 9th or 10th;
    - Bonus List (hero) in combat now shows only with CTRL+LMB or CTRL+RMB;
    - Recoded Aura of Command, Avender Commander Aura, General Aura Commander, made them better configurable in erm file and extended default range (code from Yuritsuki, thanks!);
    - temporarily disabled Master Dispel effect in combat, because it can mess up speed values for all players;

#### Game Enhancement Mod:
- Mod settings have now been moved to the new game settings dialog;
- The following mechanics have been removed from the mod, as their logic has been moved to the new "ERA_SystemOptionsExtension.era" plugin:
    - Battle type switching;
    - Smooth map scrolling;
    - Display unit health bars in battle;
    - All settings buttons have been removed from the Adventure Map interface;
- The size and position of the "Next Hero" button has been restored;
- Removed a fix that changed the AI value of creatures at the start of a map;
- Removed error messages when calling functions related to dialog elements if the element's id was less than zero.

#### WoG Scripts:
- Enhanced War Machines III: Fixed the current vehicle count display position;
- Monster Week: Improved the monster type selection algorithm;
- Witch Commander's Huts: Fixed the skill display image;
- Other fixes;

#### ERA Scripts:
- "Hero Limit" option: Fixed the ability for AI players to purchase heroes above the limit;
- "Achievements" option: fixed the border color for pop-up dialogs;
- "Zombie-flesheaters" option: added compatibility with mods that add creatures;
- The "view hero in the tavern with right-click without collapsing the window" mechanic has been disabled due to inconvenience;

#### WoG Graphics Fix Lite:
- Graphics updated to the original mod's version 2.26.0;

#### XXL:
- The mod has been removed, as its logic has been moved to the new "XXL.era" plugin in the "WoG" mod.

#### BattleSpeed:
- This mod has been removed, as its logic has been moved to the new "ERA_SystemOptionsExtension.era" plugin in the "WoG" mod.

#### Other:
- SD Mod Manager updated to version 0.98.79:
    - Open mods folder would open mods folder instead of opening managed folder;
    - Added option (local for platform) "Use legacy mod disabling". Using this option will remove "Disabled" state for mods (i.e. MM has Enabled/Disabled/Archived, old MM had Enabled and Archived only (and Archived was named Disabled), but new names Enabled/Archived stays as is);
    - Fixed problem with loading presets created before fold_case for mod ids was introduced;
- Updated the Era core source and SDK.


### Version 2.254

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - Fixed the function for calculating creature experience when adjusting rank;

#### TrainerX:
- Fixed a crash that occurred when attempting to display the description of a spell scroll;


### Version 2.253

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Fixed a bug where creature experience was incorrectly calculated when calling the HE:C and EX:C ERM commands;
    - Fixed a bug where the "Cavalry Bonus" skill target was incorrectly determined for subsequent functions when calculated by the AI player;


### Version 2.252

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - For AI players, the loss and corruption of creature experience when upgrading units in the town has been fixed;
    - For AI players, the loss and corruption of creature experience when upgrading units in the Hill Fort has been fixed;
    - The Commander no longer places ballistas for heroes defending within town walls (original game mechanics);
- The "RMG_CustomizeObjectProperties.era" plugin has been updated to version 1.5.3:
    - The ability to set the base value of an object for "Creature Dwellings" has been added (previously it was dependent on the AI value of the creatures living there). Here's how to set the base value for the Cloud Temple without relying on the AI value of the Giants living there:
    ```
    "RMG.objectGeneration.17.44.value": 1234
    ```
    - The object generation dialog is now accessible without HD-Mod (but requires the button in the main menu);
    - Generation of Keymaster's Tents and Border Guards is now disabled by default;

#### WoG Scripts:
- The "Automatic Upgrade of Level 7 Creatures" map rule: the greatly inflated XP amount for an upgraded units has been fixed.


### Version 2.251

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Added the "King 1" flag to the "Gorynych" unit, increasing attack against this unit if the attacker is under the effect of the "Slayer" spell;

#### WoG Scripts:
- "Neutral Towns and Creature Banks Population Growth" option: Fixed the check for a special flag when increasing Creature Bank security and rewards;

#### Other:
- SD Mod Manager updated to version 0.98.77:
    - Pressing F5 also reloaded mod description files;
    - Windows 7 support restored;


### Version 2.250

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Now, starting hero setup and purchasing heroes immediately adjusts their army XP;
    - For AI players, fixed the issue of AI XP loss and corruption in the following cases:
        - When visiting a town;
        - When purchasing creatures in a town;
        - When exchanging an army with a town;
        - When exchanging an army with another hero;
        - When exchanging an army with a garrison;
        - When purchasing creatures outside a town;
        - When purchasing a hero;
        - When receiving creatures as a reward;
        - When joining creatures on the map;
    - The War Fanatics' double-shot ability has been restored;
- Updated "wog native dialogs.era" plugin:
    - In the Creature XP preview dialog, the "Space" hotkey is now disabled for the "View Upgraded Creature" button;

#### ERA ERM Framework:
- Added initialization of some values to global variables to simplify interaction with scripts:
    ```
    i^maxArtifacId^: Stores the index of the last available artifact;
    i^maxHeroId^: Stores the index of the last available hero;
    i^maxMonsterId^: Stores the index of the last available monster;
    ```

#### WoG Graphics Fix Lite:
- Updated graphics to the original mod version 2.25.1;

#### TrainerX:
- Fixed a bug when opening another player's hero window if the current player already has the maximum number of heroes;

#### Game Enhancement Mod:
- Optimized old code;


### Version 2.249

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - Fixed the "Join Neutral Army Units" ability when fighting between two players. Additionally, a desynchronization issue that could occur in such battles has been fixed;
    - Fixed the display of units in all basic game dialogs if their number exceeds 99999;
- Removed resource panels added to WoG that were used without the HD Mod;

#### WoG Scripts:
- Fixed the placement of the "Random Monster" object when replacing some objects with others;
- Minor script optimization;

#### Game Enhancement Mod:
- Updated the mod description;
- Removed outdated files;


### Version 2.248

#### ERA:
    - ATTENTION! Examples of how to use all the new features can be found in the file "/Help/Era manual/era iii changelog.txt" or simply click on the ERA version in the game's main menu;
- ## era.dll core update to version 3.9.29:
    - Extended SN:F syntax with the ability to call arbitrary plugin or DLL functions: `SN:F^plugin_name:function_name^/...`.
    If the plugin name is specified without a period, the ".era" and ".dll" extensions are checked in turn. Otherwise, the name is used unchanged. The result is cached.
    Example:
    ```
    SN:F^era:ShowMessage^/^Hello, world!^;
    ```
    Even the 'era.dll' file itself can be called this way, although in this case it is recommended not to specify the DLL file name at all.
    - Fixed a bug in the original game: Real-time timer processing depended on whether the computer had been active for less than 23 days (overflow in the timeGetTime function).

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - Fixed a game freeze when checking for upgraded creature versions for some creature-specialist heroes;
    - Fixed an incorrect detection of the Creature Experience ability owner when attempting to cast a spell after an attack;

#### Game Enhancement Mod:
- "Gameplay_GameplayEnhancementsPlugin.era" before version 1.8.3:
    - the new building construction status tooltip is no longer displayed when right-clicking on enemy towns (but retains this effect with the maximum effect of the "Vision" spell);
    - the new building construction status tooltip now also works in the "Kingdom Overview";

#### ERA Scripts:
- the "AI Behavior Fix" option has been removed due to its inoperability;

#### Other:
- SD Mod Manager (@SyDr) updated to version 0.98.75:
    - Fixed problem where compatibility info was not loaded for archived mods
    - Sending mod to archive would also disable dependent mods
    - Updated MSVC toolset to v145
    - English would be loaded if selected language cannot be loaded
    - When sorting mod names would be compared without case


### Version 2.247

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Temporarily disabled the latest change to support Magog shots due to script incompatibility;


### Version 2.246

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - Completely rewritten the functionality and logic of non-damaging spells implemented by WoG creatures and Creature Experience: after an attack, the calculations for which were performed before the attack itself:
        - Now, the relevance of a spell and the ability to cast it are calculated after the action is performed;
        - In-game logic is now used to check immunities to cast spells, allowing you to control their casting through third-party plugins and scripts;
        - It is now possible to cast multiple spells after an attack, issued by the "99" ability, and not just 1 (previously only the last one in the list worked);
        - The experience ability "No-damage spell after attack" is now available for Hell Steeds and Sorceresses;
    - Magog attacks (area attacks with a fireball) now trigger the "OnAfterShoot" trigger (a solution for Liches' death cloud attack will be implemented later);
    - Improved automatic spell casting in combat:
        - Both automatic and quick combat now honor the in-game "spell casting" auto-battle option for human players, correcting the inconsistency between quick and automatic combat when spellcasting is available;
- Updated the "wog native dialogs.era" plugin:
    - Minor fixes for compatibility with the latest changes;

#### Game Enhancement Mod:
- Changed the battle type selection script to be compatible with the latest changes;


### Version 2.245

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - The AI player now correctly uses the "Cavalry Bonus" ability acquired through creature experience, commander skills, or third-party plugins that use the "int IsChampion()" function in their logic;

#### ERA Scripts:
- Returned the old "Additional Upgrades" option to page 6:
    - This option now only adds missing upgrades from a similar script in the "WoG Scripts" mod;
    - Automatically upgraded creatures will no longer be assigned to any faction; use option 821 "Non-Neutrals" located nearby;
    - This option no longer works if the maximum number of creatures has been changed;
- Non-Neutrals: This option no longer works if the maximum number of creatures has been changed;
- Third Class: fixed the error when clicking on an empty skill in the hero level-up window;
- The order of options has been slightly changed:
    - The "Non-Neutrals" option has been moved to page 6;
    - The "Battle Experience" option has been moved to page 7;

#### Other:
- Sublime Text updated to version 4200;


### Version 2.244

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - The "Berserk" spell cast as a result of a retaliatory strike or shot will no longer reset at the end of its duration to avoid losing its effect;
    - Creature specialists now grant a bonus not only to the upgraded version of their creatures, but also to any subsequent upgrade (cyclical check);
    - Minor fix to wall attack logic for creatures that don't have this flag by default, but were added by mods;
- new wallpapers are now packed in a pac file, allowing them to be replaced by other mods;

#### Game Enhancement Mod:
- "Gameplay_GameplayEnhancementsPlugin.era" to version 1.8.2:
    - Rewritten code for displaying mithril;
    - Mithril is now visible in all dialogs that display the resource panel;
    - Changed the display type for resources above 1 million;
    - Fixed the tooltip when hovering over resources;
    - Fixed the tooltip displaying the path length when pressing the "ALT" key;
- Minor script optimizations;


### Version 2.243

#### WoG:
## - Added official main menu background for HoMM 3 ERA:
    - Artist: Rizzon;


### Version 2.242

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.5.2:
    - Fixed a rare bug with an incorrect Creature Bank index;

#### WoG Graphics Fix Lite:
- Updated PNG graphics;


### Version 2.241

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.5.1:
    - Fixed a crash when attempting to claim a reward for winning a Crypt/Abandoned Ship/Shipwreck;
    - Fixed receiving custom rewards;
    - plugin stability has been improved;


### Version 2.240

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.5.0:
    - Improved data loading from JSON files for Creature Banks;
    - Optimized AI behavior when calculating Creature Bank values for Creature Banks;
    - Added support for "victory" messages for Creature Banks;
    - Fixed a bug with creature rewards for Creature Banks if data was missing.


### Version 2.239

#### Game Enhancement Mod:
- Removed the reduction in hero scouting radius from the "April Fools' Day joke":
    ## PRESS "F12" TO APPLY CHANGES TO A GAME THAT'S ALREADY STARTED!


### Version 2.238

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    ## Through extensive research and painstaking work, support for consistent and correct RNG (Random Number Generator) operation in battles has been added to the game:
        - Now the results of "quick battle" and "auto battle" are always identical unless time-based scripts (VR:T) are involved in the battle;
        - Now damage and ability triggers are always repeated when the sequence of actions is followed;
        - Improved RNG performance;
        - Prepared the platform to handle simultaneous animations of all creatures;
    - Now, when an attack is completely blocked, the damage received text is not written in the battle log;
- Updated the "wog native dialogs.era" plugin:
    - Receiving troops from the Inferno Commander (Succubus) skill no longer displays an excessive message about charming units. The text has been moved directly to the army joining dialog;
    - The "quick battle" mechanics, activated by pressing "Q," have been changed. Heroes' mana is no longer drained during the battle, and the original option to disable magic is now enabled;
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.4.2:
    - Fixed previews of large objects in the settings dialog;
- Fixed graphics for the "Mage's Colosseum" object;

#### WoG Scripts:
- Enhanced War Machines III: the display of the current number of vehicles in the hero meeting window when transferring them has been fixed;
- Fixed event looping caused by incorrect RNG management;
- Minor fixes;


### Version 2.237

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.4.1:
    - Partial preparation for splitting the plugin into multiple versions;
    - Improved plugin performance;
    - Fixed an issue where AI players would get stuck when visiting Creature Banks;
    - Restored functionality of custom Universities and some other new objects;
    - Improved the generation algorithm for Creature Dwellings with 4 creatures (type 20);
    - In the RMG Settings Dialog, objects are now displayed from the "zobjcts.txt" file, rather than the "zaobjts.txt" file.


### Version 2.236

#### Advanced Classes Mod:
- File optimization;
- Localization fixes;

#### Game Enhancement Mod:
- Updated the "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.7.5:
    - Updated the hint displaying the number of taverns providing information in the Thieves Guild dialogue:
        - Added support for calling through the HD Mod with the "G" key;
        - Added localization;
        - Fixed the position and size of the hint;
- Minor translation fixes;


### Version 2.235

#### WoG:
- The "game bug fixes extended.dll" plugin has been updated:
    - now, when units completely block damage, the damage inflicted message will no longer be displayed;

#### Advanced Classes Mod:
- mod updated to version 1.1:
    - adding 2 new levels for each Warmachine Upgrade and Enchantment, making it 3 in total. Also introduced ultimate WM upgrades/enchantments. These are hard to obtain and limited.
    - Introduced a new stat called Warmachine Efficiency, this stat can be obtained by upgrading your WM, a few skills, heroes or artifacts.
    - added four new stat counters: Raid Bosses killed, Battle commanders killed, Creature Banks taken, Arenas cleared. (I will add even more statistics in the next patch)
    - Restructured the Bonus list and added more description on text field right-click (especially about Warmachine Efficiency)
    - The Third Class option is now available in Advanced Classes, providing a hero leveling screen with a choice of three skills.
    - In hero screen, added new description and information when clicking on the warmachines on the hero doll.
    - Arlach speciality changed, he is now Warmachine Efficiency specialist.
    - Commander scaling stats artifacts are now better reflected in the commander stats that are shown in the cmd dialogue.
    - Total value of Necromancy power is now available to see in the bonus list.
    - Added the Warmachine Efficiency to 4 artifacts, improving their usefullness.
    - Added script to calculate gametime duration for each player
    - Casting spells will now override effect of previous same applied spells with current spell modifier strength. Applying correct spell effects now.

    - All commander artifact scaling halved. Example: previously you would gain +1%HP for each battle, now you need two battles.
    - All commander artifacts can be unequipped without loosing the counter. Commander can also die and bonuses wont vanish. (QoL improvement ;-))
    - Increased power of Summoner Heroes (free cast at level 25) and increased spell trainer effectiveness
    - Increased Necromant Commander scaling when raising undeads
    - Reduced Fighter commander damage scaling with kill count, to bring it more in line with other classes. 
    - Reduced Fire Mage damage scaling
    - Changed details on the accumulation of Fire Mage kill count. Now accumulates kills based on the number of units killed, and does not receive a random bonus.
    - Fire Mage class now profits from Orb of Fire
    - Constructor Commander can only summon once per battle round
    - Slightly buffed several minor combination artifact sets with better stats or bonuses. The sets now provide better bonus for warrior class and not only mage classes. 
    - Scouts now have a reduced Evasion Rate increase at high kills, capping at 75%.
    - slightly lowered scaling of pacifist ability from Astral Spirit commander.
    - slightly lowered bonus damage to ballista from Ogre commander to lvl:9+1: Previously it was lvl:6. 
    - lowered base damage of ballista from 4-6 to 3-5.
    - removed ballista double damage from Artillery skill. Missing double damage now must be countered with WM Efficiency.
    - slightly lowered the scaling of the Shield spell for very high Magic Strength values (based on feedback from Chinese Community).
    - Casting Clone Spell costs additional spell points, based on number and target level. Clone can be by far the "best damage" spell. This balances the costs a bit. Ratio may change in the future.
    - Slightly lowered the chance to evade attacks with Pegasus Harness set.

    - Fixed Soul Eater (passive) reanimating skeletons during fight would not work properly for attacker and defender side.
    - Fixed an issue where equipping multiple summoning scrolls at the same time completely lost its effect.
    - Fixed an issue where the Hunter's Commander would change speed to 0 in some cases.
    - Fixed an issue where the Commander's ability to poison, regenerate health, and block could be removed after combat.
    - Fixed the damage calculation of Trotsa's Commander Block perk (capped at 100% chance to block 95% damage).
    - Fixed an issue where when a Commander changed jobs in battle, the number of kills after a battle replay would not return to its pre-battle value.
    - Fixed bug with Boots of Polarity (they always gave movement bonus),instead of just 33% of the time.
    - Fixed Summoned creatures or clones no longer lose speed in the second battle round in some cases.
    - Fixed Heal Capacity calculation for hero ID 0 when playing at the defender side.
    - Fixed General commander stat boost was granted every time and ignored mastery status.
    - Fixed Fire Mage sometimes not able to get Ancient promotion (thanks 神月初雪)
    - Fixed possible error when selecting Ancient commander class in selection screen (thanks 神月初雪)
    - Fixed Spell Trainer table in hero screen not working because of missing hero ID.
    - Fixed behavior of spell damage calculation when opening spell book from Adv map.
    - Fixed Avenger commander Mastery (was always active).
    - Fixed learning spells with Eagle Eye now requires correct EE skill level. Previously it ignored that check.
    - Reworked all cripple strike effects (reduced stats for targets used for Master Slaughter Thaumaturgy, Shaman Commander abilities, etc.) (thanks to Archer).
    - The Supply Car's Booby ability now triggers after being attacked by melee (instead of before).
    - Magic Artillery (from EE skill) ability to shoot enemies while entering the battlefield now does not kill an entire group of enemies (minimum 1 health). This can avoid the problem of post-war game freezing in some cases.
    - Mithril Armor, Sharp Sword, and Dragon's Eye Ring have been reworked so that the projected damage values displayed on the screen now include their increased/reduced damage.
    - Added a battle log for the Druid's natural resistance.
    - Statement's Medal passive now works with all creature banks (also customs ones), previously it only worked for some CBs.
    - Magic mushrooms, and Estate options are disabled by default in the mod.
    - Restored missing compund set descriptionm which was lost due to changes in the GEM mod
    - Fixed Torosar native block ability disappearing during combat
    - Fixed Champions Honor Set bonus partly not working (thanks to TheInvisible)
    - Corrected Luck proc in combat. Negative Luck might still be a problem with the newest launcher updates.

#### Game Enhancement Mod:
- Fixed a bug that occurred when starting maps with modified town buildings;


### Version 2.234

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - added the ability to disable the ban on adding war machines by commanders in creature banks via the key
    ```
    "gbfe.disable_fix.npc.creature_banks_war_machines": bool
    ```

#### Other:
- The new Mod Manager (@SyDr) has been updated to version 0.98.73, and the executable file name has been changed to "Mod Manager.exe":
    - Fixed some bugs;
    - Reduced .exe file size;
    - Updated language files (English now also includes keys, not just a small list of categories);
    - Added some minor features;
    - Added an option to warn or inform after the fact which mods have been (or will be) disabled during auto-sorting (disabled by default);
    - Same as above, but with sorting disabled, it will only show directly incompatible mods;
    - Removed automatic update checking in the portable version;


### Version 2.233

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - Fixed the persistence of the cheat code for constructing all buildings after exiting the game;
    - Fixed the inability to resurrect Golden Dragons (and other units) with the "Sacrifice" spell due to immunity to the "Resurrection" spell (the default 4th level spell);
- Added the "Mercenary Guild" object to the random map object generation list;

#### Game Enhancement Mod:
- Updated the "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.7.4:
    - Display of available buildings now supports building indices higher than 43 (support for new buildings from the "new_towns.era" plugin);
    - Minor map scrolling fixes;

#### ERA Scripts:
- Maximum Secondary Skills: Fixed the hero's secondary skills resetting when using certain plugins and mods when reloading the map;

#### ERA ERM Framework:
- Added a new function "!?FU(Battle_RedrawGridShadow);" that corrects the rendering of unit movement ranges in battle if their speed has been changed;


### Version 2.232

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.32:
    - Fixed the display of artifact names and descriptions;

#### ERA Scripts:
- Backpack Artifacts: Fixed the functionality of gold-producing artifacts;


### Version 2.231

- hotfix


### Version 2.230

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Fixed Creature Experience overflow when joining or moving units;
    - Fixed an incorrect experience calculation formula when moving a hero to a town garrison;

#### Game Enhancement Mod:
- Removed "gem_crexpo_fix.erm" script
## It is recommended to start a new game or press F12 after loading an old one.

#### Other:
- Optimized pac files for some mods;
- Removed unused files.


### Version 2.229

#### ERA Scripts:
- Land Navigation: script rewritten, movement point calculation corrected;

#### TrainerX:
- corrected recalculation of hero movement points after closing a dialogue;


### Version 2.228

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.31:
    - Added the "Sanctuary" object to the Generation Settings dialog;
    - Fixed Snow Market generation (now uses the normal Market's object counter);

#### WoG Scripts:
- Minor object replacement fixes;

#### ERA ERM Framework:
- Added a new function "!?FU(DL_SetPlayerColor)" to set the correct player color for custom dialogues (DL):
    ```
    !?FU(DL_SetPlayerColor);
    ; Set a proper dlg background frame color. Call DL:N before trying to use this function.

    !#VA(dlgId:x); DL dialogue ID;
    !#VA(playerId:x); Optional. ID of the player whose color to set. By default, the color is set to the player interacting with the dialogue;
    ```

#### Other:
- Updated the DEP disabling manual (Help/DEP_tutorial.html);


### Version 2.227

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.30:
    - All available defs for the corresponding types and subtypes are now displayed in the Generation Settings dialog;
    - Fixed the logic for creating lists for generating objects;
    - Improved performance;

#### WoG Scripts:
- WoGification:
    - Objects placed by scripts will now match the terrain they are placed on;
    - Fixed the placement of the "Random Monster" object instead of the "Book of Spells" artifact;
- Mithril Upgrades: Corrected the description for the Monolith upgrade text;


### Version 2.226

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - The resource cheat now also adds 100 mithril;

#### Game Enhancement Mod:
- Updated the "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.7.3:
    - Fixed the method for updating mithril information;

#### WoG Scripts:
- Improved Commanders: Fixed the display of the resource selection message when picking up Power Stones;


### Version 2.225

#### WoG:
- Updated the "Interface_MainMenuAPI.era" plugin to version 1.8:
    - New main menu interface buttons are now hidden when opening the "Credits" and "High Score" menus;
- Updated the "ERA_MultilingualSupport.era" plugin to version 2.4:
    - Added compatibility with plugins that change the number of heroes;


### Version 2.224

#### WoG:
- Updated the "Interface_MainMenuAPI.era" plugin to version 1.7:
    - Fixed flickering of the main menu interface buttons


### Version 2.223

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.29:
    - Fixed an issue with generating new objects;
- Fixed the player color for the destroyed Village Hall;


### Version 2.222

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - Shadows are now drawn on the Adventure Map for objects with the "flat" property;
    - The Village Hall will now appear on the Adventure Map when destroying buildings in towns without forts;

#### Game Enhancement Mod:
- Updated the "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.7.2:
    - Added a construction tip to the right-click town preview dialog and to the town screen itself;


### Version 2.221

#### Game Enhancement Mod:
- Removed the "1" symbol from the top icon in the town list;


### Version 2.220

#### Game Enhancement Mod:
- Updated the "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.7.1:
    - Fixed the tooltip disappearing when building construction in cities is complete after the hero movement is complete;
    - Disabled the tooltip display during AI turns to avoid rendering bugs;


### Version 2.219

#### WoG:
- Updated the "wog native dialogs.era" plugin:
    - The active hero window can now be opened in Black Market and Artifact Merchant dialogs;

#### WoG Scripts:
- Monster Week: A relevant image is now displayed when a new week begins;


### Version 2.218

#### ERA:
    - ATTENTION! examples of using all innovations are in the file "/Help/Era manual/era iii changelog.txt" or just click on ERA version in the game main menu;
- ## update era.dll core to version 3.9.27:
    - Fixed a desynchronization bug in PvP network combat that occurred when one client’s CPU supported SSE 4.2 while the other did not. The two systems were using different CRC‑32 hashing algorithms, which caused mismatched state updates. The patch normalises the hashing routine and updates the exported `Hash32` function so that it produces identical results on all platforms regardless of CPU capabilities.
    - Fixed text truncation in multiline text dialogs.

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Fixed a crash during AI morale calculations in an army with the Angel Alliance;

#### Game Enhancement Mod:
- Updated the "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.7.0:
    - Added additional building construction status icons to the Adventure Map and Town View windows:
        - All built — yellow checkmark;
        - Buildings available for construction, but not enough money — crossed-out gold coins;
        - Buildings available and sufficient resources — hidden icon;
        - Controlled via the "gem_plugin.building_hints.enable" json key;
### Version 2.217

#### WoG:
- Updated "wog native dialogs.era" plugin:
    - Fixed memory leaks and crashes in dialogs with dynamic font changes;
    - Added "Esc" hotkey to close the WoG options menu;
- Updated "Interface_MainMenuAPI.era" plugin to version 1.6:
    - Added the ability to easily sort added buttons:
    ```
    Added 2 flags for widgets:
    ON_TOP - to display the widget closer to the top of the list;
    AT_BOTTOM - to display widgets closer to the bottom of the list;
    ```
    - Updated API for the relative directory "Tools/Era/SDK/MainMenuAPI.hpp";
    - Minor fixes;
- Updated the "Assembly_MainPlugin.era" plugin to version 1.82:
    - Added support for the new API;
    - The "Notifications" button in the main menu is now displayed as low as possible;
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.29:
    - Added support for the new API;
    - The "Generation Settings" button in the main menu is now displayed as low as possible and only in the "Singleplayer" menu;
- Updated the "ERA_MultilingualSupport.era" plugin to version 2.3:
    - Added support for the new API;
    - The "Language" button in the main menu is now displayed as high as possible;


### Version 2.216

#### WoG:
- Updated the "game bug fixes extended.dll" plugin:
    - Added even better compatibility with the "Typhon" plugin;
    - Fixed creatures gaining experience outside of battle (for example, the "start heroes at level 5" option);
    - Fixed creatures not being able to gain experience if the hero's level reached the maximum for the map;

#### Game Enhancement Mod:
- Updated the "Gameplay_GameplayEnhancementsPlugin.era" plugin to version 1.6.4:
    - In "Hot-Seat" mode, added interface elements are now correctly colored in the human player's color (even before a turn is accepted);
- Re-enabled the display of a message about a hero reaching the maximum level. This message will only appear once for each hero.


### Version 2.215

#### ERA ERM Framework:
- Added a new function that allows you to get a list of active mods (names of folders with mods):
    ```
    !?FU(GetModList);
    !#VA(arrayId:x); returns string array of the loaded mods (list.txt)
    !#VA(toLower:x); OPT set mod name to lower case or keep original; is FALSE by default
    !#VA(reverse:x); OPT reverse mod list order; is FALSE by default
    ```

#### Game Enhancement Mod:
- Restored optimal game version acquisition;
- Minor internal function fixes;

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Fixed a crash when attacking creatures in melee combat with the "ERA+" mod active;


### Version 2.214

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Fixed a crash when attacking creatures in melee combat with the "ERA+" mod active;

#### TrainerX:
- Fixed recalculation of hero movement points after closing a dialogue;

#### WoG Graphics Fix Lite:
- Mod updated to version 2.23.0;

### Version 2.213

#### WoG Scripts:
- Sorcery I: Fixed several objects setup corruption caused by remote visit;


### Version 2.212

#### ERA ERM Framework:
- Fixed constants for hero class indices;

#### WoG Graphics Fix Lite:
- Fixed the passability mask for the "Town Gate" object;


### Version 2.211

#### Other:
- SD Mod Manager (@SyDr) updated to version 0.98.69:
    - Added compatibility with Heroes Launcher v1.2.0;
    - Added a "Create new mod" option in the "Tools" tab;


### Version 2.210

#### WoG:
- Updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.28:
    - added functionality of the plugin without HD Mod;
    - Fixed duplicate creature banks in the object settings dialog;
    - Artifacts that are part of collections can no longer be quest objects on random maps;
- Minor localization fixes;

#### Game Enhancement Mod:
- Removed duplicate code for old fixes and changes;


### Version 2.209

- hotfix


### Version 2.208

#### WoG:
- Updated "game bug fixes extended.dll" plugin:
    - Fixed lycanthropy vulnerability check for commanders and gods;
    - Optimized lycanthropy mechanics in quick combat;
    - Removed immunity to fire magic from Ghosts and Messengers of all elements;
- Corrected the name and description of the "Ghosts" unit;


### Version 2.207

#### Game Enhancement Mod:
- Added a placeholder "StartArmyAllSlots.bin" to avoid a crash at the start of the game;

#### Other:
- removed extra files;


### Version 2.206

#### WoG:
- updated the "AssemblyMainPLugin.era" plugin to version 1.81:
    - now the notification panel is hidden when viewing "Credits";
    - fixed the incorrect display of the colored strip under the notification name if the text is too long;
- updated the "game bug fixes extended.dll" plugin:
    - now when hovering over monsters with the "Vision" spell, their exact number is shown in the status bar;
- updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.27:
    - fixed the inoperability of new objects;

#### Game Enhancement Mod:
- updated the "GameplayEnhancementsPlugin.era" plugin to version 1.6.3:
    - fixed a crash from the game when viewing information about artifacts after a meeting of two heroes;


### Version 2.205

#### WoG:
- updated plugin "game bug fixes extended.dll":
    - fixed pikemen spawning in refugee camps;
    - now in player's towns if there is a fort there will always be 2 levels of creatures built;
    - now heroes always have 3 units of creatures at the start;
    - fixed infinite loop when calculating army value for exchanging creatures in the AI army;
    - now AI will always receive artifacts and experience for a defeated enemy;
    - improved negative luck code;
    - fixed display of unexplored monoliths and underworld gates when casting View Earth/Air;
    - fixed saving of extra berserk round and defense on unit;
    - blocked ability to cast Dimension Door in inaccessible zones and to the same position where the hero is;
    - fixed possibility of vampirism when attacking clones;
    - sacrificed Phoenixes are no longer resurrected;
    - daemonic resurrection now places a sacrifice flag on the killed unit;
- updated "wog native dialogs.era" plugin:
    - View Earth and View Air effects are now saved until the end of the player's turn, information is available through the View World screen;
- updated "RMG_CustomizeObjectProperties.era" plugin to version 1.26:
    - rewritten logic for adding Extenders for future support of plugin modularity;
    - improved function for getting object names;
    - API update;
- updated "Interface_MainMenuAPI.era" plugin to version 1.5:
    - hotkeys [1;0] are now available for the first ten buttons;
- corrected description of Arch Devils;

#### Game Enhancement Mod:
- updated the "GameplayEnhancementsPlugin.era" plugin to version 1.6.2:
    - the mechanics of the hint for the cost of moving heroes to objects on the map have been improved and transferred to the plugin;
- removed the StartArmyAllSlots binary, since the logic has been moved to the "WoG" mod;


### Version 2.204

#### WoG:
- updated plugin "game bug fixes extended.dll":
    - added fix for double damage for Ballista shots and "Double Damage" skill like Death Knights;
    - limited number of crypts per zone for random maps to 5;

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era" to version 1.6.1:
    - minor fix for artifact tooltip;

#### Random Wallpaper Mod:
- Added new logo with game name;


### Version 2.203

- hotfix


### Version 2.202

- hotfix


### Version 2.201

#### Game Enhancement Mod:
- artifact tooltips are now enabled by default;

#### WoG Scripts:
- Enhanced Commander Artifacts: Added support for displaying artifact tooltips;

#### TrainerX:
- Added support for displaying artifact tooltips;

#### Other:
- SD Mod Manager (@SyDr) updated to version 0.98.67;


### Version 2.200

#### WoG:
- updated plugin "Interface_MainMenuAPI.era" to version 1.4:
    - now the called function of the widget processing procedure has a fixed calling convention (__fastcall) and return type int:
    ```
    int (__fastcall * customProc)(void *msg);
    ```
- updated plugin "wog native dialogs.era":
    - fixed display of commander's power stone messages after their selection;
    - fixed response check for input dialogs of the "Sphinx" type;
    - fixed display of battle rounds at the start of a battle without a tactical phase;
    - now visiting mithril works as with the original refreshes the screen;
    - now the text of the message about the army reduction, caused by the Conflux commander (Astral Spirit) is written directly to the battle log, and the message about the army return is removed;
- updated plugin "game bug fixes extended.dll":
    - fixed numerous bugs with non-updated maximum points of hero movement and a number of shortcomings in calculating the length of the path;
    - added accounting for the reset of the effects of Stables when calculating the required number of days of travel;
    - now changing the radius of the hero's scouting opens the map in a timely manner;
    - fixing the SoD bug: resetting the number of sirens visited after the battle;
    - fixed incorrect construction of the hero's route;
    - fixed excessive redrawing of the "Move hero" button;
    - fixed a bug with cloning monsters when reaching the monster limit.
    - changing the balance of forts on hills: the cost of improvement is calculated based on the level of the upgraded monster, not the current one;
    - fixing the calculation of gold for the Beast after the battle;
    - adjusting the parameters of the Commander with the Ring of Power (Slavas's Ring);
    - Commanders no longer summon war machines in creature Banks (WoG bug);
    - The formula for summoning dragons using the "Dragon Heart" artifact has been replaced;
    - Incorrect deletion of disappearing objects from the game's memory has been fixed;
    - SoD bug has been fixed: AI thought that the death cloud only does not affect the undead creatures.
    - The presence of poison now prevents you from casting Spell Dispell;
    - Shackles of War now only work in battles between two heroes (run);
    - The speed of quick battles has been significantly increased (previously the game "waited" for the animation of any action to play)
    - Fixed the triggering of the fire shield on a corpse;
    - Fixed the active side of the battle during a counterattack in close combat;
    ## The logic of Positive and Negative Luck has been rewritten:
        - Support for "Negative Luck" has been implemented, reducing the final damage by exactly 2 times;
        - Triggered Positive or Negative Luck now changes damage to all targets of the strike, and not just one;
        - Triggered "Positive luck" in battle now increases damage exactly 2 times, and does not add +100% to only the base damage;
        - now the Hourglass of the Evil Hour neutralizes Positive luck only;
        - Fixed the lack of display of the Hourglass of the Evil Hour influence in the list of hero luck modifiers and the AI's assessment of some luck-changing objects

#### Game Enhancement Mod:
- Added display of primary skills bonuses for artifacts when viewing its description;
- Added the ability to manage the following options in the GEM settings menu:
    - Display of the bonus of primary skills for artifacts;
    - Display of parts for combined artifacts;
- Updated the formula for calculating movement on the next turn and moved to the plugin;
- Moved a significant amount of code from scripts to the plugins;
- When viewing tooltips about objects, heroes are no longer displayed on "Alt";

#### ERA ERM Framework:
- the following functions have been added:
    - Getting the current name of the hero portrait (small and large):
    ```
    !?FU(GetHeroPortraitName);
    !#VA(heroId:x) (small:x) (large:x);
    ```
    - Centering the custom DL dialog at the cursor;
    ```
    !?FU(DL_CenterAtMouse);
    !#VA(dlgId:x);
    ```

#### TrainerX:
- fixed a crash when transferring commander artifacts to heroes;

#### WoG Scripts:
- Enhanced War Machines III: numerous displaying of the current number of combat vehicles have been added to the hero and meeting window;
- Enhanced Commanders: Fixed a bug that disabled subtype 6 chests;
- Mithril: Fixed the time it takes to add mithril to the player's treasury;

#### ERA Scripts:
- Capturing Mills and Gardens: Fixed the lack of shadows and incorrect flag positions for Resource Warehouses;


### Version 2.199

#### WoG:
- updated the "AssemblyMainPLugin.era" plugin to version 1.79:
    - minor fixes;

### Version 2.198

#### WoG:
- updated the "AssemblyMainPLugin.era" plugin to version 1.78:
    - The notification panel now correctly displays the notification text;
    - The frame around the mod text has been changed;
{~cphx.def:0:0 valign=top}
#### Human AI:
- Updated to version 1.17;

#### WoG Scripts:
- minor text corrections;


### Version 2.197

#### WoG:
- updated the "Interface_MainMenuAPI.era" plugin to version 1.3:
    - now the button for hiding the additional buttons menu is not displayed when this menu is placed outside the background of the main menu;
    - the position and names of some buttons have been changed;


### Version 2.196

#### WoG:
- updated the "AssemblyMainPLugin.era" plugin to version 1.77:
    - the system cursor is no longer displayed when hovering over the notification button;
- updated the "Interface_MainMenuAPI.era" plugin to version 1.2:
    - now the system options dialog opened via the button in the main menu does not display images for unused dialog buttons;
- the text of additional buttons in the main menu has been brought to a single format;
- unnecessary/incorrect localization files have been removed;


### Version 2.195

#### WoG:
- plugin "ERA_MultilingualSupport.era" updated to version 2.1:
    - fixed impossibility to translate monster names in plural using json keys;
    - optimized text size for "Export text" button in language selection dialog;


### Version 2.194

#### WoG:
- updated the plugin "Interface_MainMenuAPI.era" to version 1.1:
    - fixed incorrect display of the System Options and WoG Options menu in the main menu when playing a video;
    - fixed incorrect background when hiding buttons after opening the main menu after starting a map;
    - added comments to the API plugin header file;
- updated the plugin "wog native dialogs.era" without changing the version:
    - fixed the game window breaking after opening the hero meeting dialog in the town window;


### Version 2.193

#### HD Mod:
- Updated to version 5.5 R71;

#### WoG:
> [!NOTE]
> added a new plugin "Interface_MainMenuAPI.era", allowing you to add your own buttons to the main menu using:
> - API for creating and managing buttons in the main menu;
> - allows you to add buttons to the general list of stylized buttons in different dialogs of the main menu, which are specified via the id bit set:
> ```cpp
> enum eMenuList : int
> {
>     MAIN = 0x1, // main menu
>     NEW_GAME = 0x2, // submenu for selecting a new game
>     LOAD_GAME = 0x4, // submenu for loading a game
>     CAMPAIGN = 0x8, // campaign submenu
>     ALL = 0xF // all menus at once
> };
> ```
> - button registration is performed by the "MainMenu_RegisterWidget" function via a unique widget name
> ```cpp
> struct MenuWidgetInfo
> {
>     const char *name = nullptr; // unique widget name
>     const char *text = nullptr; // button display text
>     eMenuList menuList = eMenuList::MAIN; // set of menus in which to display the button
>     void (*processMessage)(void *msg); // main processing procedure
> };
> ```
> > - button registration is performed by the "MainMenu_RegisterWidget" function via a unique widget name
> ```cpp
> int (__stdcall *MainMenu_RegisterWidget)(const MenuWidgetInfo &info);
> ```
> - the following functions allow you to manage already registered widgets:
> ```cpp
> H3DlgCaptionButton *(__stdcall *MainMenu_GetDialogButton)(const char *name); // returns a pointer to the button created in the current dialog
> int (__stdcall *MainMenu_GetDialogButtonId)(const char *name); // returns the id of the button created in the current dialog
> int (__stdcall *MainMenu_SetDialogButtonText)(const char *name, const char *text); // changes the displayed text of the button. If the button is currently drawn, the text will change on the screen
> ```
> - the header for this API is located at "Tools/Era/SDK/MainMenuAPI.hpp";
> - the following buttons have been added to the main menu:
    > - Hide the button menu;
    > - Show system options;
    > - Show the WoG-Options menu (can be changed and saved)

- ### plugin "ERA_MultilingualSupport.era" updated to version 2.0:
    - Now the names of folders for languages are based on the "iso-639-1" format;
    - to add your own language, simply specify the locale name in the json key:
    ```
    "era.locale.list.[locale_name].name":string,
    ```
    - it is also possible to specify an alternative locale name, for this a key is used, but then the alternative name must have its own json key in the "name" field:
    ```
    "era.locale.list.[locale_name].alternative":string,
    "era.locale.list.[alternative_name].name":string,
    ```
    - the language selection dialog has been rewritten and the main launch button has been moved;
    - the ability to change the language from the system settings menu has been removed;
    - added the ability to translate text from the following txt files using json keys:
        - HeroBios.txt
        - HeroSpec.txt
        - Dwelling.txt
        - Since these files are read when the game is launched, after changing the language in the game, it will need to be restarted so that the new text (if it exists) is written to the game's memory over the names from the txt files;
        - The keys for translating strings are as follows
            - for Heroes, name, biography, and specialization text can be replaced:
            ```
            "era.heroes.[hero_id].name": string,
            "era.heroes.[hero_id].biography": string,
            "era.heroes.[hero_id].specialty.short": string,
            "era.heroes.[hero_id].specialty.full": string,
            "era.heroes.[hero_id].specialty.description": string,
            ```
            - for town dwellings, names and descriptions can be replaced. Index "-1" is used for a random town:
            ```
            "era.towns.[town_type].dwellings.[dwelling_id].name": string,
            "era.towns.[town_type].dwellings.[dwelling_id].description": string,
            ```
    - added the ability to export the following data to separate json files in the "Runtime/Exports/" subfolder via a separate "Export text" button in the language selection dialog:
        - names and descriptions of creatures;
        - names, biographies and specializations of heroes;
        - names of creature dwellings on the Adventure Map and in cities;
        - names and auxiliary texts of creature banks;
        - names, descriptions and text when selecting artifacts;
        - names of adventure map objects;

- The names and descriptions of creatures have been brought to a common form for greater information content;
- names and descriptions of creatures in json format have been added for English and Russian;
- fixed placement of creatures in the Nativity Scene;
- updated plugin "game bug fixes extended.dll":
    - fixed display of cursor shadow for the "Force Field" spell for the defender hero;

#### WoG Scripts:
- fixed function for checking the admissibility of a building for construction in the town;

#### Game Enhancement Mod:
- minor function fixes;

#### ERA Scripts:
- removed unnecessary and non-working fixes;
- file optimization;

### Version 2.192

> [!NOTE]
> the crash report tool — **Issue Wizard** — has been updated to version 1.3:
> - improved program design;
> - added the ability to attach all necessary debug files (Recommended);
> - improved algorithm for collecting unique error information;
> - added display of the list of plugins and game resolution;
> - reduced the amount of information stored on the disk;
> - fixed the inability to receive information about outdated reports;
> - minor corrections to text formatting;

#### WoG:
- updated some plugins to decouple from runtime libraries;
- minor fixes and improvements;

#### Other:
- SD Mod Manager - added standard profiles with lists of ERA Project mods;


### Version 2.191

#### WoG:
- updated some plugins to support older OS;

#### Other:
- SD Mod Manager (@SyDr) updated to version 0.98.67

### Version 2.190

#### WoG:
- updated plugin "wog native dialogs.era" without version change:
  - fixed a crash when starting the game and opening the WoG Options save settings dialog;
  - other fixes;


### Version 2.189

#### WoG:
- updated plugin "AssemblyMainPlugin.era" to version 1.75:
  - each mod can now add up to 5 notifications to the main menu. The mod folder name must be in lowercase. Keys:
    ```"era.[mod_folder_name].notification.[index].name" - display name
    "era.[mod_folder_name].notification.[index].text" - notification text
    "era.[mod_folder_name].notification.[index].url" - link to a website or local file to open
    ```
    - improved localization and integration with the notification panel;
    - added a notification about known issues;

#### Game Enhancement Mod:
- updated plugin "ArchBugFixes.era":
  - fixed an issue where level 1 creatures could be obtained infinitely from their dwellings on the Adventure Map;


### Version 2.188

#### ERA Scripts:
- Capture of mills and gardens: added player flags for Mithril Warehouses;

#### WoG Graphics Fix Lite:
- removed unnecessary texts with objects;
- optimized archives with graphics;


### Version 2.187

#### WoG:
- updated plugin "AssemblyMainPLugin.era" to version 1.74:
    - now notifications in the main menu are translated without restarting the game/menu;

#### Game Enhancement Mod:
- removed unnecessary code for managing creature hiring dialogues;


### Version 2.186

#### Advanced Classes Mod:
- fixed crash in battle at low resolutions of the game window when trying to open the dialog for upgrading the commander's class;

#### Other:
- Mod Manager has been updated to version 0.98.61;


### Version 2.185

#### WoG:
- updated plugin "Game bug fixes extended.dll":
    - now when casting targeted attack spells by monsters, the magic modifier from the hero-owner is taken into account;


### Version 2.184

#### Other:

> [!IMPORTANT]
> ## the new Mod Manager is now used by default:
> - major mods have been added to the compatibility list for automatic conflict resolution (launch the Mod Manager and click the "Sort" button in the bottom-left corner);

> [!NOTE]
> the crash report tool — **Issue Wizard** — has been updated to version 1.2:
> - improved program design;
> - more detailed issue description added;
> - minor text formatting fixes;

#### WoG:
- updated plugin "Game bug fixes extended.dll":
  - fixed a bug preventing a hero from casting flying spells again on the same day if the spell's power exceeds the current effect;
  - fixed Uland incorrectly having the Advanced Wisdom skill;
  - fixed sound loading for Fairy Dragons' spellcasting;
  - fixed missing "Splash Attack" flag for Dracoliches.


### Version 2.183

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era" to version 1.5.0:
    - minor fixes with display of mithril in the Kingdom Overview window;
    - debug file added;


### Version 2.182

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era" to version 1.24:
    - fixed getting list of new objects for from nested arrays;

#### Advanced Classes Mod:
- fixed crash in battle at low resolutions of the game window when trying to open the dialog for upgrading the commander's class;

#### Game Enhancement Mod:
- now the tooltip about the cost of the surrendering will not be displayed in cases where surrendering is unavailable;

#### Other:
> [!NOTE]
> new tool for sending crash reports - **Issue Wizard** updated to version 1.1:
> - added more detailed issue title;
> - increased minimum message length;
> - minor text formatting fixes;


### Version 2.181

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era" without changing the version:
    - added export function to get object name by type and subtype:
    ```
    const char* GetObjectName(int type, int subtype);
    ```
- updated plugin "wog native dialogs.era" without changing the version:
    - rebuilt with a different set of tools so that antiviruses don't complain;

#### WoG Scripts:
- Sorcery I: now remote visiting of objects allows interaction with Resource Warehouses;
- Added function to get the name of objects added by RMG plugin:
    ```
    !?FU(WOG_GetRealObjectName);
    !#VA(objType:x) (objSubtype:x) (string:x);
    ```
- other important fixes;

#### ERA Scripts:
- Capture of mills and gardens:
    - now the capture mechanics also apply to Resource Warehouses;
    - the logic of interaction with all objects has been completely rewritten;


### Version 2.180

- ## update era.dll core without changing the version:
    - updated debugging tool;

#### Other:
- updated plugins debug files;


### Version 2.179

#### WoG:
- updated plugin "AssemblyMainPLugin.era" without changing the version:
    - small improvements;
- Added zip archive with packed json files in order to prevent game crash at the start;


### Version 2.178

#### WoG:
- updated plugin "AssemblyMainPLugin.era" without changing the version:
    - fixed rare Main Menu Crash;


### Version 2.177

## hotfix


### Version 2.176

#### ERA:
    - ATTENTION! examples of using all innovations are in the file "/Help/Era manual/era iii changelog.txt" or just click on ERA version in the game main menu;
- ## update era.dll core to version 3.9.26:
    - Implemented detailed game context dumping in "exception context.txt" on crash
    - Fixed bug in hooked Heroes 3 "free" function: WoG static addresses were not excluded from processing, which leaded to corrupted counter of allocated bytes and random crashes.

> [!NOTE]
> A new tool has been added to the build for reporting game crashes — **Issue Wizard**:
> - Launches automatically after a crash or manually from the "/Tools/Issue Wizard/" folder;
> - Collects technical information about the issue;
> - Includes a text field for describing events leading up to the crash;
> - Allows attaching a save file;
> - Creates a unique report on the project repository and returns a link to it (the report);
> - Requires an internet connection to work.

#### WoG:
- updated the "AssemblyMainPLugin.era" plugin to version 1.73 and placed in the "WoG" mod:
> [!TIP]
> ### Added the ability to display notifications in the Main Menu for each mod:
> - Now mod authors can add their own notifications to the main menu, which can only be controlled by updating their own mod;
> - To add a notification, you need to add the following json keys, where [mod_folder_name] is the name of the active mod folder:
>    ```
>    "era.[mod_folder_name].notification.name" - to display the notification name;
>    "era.[mod_folder_name].notification.text" - to display the notification text;
>    "era.[mod_folder_name].notification.url" - to open an external file or follow an external link when clicking on the notification name;
>    ```
>    - Colored text and display of def images with replacement by PNG are supported;
>    - Once hidden notification will not be forced to be displayed until its text is changed;
- Now the game build version is tied to the WoG mod;
- all new elements are displayed only in the main menu dialog;

- updated plugin "RMG_CustomizeObjectProperties.era" without changing the version:
    - fixed AI behavior for some new objects;

#### Advanced Classes Mod:
- Most abilities that reduces/steals creature stats on the battlefield now can only set the Speed to minimum of 3 (instead of 2).
- Estates Specialists now provides 5% bonus to the gold of Estates each level.
- Fixed messy Ammo Cart description.
- Fixed the issue that Fire Mage not attacking with Fire Ball sometimes.
- Fixed the compatibility between Nobility and 8th Creatures (from Third Upgrade Mod).
- Fixed the issue of unexpected resistance effect in all the scenarios (thanks to daemon_n and Yuritsuki).
- Fixed wrong Estates effect for Estates specialists.
- Temporarily fixed the issue of getting wrong speed by using Hunter class. The solution should be tweaked later.
- Fixed wrong description of General commander.
- Eagle Eye can no longer kill an entire stack of creatures (minimum HP is now 1). This prevents potential game freezes when the last enemy stack is eliminated by Eagle Eye.
- Fixed an issue with spell piercing—it now works correctly against spell-immune targets.
- Fixed a bug where +350 gold specialists were providing more resources than their speciality description indicated.
- Fixed multiple issues with the Fire Mage commander class:
    - They now receive kill counts normally.
    - They cannot advance to the Ancient class if it is not unlocked in the game.
    - They no longer skip advancement opportunities to Ancient in certain cases.
- Booby Trap for Ammo Carts now triggers after the Ammo Cart is destroyed, instead of before.

#### Advanced Difficulties Mod:
- Updated to version 1.042
    - replaced monster arts from the splash screen with upscaled versions (thanks to Suft - the HD Remastered god)
    - increased the default growth limit of neutral stack size when the grow beyond 4000 option is activated
    - slighty reduced the speed and damage scaling of battle commanders, also removed the possibilty that they spawn with active Prayer spell
    - fixed grow beyond 4000 option for level 0 monsters on the map

#### Enhanced Henchmen:
- Warlord's Banner equipped by a henchman now behaves like commander artifacts on commanders: You can equip or unequip it freely when the henchman is killed. The banner will stay with the henchman even if the hero loses a battle.

#### ERA Scripts:
- Battle Experience: Fixed wrong creature stats after battle replay.

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era":
    - Added mithril displayment into Adventure Map and Kingdom Overview dialogs;
- Fixed a bug where sometimes a hero could appear in a tavern even when already recruited by another player.
- Now the retaliation of Ballista and Catapult are completely blocked.
- Removed the message when successfully recruiting level 1 creatures from their dwellings - thanks to SadnessPower.
- removed extra plugin and assets;

#### TrainerX:
- Added a temporary method of removing Boats for Remove Object feature.
- Teleport: Heroes can no longer be teleported to tiles that would clearly disrupt the game.

#### WoG Graphics Fix Lite:
- Updated to version 2.22.0

#### WoG Scripts:
- Estates I&II: Fixed details for Estates specialists
- Treasure Chest 2: Fixed a bug that occupying the last mine through Treasure Chest 2 might result in not possible to beat a map.
- Possibly fixed the unknown error when using HE:S commands in scripts.
- Transfer owner now works once per week for each mine or town. This is to prevent spamming battles.
- Master of Life no longer upgrades creatures owned by heroes with no owner.
- Fixed the text description error of Scouting II.
- Fixed Learning I not showing which primary skill is granted when a hero gains a new level.
- Resistance I: You can now set i^wog_216_nonNeutralBattle_enabled^ to TRUE to make Resistance I work in all types of battles.
- Sorcery I: Fixed the crash when right-clicking on a Scholar that gives a spell.


### Version 2.175

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era" to version 1.23:
- added the ability to have a modified appearance of the Creature Bank depending on its level;

#### Other:
- updated plugins to support older versions of operating systems;


### Version 2.174

#### WoG:
- updated the "RMG_CustomizeObjectProperties.era" plugin to version 1.22:
    - now after saving the game, the array of custom awards will not be re-created;
    - fixed display of names and descriptions for some objects;
    - fixed inability to change object generation limits in the dialog if the entered value is already 0;

#### Game Enhancement Mod:
- compatibility with other mods has been added to the script for setting new hero sprites in battle

    
### Version 2.173

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era" to version 1.21:
    - Added support for adding up to 4 specific artifacts as a reward to the Creature Bank;
    - fixed an error with filling the array with random artifacts;
    - fixed an error reading the key with a chance of upgraded creatures for guards;


### Version 2.172

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era" to version 1.20:
    - help dialog message replaced with a full-fledged dialog;
    - added link to the tool for creating and editing Creature Banks;
    - improved dialog hints for some objects;
    - added the ability to limit skills in universities;
    - added the ability to create magic shrines with a specific spell (type 89/subtype - spell id +1)
    - fixed crash when trying to display a dialog with rewards for plundering a Creature Bank without original rewards;
    - fixed crash when generating spells for creature banks;
- updated plugin "game bug fixes extended.dll":
    - fixed bug with registering university visits by players;


### Version 2.171

#### WoG:
- updated the plugin "ERA_MultilingualSupport.era" to version 1.07:
    - changed the format for displaying localization names;
    - fixed the address for receiving creature dwellings for localization from json;
    - fixed incorrect pointers to creature names set from outside;
- updated the plugin "RMG_CustomizeObjectProperties.era" to version 1.18:
    - added support for custom rewards for any creature bank:
        - mithril;
        - experience;
        - spell points;
        - primary parameters;
        - morale;
        - luck;
        - spells (up to 4):
            - ability to specify the exact index of the spell;
            - ability to specify parameters for generating spells;
## more details in the help inside the RMG dialog
    - Now the plugin allows you to edit the protection and reward of the original creature banks, and not just the added ones;
    - Now the data entered in the RMG dialog does not require extra clicks for confirmation and changes immediately when entering numbers;
    - fixed a crash when generating spell scrolls;
- renamed and reformatted almost all json files of the mod;
- fixed mixed up portraits of some monsters when playing with hd mod;

#### ERA Scripts:
- Use of Scrolls, Banners and Artifacts: Fixed not giving proper amount of spell points when dismantling spell scrolls.

#### WoG Scripts:
- Prevent placing Lost Bottles when the passability isn't ideal (as Lost bottles cannot be visited from above)
- Fixed banned spells cannot appear in Shrines no matter what combination of wog options.
- Fixed not possible to ban View Earth from heroes' starting spells.
- Fixed not possible to ban Barbarian's Axe of Ferocity.
- Enhanced War Machines I:
    - Fixed not possible to disable the war machines summoned by Hierophants and Ogre Leaders.
    - Fixed data sync in multiplayer games.
    
#### WoG Graphics Fix Lite:
- Updated to version 2.21.0

#### Other:
- updated sources and SDK of the Era kernel;
- Edited json file names according to the standard;


### Version 2.170

#### HD-Mod:
- updated up to 5.5 R44


### Version 2.169

- hotfix


### Version 2.168

#### WoG:
- updated plugin "wog native dialogs.era":
    - removed debug message before opening some dialogs with pictures;


### Version 2.167

#### Game Enhancement Mod:
- updated plugin "ChooseAttack.dll":
    - removed question about auto battle start
    - attempt to fix some crashes


### Version 2.166

- hotfix


### Version 2.165

#### ERA:
- ## update of era.dll kernel without changing the version:
    - Exported the following functions in era.dll:
        - procedure LogMemoryState
        - Appends entry to "log.txt" file in the following form: >> [EventSource]: [Operation] #13#10 [Description]:
            - function WriteLog (EventSource, Operation, Description: pchar): TInt32Bool;
            - Example:
            ```
            WriteLog("SaveGame", "Save monsters section", "Failed to detect monster array size") *)
            ```

#### Game Enhancement Mod:
- The following plugins have been updated to support ERA memory manager:
    - "ChooseAttack.dll"
    - "GameplayEnhancementsPlugin.era"

#### WoG:
- The following plugins have been updated to support ERA memory manager:
    - "wog native dialogs.era"
    - "game bug fixes extended.dll"
    - "RMG_CustomizeObjectProperties.era"
    - "ERA_MultilingualSupport.era"

- updated plugin "ERA_MultilingualSupport.era" up to version 1.04:
    - fixed dialog memory leaking
- updated plugin "RMG_CustomizeObjectProperties.era" up to version 1.14:
    - fixed dialog memory leaking

#### Other:
- updated ERA SDK. Path is "/Tools/Era/SDK";


### Version 2.164

#### Game Enhancement Mod:
- Now you can use cheat codes in Hot Seat games.

#### ERA Scripts:
- Achievements: Fixed the text of Inspector achievement.

#### WoG Scripts:
- Henchmen:
    - Fixed a bug that setting a new henchman affecting the stack exp of the remaining troops in the stack.
    - Fixed not returning correct number of Warlord's Banner when setting a henchman.
- Map Rules:
    - Starting hero with 5th level: now game giving experience after all messages shown and works only for active player
 
#### Easy Cheats:
- Added the management of Open Puzzle Map cheat. You can now enter 'puzzle' to open the puzzle map.

#### Quick Saving Mod:
- You can now press "S" button to quickly save your game, or Ctrl/Shift/Alt+S to enter the save game dialogue.


### Version 2.163

- hotfix


### Version 2.162

- hotfix


### Version 2.161

#### ERA:
    - ATTENTION! examples of using all innovations are in the file "/Help/Era manual/era iii changelog.txt" or just click on ERA version in the game main menu;
- ## update era.dll core to version 3.9.24:
    - Changed memory manager to FastMM4. The game uses memory manager from Era now and manages separate allocation statistics.
    - Implemented detailed game, Era and plugins allocated memory tracking. Memory report is written to "log.txt" on crash or "OnGenerateDebugInfo" event (triggered by F11).
    - Exported the following function in era.dll:
        - Memory functions, which are common for game and Era engine now. They will be used in Era SDK to redirect plugins memory managers to Era memory manager
        ```
        function MemAlloc (BufSize: integer): {n} pointer; stdcall;
        ```
        ```
        procedure MemFree ({On} Buf: pointer); stdcall;
        ```
        ```
        function MemRealloc (var {On} Buf: pointer; NewBufSize: integer): {n} pointer; stdcall;
        ```
        - Registers memory consumer (plugin with custom memory manager) and returns address of allocated memory counter, which consumer should atomically increase and decrease in malloc/calloc/realloc/free operations:
        ```
        function RegisterMemoryConsumer (ConsumerName: pchar): pinteger; stdcall;
        ```
    - Improved detection of invalid usage of Era memory buffers from Era API by plugins. Attempts to free result buffers using other memory manager API were ignored previously and will most probably cause crashes now.
    - Fixed memory leak in LoadPcx8: pcx8 stub image was created on any GetPcx8 request if corresponding png replacement existed and stub was not registered propertly in the game resource tree, which leaded to out-of-memory errors and could lead to savegame corruption.

#### WoG:
- updated plugin "wog native dialogs.era":
    - critical fix for plugin memory management;
- updated plugin "game bug fixes extended.dll":
    - critical fix for plugin memory management;
- updated plugin "RMG_CustomizeObjectProperties.era":
    - removed extra text in reward message after looting creature bank;
- Fixed text when visiting Warehouses.

#### WoG Scripts:
- "Tavern Card Games" option: the game will no longer replace objects with taverns on random maps;
- "Eagle Eye I" option: added a function to set the maximum level of a spell that a hero can learn when leveling up:
```
!?FU(WOG_103_Hero_GetMaxSpellLevel);
!#VA(heroId:x) (result:x);
```

#### Game Enhancement Mod:
- minor corrections in mod texts;


### Version 2.160

#### ERA:
- ## update era.dll core to version 3.9.23:
    - Updated vfs.dll to allow getting mods list via API.
    - Improved Era crash handling and debug reports generation:
        - Era preallocates 5 MB and reservers another 15 MB for debug report generation in out-of-memory situations.
        - Improved ERM memory dumping. Only 1 MB is necessary to generate report of arbitrary size.
        - Added Era memory manager statistics logging during crashes because of running out of memory. It's written to "log.txt".
        - Fixed wrong "Total sections size" field calculation when generating crash report during game saving.


### Version 2.159

#### ERA:
- ## update of era.dll kernel without changing the version:
    - Implemented saving of additional debug information for crash reports:
        - If crash occurs during game saving, full savegame sections info will be logged and "Debug/Era/Savegame Sections" directory with savegame contents will be created.
        - Memory report is written to "log.txt". "PagefileUsage" is total amount of reserved memory (both in RAM and in pagefile). "WorkingSetSize" is the amount of physical RAM used by process.

#### WoG:
- updated plugin "ERA_MultilingualSupport.era":
    - added the ability to translate text from the following txt files using json keys:
    - artevent.txt
    - artraits.txt
    - crgen1.txt
    - crtrait0.txt
    - crtraits.txt
    - objnames.txt
    - zcrgn1.txt
    - zcrtrait.txt
    - Since these files are read when the game is launched, after changing the language in the game, it will be necessary to restart it so that the new text (if it exists) is written to the game memory over the names from the txt files;
    - Keys for translating strings are:
        - for Artifacts, you can replace the name, description, and text when picked up on the Adventure Map:
        ```
        "era.artifacts.[art_id].name": string,
        "era.artifacts.[art_id].description": string,
        "era.artifacts.[art_id].event": string
        ```
        - for Creatures, you can replace the singular, plural name, and ability description:
        ```
        "era.monsters.[monster_id].name.singular": string,
        "era.monsters.[monster_id].name.plural": string,
        "era.monsters.[monster_id].name.description": string
        ```
        - for Adventure Map Objects, you can replace the name of standard objects and Creature Dwellings (type 17):
        ```
        "era.objects.[object_type]": string,
        "era.objects.17.[object_subtype]": string
        ```
    - in the future it is possible to support more txt files (including those related to heroes);

#### WoG Scripts:
- Karmic battles: fixed incorrect level for creatures from the Fortress;


### Version 2.158

#### Game Enhancement Mod:
- Restored the message about gold received after the battle for the Commander "Brute";

#### Other:
- SD Mod Manager (@SyDr) updated to version 0.98.59


### Version 2.157

#### WoG:
- updated plugin "wog native dialogs.era":
    - fixed the impossibility of meeting heroes inside the town in hotseat mode for a non-red player;

#### Game Enhancement Mod:
- Added extended dialog tooltip for the "Black Market" object:
    - right-clicking on a visited Black Market displays a dialog with prices of all artifacts available there;
    - hovering the mouse over an object adds the number of available artifacts to the hintbar text;
- added text with instructions for creating an error report to the game crash message;
- removed unnecessary files;


### Version 2.156

#### ERA:
- ## update of era.dll kernel without changing the version


### Version 2.155

#### WoG:
- updated plugin "game bug fixes extended.dll":
    - fix for game crash when right-clicking on the "Next artifact" button in the sacrificial altar
    - fixed SoD bug: when checking the possibility of casting spells, Sorcerers now take into account all units, not just the first on each side
- updated plugin "RMG_CustomizeObjectProperties.era":
    - added the ability to give mithril as a reward to creature banks (adds 8 elements to the resource reward column);
    - added the ability to control the generation of scrolls with spells:
        - For spells of each level, you can now set the value, generation density, limit on the map and on the zone
        - The spells "Dimension Door", "Town Portal", "Fly" and "Water Walking" now have a pseudo-level during generation equal to 6, and have their own generation settings (the value is set to 12500).
        - Scrolls with Water Spells are no longer generated on a map without water;
        - restrictions on the zone and map are set for all scrolls with spells of all levels
        - Parameters can be controlled via keys, where [spell_level] is from 1 to 6:
        ```
        "RMG.objectGeneration.93.[spell_level].map": int,
        "RMG.objectGeneration.93.[spell_level].zone": int,
        "RMG.objectGeneration.93.[spell_level].value": int,
        "RMG.objectGeneration.93.[spell_level].density": int
        ```
- Fixed incorrect placement of troops in the Churchyard for the 7th squad, which led to a crash when adding a commander to this bank of creatures;

#### WoG Scripts:
- Added limits to the number of WoG objects generated by the RMG;

#### Game Enhancement Mod:
- Replaced the Creature Stack Experience ability "Fireball" for Magogs and Nightmares with "Curse" (since the AI does not know about this ability).

#### ERA Scripts:
- Third class: fixed discrepancy in the number of secondary skills.

#### ERA ERM Framework:
- added a constant with the address of the standard text buffer of the game;
- added a constant with the size of the BattleStack structure;

#### Other:
- minor corrections to descriptions


### Version 2.154

#### WoG:
- updated plugin "wog native dialogs.era":
    - Hero Meeting Screen in town:
        - added button with hotkey "E"
        - rewritten mechanics:
        - now works if it is active player's turn;
        - fixed triggering town's dlg button;
        - fixed rare bug with blocking town screen
    - added "ESC" hotkey for the closing HMS
- updated plugin "game bug fixes extended.dll":
    - fixed WoG ERM !!CB:M command bug: it set max monster type to 196 (Dracolich) if monster type/number was checked/set as reward if creature type was higher than 196;

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era":
    - fixed not updating last 8 pixels of Adventure Map dialog;
    - fixed closing any pop-up dialog if it already had another dialog called earlier;
    - added compatibility with scripts;
    - code refactoring and optimization;


### Version 2.153

#### WoG:
- updated plugin "game bug fixes extended.dll":
    - now frames with bonus or penalty of luck and morale above 1 display bonus in the picture (previously always displayed 1)
    - Fixed damage calculation for units with low defence;
- Improved "Slayer" spell description;
- Fixed Map Editor error messages from WoG-objects;


### Version 2.152

- hotfix


### Version 2.151

#### ERA:
    - ATTENTION! examples of using all innovations are in the file "/Help/Era manual/era iii changelog.txt" or just click on ERA version in the game main menu;
- ## updated era.dll without version changed:
    - Switched on "NXCOMPAT:NO" flag in h3era.exe and h3wmaped.exe executables, thus signalling OS, that these executables do not support DEP (Data Execution Prevention). This change can be performed on any custom executable by running "editbin.exe /NXCOMPAT:NO path_to_exe" from Visual Studio utilities.
    - Improved CM:H to always return valid hero IDs from SwapManager even in non-click events (-1 if no hero meeting dialog is active).
    - Fixed memory corruption bug, leading to random crashes. The bug was introduced in version 3.9.16.
    - Fixed Heroes 3 bug: control words of adventure map objects used to be interpreted in a wrong way due to arithmetic shift usage instead of a logical one. Thanks to MoP for information.

#### WoG:
- updated plugin "game bug fixes extended.dll":
    -  removed subterranean on the surface;

#### Advanced Classes Mod:
- Added missing text/animation/sound for Hypnotize spell casted by Succubus commander.
- Fixed the compatibility between Nobility and Achievement option.
- Export an embed string from erm to json.

#### ERA Scripts:
- Remagic: Fixed the missing ".es" in new spell descriptions.
- Bounty Hunting: Fixed wrong resources name.
- Dragon Town: Fixed possible to rebuild an Utopia when it's on the edge of map, which leads to issues afterwards.

#### Game Enhancement Mod:
- Replace the stack exp ability of casting Death Ripple (Liches/Power Liches/Nightmare) with Advanced Sorrow.
- Removed plugins:
    - "Hawaiing_DlgEdit_Keypad_Support.era"
    - "Hawaiing_hero_def.era"
    - "Hawaiing_town_def.era"
- updated plugin "GameplayEnhancementsPlugin.era":
    - Added Numpad keyboard support to input numbers;
    - Added ability to set custom Adventure Map view for heroes:
        - Set custom view for hero class male:
        ```
        "gem_plugin.map_item_view.54.class.[class_id].0": string
        ```
        - Set custom view for hero class female:
        ```
        "gem_plugin.map_item_view.54.class.[class_id].1": string
        ```
        - Set custom view for exact heroId:
        ```
        "gem_plugin.map_item_view.54.id.[hero_id]": string
        ```
    - Added ability to set custom Adventure Map view for different town levels:
        - Set custom view for only fort is built:
        ```
        "gem_plugin.map_item_view.98.[town_type].fort": string
        ```
        - Set custom view for only citadel is built:
        ```
        "gem_plugin.map_item_view.98.[town_type].citadel": string
        ```

#### WoG Scripts:
- Commander Witch Huts: Fixed the icon for commander primary skills.


### Version 2.150

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era" to version 1.13:
    - added the ability to replace properties of existing objects in texts. Now you can change the soil for generating an object without having to edit the original game files. The key to determine the replacement of properties will be the def name, type and subtype of the object;
    - fixed the original bug of generating of the Subterranean Gates for zones with different terrains
- added generation of snow objects INSTEAD of the usual ones on the snow terrain;

#### WoG Graphics Fix Lite:
- added all the graphics of the mod to the list of game objects, which were previously required to be added into txt-files;

#### WoG Scripts:
- Enhanced Commander's Artifacts: now artifacts will not added banned Secondary Skills 


### Version 2.149

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
    - added fine-tuning for the placement of attackers and defenders in Creature Banks. For a specific subtype, you can set positions for attackers and defenders. Keep in mind that duplicate positions will place multiple units in one spot, which can lead to a crash during battle:
    ```
    "RMG.objectGeneration.16.[object_subtype].defenderPositions": int array
    "RMG.objectGeneration.16.[object_subtype].attackerPositions": int array
    ```
    - changed the location of defenders in the Churchyard and the Spit;
- updated plugin "ERA_MultilingualSupport.era":
    - fixed crash when starting the game in debug mode;
    - added debug file to the "DebugMaps" folder;
- Updated Chinese localization.

#### Advanced Classes Mod:
- Improved the damage calculation of M/GM Leadership to be compatible with 3rd party scripts.
- Sync the change in Backpack Artifacts option.

#### Advanced Difficulties Mod:
- small text adjustments

#### ERA Scripts:
- Zombie-flesheater: Fixed the hp consumption amount when Zombie-flesheater learns Strike all around.

#### Game Enhancement Mod:
- Restored Commanders'Secondary Skills Scrolling in commander's Dialog;
- Fixed losing stack exp after battle replay
- Spell Research: Fixed erm error in some custom maps.
- Fixed a crash upon entering the battlefield
- fix shrines description for spells granted by artifacts

#### Human AI:
- Fixed the compatibility with Hero Limit option.

#### TrainerX:
- Now the trainer respects wog option "Disable Cheat Codes and Menu". If the option is enabled, TrainerX would by disabled.


### Version 2.148

#### ERA:
    - ATTENTION! examples of using all innovations are in the file "/Help/Era manual/era iii changelog.txt" or just click on ERA version in the game main menu;
- ## update era.dll core to version 3.9.21:
    - Included modern LuaJit2 OpenResty x86 sources and compiled lua51.dll, luajit.exe without VC++ dependecies and with partial Lua 5.2 compatibility.

    - Added the following functions to Era Erm Framework:
    ```
      !?FU(ReadJsonIntArray);
      ; Reads integer array from json config into either existing dynamic array or into automatically created local one.
      !#VA(jsonKeyPtr:x); JSON full key like "test.guards" for { "test": { "guards": [1, 2, 3, 4] } }
      !#VA(intArray:x);   IN/OUT. Either existing dynamic array ID or ?(localArrayId:y).

      Example:

      !?FU(OnAfterErmInstructions);
      !!FU(ReadJsonIntArray):P^test.guards^/?(arr:y);
      !!FU(Array_Join):P(arr)/?(text:z)/^, ^;
      !!IF:M^%(text)^;
    ```
    ```
      !?FU(ReadJsonStrArray);
      ; Reads string array from json config into either existing dynamic array or into automatically created local one.
      !#VA(jsonKeyPtr:x); JSON full key like "test.names" for { "test": { "names": ["daemon", "corwin", "deo"] } }
      !#VA(strArray:x);   IN/OUT. Either existing dynamic array ID or ?(localArrayId:y).

      Example:

      !?FU(OnAfterErmInstructions);
      !!FU(ReadJsonStrArray):P^test.names^/?(arr:y);
      !!FU(Array_Join):P(arr)/?(text:z)/^, ^;
      !!IF:M^%(text)^;
    ```
    - GenerateDebugInfo function (triggered by F11) now clears Debug directory, but preserves "log.txt". The same goes for in-game exceptions (crashes).
    - Improved crash detection and debug information dumping during savegame generation.
    - Fixed images path prefix to use backward slashes as path delimiters in IF:D dialogs.
    - Fixed IF:D dialog: cancel button should be enabled by default.

#### WoG:
- added 2 new creature banks, disabled for generation by default;
- maximum number of unique subtypes of creature banks of type "16" object per zone set to 5 by default;

#### Advanced Classes Mod:
- Fixed possibly to fail on Eagle Eye magic artillery while the opponent doesn't have Emblem of Cognizance.

#### Other:
- reorganization of the list of mods and files in them;


### Version 2.147

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
    - fixed monsters never flee and split to max stacks;

#### Game Enhancement Mod:
- added new objects for hints on the adventure map;
- some hints have had their height position changed;
- a portrait is drawn on the adventure map as a hint for heroes;


### Version 2.146

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
    - now adding sounds of the environment of objects will not work if other plugins are loaded that make the same changes;
- reorganization of files that add objects;
- preparation for transferring json files to zip archives;

#### Advanced Classes Mod:
- Fixed the chance of summoning Fire Elemental when attacking a unit with Master/Grand Master Fire Shield.

#### Game Enhancement Mod:
- Fixed possible to retaliate a attacking stack even if the stack was killed by Fire Shield.


### Version 2.145

- hotfix


### Version 2.144

#### ERA:
- updated files to the current version of ERA from the official installer;

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
    - added support for looped sounds for new and current objects. Setting the value to an empty string will disable the sound for an already specified object. Examples of use:
        - Set a looped sound for a specific subtype of the specified object type:
        ```
        "RMG.objectGeneration.[object_type].[object_subtype].sound.loop": string
        ```
        - Set a looped sound for all subtypes of the specified object type:
        ```
        "RMG.objectGeneration.[object_type].sound.loop": string
        ```
    - added .dbgmap debug file;
- added ambient sounds to hota objects;

#### Game Enhancement Mod:
- fixed desynchronization in PvP battles when one of the players holds any dialogue open;

#### Other:
- updated Lua engine to the latest;


### Version 2.143

#### ERA:
    - ATTENTION! examples of using all innovations are in the file "/Help/Era manual/era iii changelog.txt" or just click on ERA version in the game main menu;
- ## update era.dll core to version 3.9.20:
    - Added support for logging random number generations to log.txt. This feature is controlled by "Debug.Rng" option in "heroes 3.ini".
    - Fixed bug introduced in 3.9.16: CombatManager::CastSpell improvement used to check stack spell level instead of spell duration.

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
    - added ability to set custom AI value for guard generation. Not set value or less than "0" will not change monster AI-value:
        - Set AI value for each Monster Guard: 
        ```
        "RMG.objectGeneration.54.[monster_id].value": int
        ```
        - Set AI value for ALL Monster Guard (why do you need that :thinking:?):
        ```
        "RMG.objectGeneration.54.value": int
        ```

#### Game Enhancement Mod:
- fixed rare tooltip bug;

    
### Version 2.142

## HD Mod:
- Updated to version 5.5 R37;

#### Game Enhancement Mod:
- GameplayEnhancementsPlugin:
    - Tooltips for objects are now drawn over the fog of war;
    - Tooltips for objects are now drawn over the entrance to the object if it is visible;


### Version 2.141

#### ERA:
    - ATTENTION! examples of using all innovations are in the file "/Help/Era manual/era iii changelog.txt" or just click on ERA version in the game main menu;
- ## update era.dll core to version 3.9.19:
    - Added automatic grid and selection redraw after using BM:Q on inactive stack.
    - Added the following functions to Era Erm Framework:
        ```
        !?FU(EmptyIniCache);
        ; Replaces ini file cache in memory with an empty one. Use it for recreating ini files from scratch, when you don't need previously cached data and original file on disk
        !#VA(filePathPtr:x); Absolute or relative path to ini file
        ```
        ```
        !?FU(MergeIniWithDefault);
        ; Loads two ini files and merges source ini entries with target ini entries in cache without overwriting existing entries
        !#VA(targetPathPtr:x); Absolute or relative path to destination ini file (main settings)
        !#VA(sourcePathPtr:x); Absolute or relative path to source ini file (default settings)
        ```
    - Refactored and improved ini handling API. The following functions were exported/updated:
        ```
        (* Forgets all cached data for specified ini file. Any read/write operation will lead to its re-reading and re-parsing *)
        procedure ClearIniCache (const FileName: pchar); stdcall;
        ```
        ```
        (* Forgets all cached data for all ini files *)
        procedure ClearAllIniCache; stdcall;
        ```
        ```
        (* Replaces ini file cache in memory with an empty one. Use it for recreating ini files from scratch, when you don't need previously cached data and original file on disk *)
        procedure EmptyIniCache (const FileName: pchar); stdcall;
        ```
        ```
        (* Reads entry from in-memory cache. Automatically loads ini file from disk if it's not cached yet *)
        function ReadStrFromIni (const Key: pchar; const SectionName: pchar; FilePath: pchar; out Res: pchar): boolean; stdcall;
        ```
        ```
        (* Writes and entry to in-memory cache. Automatically loads ini file from disk if it's not cached yet *)
        function WriteStrToIni (const Key, Value, SectionName: pchar; FilePath: pchar): boolean; stdcall;
        ```
        ```
        (* Loads and parses ini file. Creates in-memory cache for it to prevent further disk accesses. Returns true only if file existed, was successfully read and parsed.
        Creates empty cache entry in case of any error *)
        function LoadIni (FilePath: pchar): boolean; stdcall;
        ```        
        ```
        (* Saves cached ini to the specified file on a disk. Automatically recreates all directories in a path to the file. Loads file contents from disk if it was not cached earlier. *)
        function SaveIni (FilePath: pchar): boolean; stdcall;
        ```
        ```
        (* Loads two ini files and merges source ini entries with target ini entries in cache without overwriting existing entries *)
        procedure MergeIniWithDefault (TargetPath, SourcePath: pchar); stdcall;
        ```
    - Included Era B2 library source code in "Tools/Era/Sources/Era B2 Library".
    - "OnRemoteEvent" is not triggered for FU:D call anymore. Era now uses FireRemoteEvent to synchronize the creation of objects on adventure map in multiplayer.

## HD Mod:
- Updated to version 5.5 R37;

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
    - fixed crash when generating water maps;
    - fixed deletion of dialog settings

#### WoG Scripts:
- Neutral towns population growth: added the ability to not influence the increase in Creature Bank security by key:
```
"RMG.objectGeneration.[type].[subtype].isNotBank": bool
```
- Mithril upgrades: Added support for high-level spells for Magic Shrines;

#### WoG Graphics Fix Lite:
- Updated to version 2.20.2

#### Other:
- SD Mod Manager (@SyDr) updated to version 0.98.53


### Version 2.140

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
    - fixed saving of dialog settings;
- now generation of WoG objects (type 63) is possible only with the WoG Scripts mod enabled;
- generation of some snow objects has been removed;


### Version 2.139

- hotfix


### Version 2.138

#### Game Enhancement Mod:
- Fixed incorrect visiting status when hovering over/right-clicking on borderguards.

#### Other:
- restored Map Editor Shortcut;


### Version 2.137

- hotfix


### Version 2.136

## HD Mod:
- Updated to version 5.5 R36;

#### Advanced Classes Mod:
- Fixed losing experience on creatures killed by Artillery/Ballista.

#### WoG Scripts:
- Artillery: Fixed losing experience on creatures killed by Ballista's preventing shot; 

#### Other:
- new Mod Manager (@SyDr) updated to version 0.98.51
- removed extra files;


### Version 2.135

#### ERA:
- ## update era.dll core to version 3.9.18:
    - Implemented automatic shadow/grid/selection border redraw after calling BM:C.
    - Fixed bug, introduced in 3.9.16 version: global scripts used to be loaded and parsed during savegame loading.

#### Advanced Classes Mod:
- added missing check for hero ID in calculation of Fire Mage commander damage
- added check for Orb of Tempestuous Fire when calculating Fire Mage damage (+25%)

#### Other:
- "UncToBin" utility for conversion of UN:C ERM commands into binary patches, now supports memory address offsets;
- Updated Era and VFS sources in "Tools/Era/Sources".


### Version 2.134

#### ERA:
> [!IMPORTANT]
> Critical fix for loading saved games!
- information about the RNG operation in multiplayer games has been added to the ERA changelog. The file is located at "/Help/Era manual/era iii changelog.txt", or simply click on the ERA version in the game's main menu to open it;

#### Game Enhancement Mod:
- GameplayEnhancementsPlugin: fixed showing hints for non-active window;


### Version 2.133

#### ERA:
    - ATTENTION! examples of using all innovations are in the file "/Help/Era manual/era iii changelog.txt" or just click on ERA version in the game main menu;
- ## update era.dll core to version 3.9.17:
    - Added support for IME (Input Method Editor) input, used by Asian (Chinese/Japanese/Korean) languages.
    - Added "Lang/\*" directory support for zip archives in Data
    - Introduced another directory for ERM global library scripts: "Data/s/lib_end". Scripts from this directory will be loaded after all other map/global/library scripts.
    Likewise "lib" directory, these scripts do not depend on UN:P5 WoG option state.
    - Improved CombatManager::CastSpell function (used also in BM:C) by temporarily setting CombatManager->ControlSide to the side, controlling casting stack.
    - Rewritten IF:D, IF:F, IF:E commands (multipurpose dialog implementation). Features:
        - Whenever string is accepted as a parameter, it may be any string or string literal. The value will be copied to global settings, no more dependency on z-variables.
        - Dialog IDs are totally ignored (better use 0 or -1 for them for readability). There is only one copy of dialog settings in memory.
        - Dialog settings are totally cleared before IF:D and after IF:E execution.
        - Fixed bugs with phantom empty strings instead of image paths or hints.
        - IF:F accepts 0..6 parameters. Empty parameter means "remove hint".
        - IF:E accepts the following syntaxes: IF:E(v-var index to store result) or IF:E?(any integer variable to store result).
- Extended VR:R command with optional 4-th parameter: VR:R(dummy)/(min)/(max)/(free_param);
    - In network battles deterministic random value generator is used, which generates values using current action ID, round ID and battle ID. An attempt to generate multiple random values in one action produces the same values like 44 44 44. To overcome this issue pass unique value to 4-th parameter for each iteration. It may be stack ID or loop counter, but better XOR it with pre-generated int32 constant, unique for the effect/spell/function, you implement. For instance, 1833290248 XOR stack ID is a good choice.
- Added support for Phoenix Ressurection and Death Stare in network PvP battles.
- Updated "Era Erm Framework":
    - Added support for area shooting creatures to BattleStack_Shoot function.
    - Synchronized with Launcher "Era Erm Framework" version.
- Added the following export types and functions to era.dll:
    ```
    Customizable dialog with up to 4 external/internal pictures (bmp/jpg/png/pcx/pcx16,def?), optional input field and 4 selectable buttons with checkboxes.
    All pointers may be null. All fields must be writable by dialog processing routines and must be considered "dirty" after dialog processing except the field, where result values are written.
    ```
    - PMultiPurposeDlgSetup = ^TMultiPurposeDlgSetup;
    - TMultiPurposeDlgSetup = packed record
    ```
    Title:             pchar;                 // Top dialog title
    InputFieldLabel:   pchar;                 // If specified, user will be able to enter arbitrary text in input field
    ButtonsGroupLabel: pchar;                 // If specified, right buttons group will be displayed
    InputBuf:          pchar;                 // OUT. Field to write a pointer to a temporary buffer with user input. Copy this text to safe location immediately
    SelectedItem:      integer;               // OUT. Field to write selected item index to (0-3 for buttons, -1 for Cancel)
    ImagePaths:        array [0..3] of pchar; // All paths are relative to game root directory or custom absolute paths
    ImageHints:        array [0..3] of pchar;
    ButtonTexts:       array [0..3] of pchar;
    ButtonHints:       array [0..3] of pchar;
    ShowCancelBtn:     TInt32Bool;
    end;
    ```
    - TShowMultiPurposeDlgFunc = procedure (Setup: PMultiPurposeDlgSetup); stdcall;
    ```
    ( Displayes customizable configured multipurpose dialog and returns selected button ID (1..4) or -1 for Cancel *)
    ```
    - function ShowMultiPurposeDlg (Setup: PMultiPurposeDlgSetup): integer; stdcall;
    ```
    (* Replaces current multipurpose dialog handler/implementor. Returns old handler if any *)
    ```
    - function SetMultiPurposeDlgHandler (NewImpl: TShowMultiPurposeDlgFunc): {n} TShowMultiPurposeDlgFunc; stdcall;
    ```
    (* Creates new plugin API instance for particular DLL plugin. Pass real dll name with extension. Returns plugin instance or NULL is plugin is already created *)
    ```
    - function CreatePlugin (Name: pchar) : {On} TPlugin; stdcall;
    ```
    (* Installs new hook at specified address. Returns pointer to bridge with original code if any. Optionally specify address of a pointer to write applied patch structure pointer to. It will allow to rollback the patch later. MinCodeSize specifies original code size to be erased (nopped). Use 0 in most cases. *)
    ```
    - function Hook (Addr: pointer; HandlerFunc: THookHandler; {n} AppliedPatch: ppointer; MinCodeSize, HookType: integer): {n} pointer; stdcall;
    ```
    (* Returns true if applied patch was overwritten *)
    ```
    - function IsPatchOverwritten (AppliedPatch: pointer): TInt32Bool; stdcall;
    ```
    (* Returns applied patch size in bytes (number of ovewritten bytes) *)
    ```
    - function GetAppliedPatchSize (AppliedPatch: pointer): integer; stdcall;
    ```
    (* Generates random value in specified range with additional custom parameter used only in deterministic generators to produce different outputs for sequence of generations. For instance, if you need to generate random value in battle for each enemy stack, you could use stack ID or loop variable for FreeParam. But for better generation quality use (stackID XOR UNIQUE_ACTION_MASK) and define UNIQUE_ACTION_MASK constant as unique int32 pre-generated value. In network battles multiple random value generations with the same parameters produce the same output until next action is performed. This function allows to bring back randomness to multiple same time generations. *)
    ```
    - function RandomRangeWithFreeParam (MinValue, MaxValue, FreeParam: integer): integer; stdcall;    
- Added "Debug.LogWindowMessagesOpt" option to "heroes 3.ini", enabling logging of main window messages and their parameters.
- Added the following translatable strings to "era.json":
    - 'era.debug.game_saving_exception_warning':   shown on savegame writing exception
    - 'era.debug.debug_dump_confirmation':         shown on any ERM error
    - 'era.incompatible_savegame_version_warning': shown if game saving was performed on too old Era engine
> [!NOTE]
> From now on, Era always asks permission to load global scripts on map start or scripts reloading if map has internal scripts. The permission text was changed from "skip" to "load" by default. The following language key must be re-translated: 'era.global_scripts_vs_map_scripts_warning'. WoG Option 5 is always set to 3 (ask for loading global scripts if map has internal scripts) before any scripts are loaded, thus there is no more necessity to keep it in WoG Options. UN:P5/# instruction in map internal scripts controls, wether map author forces global scripts loading or not.
- Included updated sources codes for the following plugins: "Buttons", "Erm Hooker", "WoG Native Dialogs", "Game Bug Fixes Extended". Thanks to baratorch and Hota team for sharing their header files.
- Included refactored Delphi and C++ Era SDK (API files) in Tools/Era/SDK.
- Included latest Era sources (Tools/Era/Sources/Era 3.9.16) and Virtual File System sources.
- Restored WoG cheat codes functionality in Easy Cheats mod, fixed documentation typos and added display of dumped array sizes.
- Updated "erm_hooker.era" plugin to reflect Era engine changes.
- Updated "buttons.era" plugin to reflect Era engine changes.
- Updated "wog native dialogs.era" plugin to be more tolerant of unsupported image types for IF:E dialogs.
- Increased stability of snd/vid resources processing (using splice hooks instead of patch hooks).
- "load only these scripts.txt" file support is deprecated. It will be removed in Era 4.X versions. Duplicate entries in this file are ignored from now.
- Updated "Era Erm Framework" mod to use "lib_end" directory for some scripts.
> [!IMPORTANT]
> Savegame file format was changed. Added format checking. Old savegames will be loaded without scripts/plugins data.
- Removed the following functions from era.dll: "CalcHookPatchSize".
- Fixed crash in network game in savegame dialog: RMB on some dialog items leaded to an invalid attempt to update ScreenLog without having initialized textWidget field.
- Fixed wrong ERA version reporting.
- Updated C++ Era SDK ("ConnectEra" function now accepts up to 2 arguments).

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
    - fixed incorrect value of objects during Random Map Generation:
        - Pandora's Box;
        - Prison;
        - Spell Scroll;
        - Witch's Hut;
        - Keymaster's Chamber;
> [!IMPORTANT]
>     - To add properties using the key "RMG.[mod_folder_name].properties.[index]" now requires specifying the mod folder name in lowercase. For example:
>    ```
>    "RMG.wog.properties.0":"AVSidol0.def 011111111111111111111111111111111111111111111111 100000000000000000000000000000000000000000000000 111111111 011110111 38 0 0 0"
>    ```

#### Game Enhancement Mod:
- Fixed improved tooltip for university on RMB;
- Fixed hotkeys for the combat quick actions;

#### ERA Scripts:
- Fixed erm errors in Lizard Warrior Ranged Retaliation.

#### WoG Scripts:
- Metamorph: Fixed incorrect amount of creatures when Metamorph transforms.

#### Other:
- new Mod Manager (@SyDr) updated to version 0.98.47, and the executable file name changed to "Mod Manager.exe";
- added plugin sources from igrik;
- old and new plugin and application sources from the "Tools\Era\Sources" folder are packed into an archive to save space;


### Version 2.132

#### Advanced Classes Mod:
- Fixed not possible to resurrect a completely killed stack after casting M/GM Cure spell.
- Added a check for sec skill id in the cursor hovering script

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era":
    - now additional description of objects is not displayed in the tooltip
    - now tooltips are correctly displayed in multiplayer for an inactive player;
    - new objects have been added for display by default;
- tooltip for visited university on RMC has been fixed;
- Fixed battle expected shooting damage hint

#### TrainerX:
- Now giving the ability to fly to an active hero recalculates his path;

#### Other:
- Added new Mod Manager (@SyDr):
    - At the moment, you can launch the new Mod Manager at "[Game_Folder]/Tools/SD Mod Manager/main.exe"
    - Send suggestions, bug reports and thanks to [Discord channel](https://discord.com/channels/665742159307341827/723550276077748357)


### Version 2.131

#### WoG:
- Updated plugin "RMG_CustomizeObjectProperties.era":
    - Added generation of objects on the snow, which have the necessary graphics;
    - When visiting the Creature Bank, its name and the number of guarding creatures are now written;
    - Added the ability to display extended tooltips when visiting Creature Banks. Key:
    ```
    "RMG.settings.creatureBanks.extendedDlgInformation": bool
    ```
    - Added the ability to display the name of the tooltip when visiting Creature Banks. Key:
    ```
    "RMG.settings.creatureBanks.displayName": bool
    ```
    - Added the ability to set a custom message when visiting Creature Banks. Key:
    ```
    "RMG.objectGeneration.[type].[subtype].text.visit": string
    ```
    - Added support for generating creature dwellings with 4 creatures (type 20);
- Improved description of the spell "Antimagic";

#### Advanced Classes Mod:
- Fixed Breath Attack
- Added combat log for the Ammo Cart Trap.
- Fixed display of gold return dialog for the First Aid Tent for a hero who lost the battle.
- Fixed bug: creature spells did not work with Amethyst enabled.
- Changed the trigger area of the "Nobility" skill. Now only clicking on the town or building screen activates this ability.

#### ERA Scripts:
- Town Treasuries: Optimised the dialogue of looting.

#### WoG Graphics Fix Lite:
- Updated to version 2.20.1

#### WoG Scripts:
- Enhanced Artifacts I: now Dead Man's Boots are duplicated only if the owner does not have Dead Man's Boots in his backpack.

#### Other:
- other fixes and improvements;

### Version 2.130

#### WoG:
- Updated plugin "RMG_CustomizeObjectProperties.era":
    - Added ability to reset settings for each map object separately to the dialog of generation objects;
    - Added ability to enter exact generation seed to create a specific random map to the menu of creating a random map;
    - Fixed crash when generating Seer's Huts;
    - Fixed reset of resource type for Resource Warehouses to the wood at the beginning of each week;
    - Added support for setting objects to be able to visit from an adjacent cell (like for artifacts);

#### Advanced Classes Mod:
- Changed the timing of execution for FU(ACM_DrawActionPlay):P, hopefully the damaging animation looks better.

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era":
    - Changed the image of the button in the dialog for destroying a building in the town;
    - Improved the tooltip about objects;
- Updated the dialog for the mod settings;
- Added a setting to disable mass waiting/protection for Combat Vehicles;

#### ERA Scripts:
- Battle Experience: Now the script respects human/AI exp multiplier set in scripts or wog options;


### Version 2.129

#### WoG:
- Updated plugin "RMG_CustomizeObjectProperties.era":
    - Gazebo now has cost picture;
    - Fixed endless loop sound;
    

### Version 2.128

#### WoG:
- Updated plugin "RMG_CustomizeObjectProperties.era":
    - Fixed WoG-objects generation;


### Version 2.127

#### Advanced Classes Mod:
- Fixed the animation of Meteor Shower and Implosion animation not changed correctly in 2-hero battles.

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era":
    - Fixed uneven tooltips on objects;
- For Armour specialists under level 868, the max physical damage reduction from Armour is set to 96%.

#### WoG:
- Updated plugin "RMG_CustomizeObjectProperties.era":
    - Added support for the object "Coliseum of Mages";
    - Added support for the object "Gazebo";
    - Now you can add any number of additional object properties to the map using the key "RMG.[mod_folder_name].properties.[index]". Please note that the properties must be in order (you can also use an array of properties);
    - Now the generation of WoG objects works only for those objects whose operation is provided by the corresponding script (the option number is specified in json. It must be enabled for the object to be created);
    - Now the dialog settings save only the changed object data;
    - Fixed: seer's huts were not generated;
- Added 2 seer's huts for generation (5 in total);
- Changed the properties and soils of generation for some WoG objects (no more Snow Grottoes on other soils);

#### Other:
- Sublime Text Editor updated to build 4189;


### Version 2.126

#### WoG:
- added missed crystal warehouse properties;


### Version 2.125

#### Advanced Classes Mod:
- Fixed sometimes the animation of a stack isn't updated after receiving a damage from scripts (Like Magic Artillery).
- Fixed Phoenix type of revival not triggering immediately after scripted damage.

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era":
    - fixed uneven tooltips on objects;

#### WoG:
- updated plugin "RMG_CustomizeObjectProperties.era":
- added support for the object "Mithril Warehouse" - graphics by @Grossmaestro;
- corrected the description in the dialog;


### Version 2.124

#### WoG:
## Added a new major plugin "RMG_CustomizeObjectProperties.era":
> [!NOTE]
> Random Map Generator (hereinafter RMG)
    - This plugin allows you to:
    - add completely native for Heroes 3 Creature Banks with the object type "16";
    - change any existing banks;
    - change sounds for visiting and surroundings for all objects;
    - generate WoG objects RMG (no more replacing the necessary objects);
    - add new objects to the game mechanics with full AI support (No more "Pyramids"!):
        - already added "Resource Warehouses" from HotA;
        - in development "Watering Hole" and "Gazebo";
> [!TIP]
> All of the above is done ONLY with the help of JSON files. No more objects.txt!
> Now everyone can add their own objects

# And now the most interesting:
### Two new buttons have been added to the Random Map creation menu:
- "RMG settings" - opens a new dialog, inside which you can (should):
    - customize ANY generation for yourself!
    - enable/disable most objects for the RMG;
    - customize the maximum number of objects per map/zone;
    - change the value of objects;
    - change the base cost of creature dwellings;
    - change the density of object generation;
    - change the value of objects (later I will try to work with zone limits as well);
- "Dice" - before each generation, create truly random settings for all objects, which turns each map into a unique set of objects;

#### Game Enhancement Mod:
- updated plugin "GameplayEnhancementsPlugin.era":
- Added the ability to view descriptions of hints above objects on the adventure map while holding down the "Alt" key;
- You can change the list of objects and the hotkey for working in the file "Runtime/gem_AdventureMapHints.ini";
- You can enable/disable the display of hints through the GEM settings window;

#### Advanced Classes Mod:
- Added a fix to prevent critical hit damage overflow (recheck MF:D/F value before applying).
- Fixed the descriptions of creature specialists (again).


### Version 2.123

#### HD-Mod:
- updated up to 5.5 R29
- Added many graphic settings to HD-mod Launcher - try new modes

#### Advanced Classes Mod:
- Fire Mage: New implementation for Fire Mage's Fireball attack in order to fix some behaviours (like not triggering once the commander learns Strike All Around)
- Fixed incorrect bonuses shown for the descriptions of creature specialities.

#### ERA Scripts:
- Achievements: Fixed the special effect of Slayer achievement (forces enemies to skip their turns in the battle) did not skip non-living creatures.
- Remagic: Fixed the interaction with Summon Elemental option (allowing you to summon elemental on the adventure map). Orb of Tempestuous Fire now correctly boost the number of Fire Elemental summoned.
- Hero Limit: Fixed the hint text in the tavern when you already reached the hero limit and try to recruit a new one.
- Zombi-flesheater: Fixed the hero not receiving experience on the eaten stacks.
- Fixed the hook trigger FU(ES_OnAfterMelee) and FU(ES_OnAfterShoot) not working. This should the problems of some creature abilities like Zombie-flesheaters.

#### Game Enhancement Mod:
- Added a feature showing the keymaster's tent visiting status when you hover over/right-click on a Border Guard/Gate
- Added a fix to prevent AI gets into an loop in the battle after reviving their troops.

#### WoG:
- Added missed 63-type objects into zaobjects.txt to allow its generation with RMG;

#### WoG Scripts:
- Enhanced War Machines I/II: Fixed First Aid Tents possibly to set the creature at 0 hp after healing.
- Enhanced Monsters: Hopefully fixed the speed of Devils/Arch Devils messing up after battle replay.
- Garrisons: Restored the landmines/quicksand spells in garrisons (were removed as they damaged the guards in garrisons for some reason).
- Mirror of the Home Way: the exorbitant fee for use has been disabled;


### Version 2.122

#### Advanced Classes Mod:
- Fixed possible to select a class in battle
- Fixed ACM bonuses from Scouting events not translated.
- Added a switch for "Switching actions" script, allowing it to be toggle on/off by external scripts.

#### ERA Scripts:
- Achievements: Fixed erm error when visiting a witch hut with no skill.
- Lizard Warrior Ranged Retaliation: Now they only retaliate with one shot even if they can shoot twice in normal attacks (same logic as Crusaders' retaliations).

#### Game Enhancement Mod:
- Fixed Spell Research not working properly when the amount of spell in a level is fewer than usual (happens when most spells are banned in map editor or scripts)
- Added a fix for stack exp spells immunity check.


### Version 2.121

#### HD-Mod:
- updated up to 5.5 R19

#### ERA Scripts:
- Fixed text corruption in New Cover of Darkness
- Adapted Military Duty so it can be customised by external scripts.

#### Game Enhancement Mod:
- Fixed pressing F to cast not working for Faerie Dragons when the owner hero cannot cast.
- Fixed stack exp messing up in battle replay after quick combat

#### WoG Graphics Fix Lite:
- Updated up to v2.19.5

#### WoG Scripts:
- Hero Specialty Boost: Secondary Skills specialist with the ability to cast a spell at the beginning of battle no longer requires spell book to activate.
- Living Scrolls: Living Scrolls now works without spell books.
- Rogues attacks heroes at random: Fixed interfering Achievements option and external scripts.


### Version 2.120

#### Advanced Difficulties Mod:
- added compatibility between ADM and MNM. Now when grow beyond 4k option is active MNM will show correct stack size in hint text and dialogue picture

#### Game Enhancement Mod:
- Battle Replay stack exp fix: Now use a more reliable way of getting army pointers

#### WoG Scripts:
- Mithril Enhancement: Improved the compatibility between Mithril Enhancement (Monolith feature) and GEM Monolith Locator feature.
- Emerald Tower: now it Makes number of creatures to sacrifice modable.


### Version 2.119

#### Game Enhancement Mod:
- Fixed wrong constants;

#### ERA Scripts:
- Capture Garden and Mills: fixed capturing;


### Version 2.118

>[!WARNING]
> Don't update HD-mod cause it's newer version does conflict with some plugins;

#### Game Enhancement Mod:
- Fixed messing up creature stack experience data on battle replay in some scenarios (affecting Metamorph option).

#### WoG Scripts:
- Death Chamber: Now the hostile spell casting before action is only triggered when it's a monster action (Walk/Defend/Walk and Attack/Shoot).

#### Other:
- other minor fixes;


### Version 2.117

>[!NOTE]
> 16 2-Ways Monoliths mod is removed from the assembly cause of lack of stability;

#### Advanced Difficulties Mod:
- Fixed Creature Banks settings

#### Advanced Classes Mod:
- Now Magic Mushrooms option is disabled, as it conflicts with several features in ACM
- Removed Anti-magic from the random spell granted from casting GM Resurrection, as it prevents further use of Resurrection.
- Fixed neutral commanders' abilities not adapted by ACM.
- Fixed improved Cure breaks the possibility of casting Resurrection on killed units (due to changing the HP of them).

#### ERA Scripts:
- Third Class: Now this option is partially compatible with ACM. Enabling both this option and ACM allows you to choose from 3 skills instead of 2 when hero levels up.

#### Game Enhancement Mod:
- Health Bar: Added opportunity to set health bar below creature number label
- Fixed weird interaction when there are duplicate of combination parts
- Fixed GEM plugin text
- fixed version determination with scripts;

#### WoG Scripts:
- New Battlefields: Fixed new battlefields sometimes not enabled.
- Neutral Town and Creatures Bank Growth: fixed CB monthly guard reset
- Week of Monsters: Script is rewritten and is able to be played with
- Fishing Well: Now Tunnel event will only be activated in random maps (as it potentially breaks the compatibility with some custom maps)
- Mithril Enhancements: Fixed an erm error of !!MN:R (do not use short form of coordinates here like MN4, use MNv4/v5/v6 instead)
- Artillery: fixed auto spell target side when casting is by artifacts after the prevent shot;

#### WoG:
- Fixed Multilanguage support plugin


### Version 2.116

#### Advanced Difficulties Mod:
- formatted some text lines in json file
- Commanders in creature banks will no longer gain abilities and slightly reduce their scaling at the game start
- removed extra fonts

#### Advanced Classes Mod:
- fixed dlgs text display

#### Game Enhancement Mod:
- added combat health bar
- added map Scrolling on the mouse Wheel and RMC
- added town heroes deleting
- added dlg command confirmation with spacebar
- removed "creature stats texts.era"
- Fixed battle replay loosing experience lines

#### WoG Scripts:
- Metamorph: Fixed possible to transform when the space is not enough.
- Recreated GetRandomMonster function (used in Week of Monsters/Metamorph)
- added gosolo support for scouting script


### Version 2.115

#### WoG:
- Removed debug message that appeared when opening dialogs


### Version 2.114

#### Game Enhancement Mod:
- Fixed messing up creature stats with stack exp after battle replay when the stack was killed with Summoned flag. This fixed the stats of Metamorphs and probably some 3rd party scripts.

#### WoG:
- some plugins have been rewritten to improve game stability

#### WoG Graphics Fix Lite:
- Fixed WM II catapult small icon

#### WoG Scripts:
- added support for the plugin for generating WoG objects on random maps (the plugin is currently available in the VIP channel)
- Witch Commander Huts: Added the ability to refuse the offered skill

#### Other:
- added ERA source code
- updated and added headers for creating plugins for using ERA API


### Version 2.113

#### Advanced Classes Mod:
- corrected ERM error during combat with healing

#### ERA Scripts:
- Removed "Bandit Ambush" option, as it is highly similar to "Rogues attack heroes at random".
- Removed unused functions erm files

#### WoG Scripts:
- now triggers from the second day only (same as daily events from the original game)
    - Masters of Life
    - Heroes create magic plains each day
    - Hero's upgraded lvl 7 monsters become lvl 8 


### Version 2.112

#### Advanced Classes Mod:
- Now Fire Mages and allies will still be immune to their own Fire Ball with Orb of Vulnerability presented.
- Now Diplomacy cannot attract creatures that cannot be generated on the map (Must set MA:H=0 beforehand).

#### Game Enhancement Mod:
- hotfix


### Version 2.111

#### Advanced Classes Mod:
- in multiplayer games text from Estate/Natural Healer/Secret Sets ability wont show up for remote player
- fix MP issue were it was possible to select enemy commander spell (Archmage/Warden class) during combat, leading to   desync
- Its now slighlty more difficult to get high stats value for Prayer and Bless spell
- various fixes for MP games
- Dispel is now an Air Spell and to compensate Disguised moved to Water
- Fixed Scouting Set bonus message before combat
- Power of the Dragon Father changed artifact description
- Badge of Courage lost mind immunity for all troops
- Warden commander class spells now have proper scaling based on spell modifier
- all spells cast by commanders now have a 50% chance to give +1 kill count
- Fixed the compatibility with ERA 3.9.15 (Estates hook)
- Disable Economy (ES option) as it creates multiple text description and specialty compatibility issues.
- Optimise HL triggers (Note that they executes for hero starting with high level by default. Here we use   i^acm_isGameStarted^ to skip the HL process before game started)
- corrected Mutare specialist text
- slightly reduced Fire Shield damage scaling
- fixed commander zero movement bug with Hunter class
- Prevent reducing the stack number of the healing creature if it has BM:B>BM:N
- Ogre shield has a small chance to block 50% damage
- Wooden Dwarv shield gives bonus life to level 1 and level 2 troops
- Gnoll shield applies magic mirror in the first battle round
- commander artifacts scaling halved
- commander artifacts no longer lose bonus if unequipped
- commander attack skill (Basic to Grandmaster)now scales from 5-25, same as defense.

#### ERA Scripts:
- Fixed game freeze when displaying achievements.
- Added compatibility with the WoG Graphics Fix mod.

#### Game Enhancement Mod:
- Main plugin update to version 1.7:
  - Changed cursor when hovering over version numbers in the main menu.
  - Added the ability to open the changelog of the game assembly (click on the installed build version).
  - Added the ability to open the changelog of the ERA engine (click on the ERA version).
  - Reminder about the ability to go to the website with the latest version (click on the latest assembly version).

#### WoG Scripts:
- Castle Upgrading: Fixed the growth data shown in the right-clicking dialogue on creature icons in towns.
- Random Heroes: Fixed the random hero becomes available for all the players after battle (if he/she was banned in the map).


### Version 2.110

#### Advanced Classes Mod:
- Disabled remove theoretical battle ai vs ai
- Now the rate of Master/Grandmaster Necromancy is 20%/25% (was 17%/20%)
- Alternative Necromancy:
    - Now the choice of creature to raise for alternative necromancy will be reset when the hero's respawned in taverns.
    - Now the Necromancy rate of raising a custom creature is calculated based on the current value:
        - Walking Dead: 80% of the original value
        - Wights: 55% of the original value
        - Vampires: 30% of the original value
        - Liches: 25% of the original value
        - Black Knights: 15% of the original value

#### ERA Scripts:
- Mortal Heroes: Fixed the icon of speciality occasionally not getting reset when the hero gains a new speciality.

#### Game Enhancement Mod:
- added main menu items font selection;
- added question before opening website;

#### Other:
- Added Vietnamese language in the language selection dialogue;
- Some mods get icons;
- Added Heroes Chronicles Campaigns;


### Version 2.109

## HD Mod:
- The following tweaks are now enabled by default:
    - `Fix.Crit.MapsOver5000` - fixes crash with a huge number of maps;

#### ERA Scripts:
- Mortal Heroes: fixed a code type;

#### Game Enhancement Mod:
- Added a fix for incorrect calculation of the defense ignoring bonus;


### Version 2.108

#### ERA Scripts:
- Mortal Heroes: fixed a code type;


### Version 2.107

## HD Mod:
- The following tweaks are now enabled by default:
    - `Misc.TournamentSaver` - creates unique saves for each game every day;
    - `Misc.RenameRandMap` - creates a unique name for each map created by the Random Map Generator;
    - `UI.Ext.TownMgr.AvailableInsteadGrowth` - displays the number of creatures available for hiring in the town window, instead of growth;
    - `UI.Tavern.InviteHero` - allows you to select the next hired hero after purchasing the current one;
    - `UI.Ext.AdvMgr` - supports an extended tooltip in the adventure map status bar;

#### Advanced Classes Mod:
- Alternative Necromancy is now activated by left-click on Necromancy icon (was right-clicking).

#### ERA ERM Framework:
- added NPC table data;
- added SWAP_MANAGER address (Hero Meeting Manager);

#### ERA Scripts:
- Town Treasures: Fixed sometimes not possible to loot Red player.
- Night Scouting: Optimised the dialogue for checking Assassins owned by heroes.
- Mortal Heroes:
    - Prevent generating the same specialties when spamming battles in the same location.
    - NPC reset now made by WoG function, higher "Enhnanced Commanders" -option compatibility

#### TrainerX:
- Fixed not possible to change the level of heroes not belong to the current player.

#### WoG Graphics Fix Lite:
- fixed gogs/hellhounds small portraits (they were mismatched previously)

#### WoG Scripts:
- ##  "Week of Monsters" option is temporary disabled;
- Standardise the interaction of secondary skills (Estates II, Scouting I/III). Now they are activated by left-clicking on secondary skill icons from hero screen. They cannot be activated when it's not on the player's turn/the hero does not belongs to the player.
    - When enabling both Scouting I and Scouting III, the customization dialogue of Scouting I would be activated by right-clicking on the Scouting icon. (as the left-clicking dialog is occupied by Scouting III).
- Released z250-z265, z770-z786 from Scouting III script. Now they can be used freely.
- Scouting III: Basic Scouting can no longer steal resources and spells (must advance to Advanced level to use). Fixed wrong hero primary skills displayed of the town infiltrated.
- Artillery: restricted ballistas' amount at prevent shot with  1;
- Enhnanced Commanders: small code optimization, Astral spirit spell reset fix;

#### Other:
- Added (xxx_OnResetHero) hook to deal with hero variables (or global hero variables). This is to help reset the choices of secondary skills/artifacts when the hero is dismissed/defeated and respawn in taverns.
- added missed AB's campaigns data


### Version 2.106

#### Advanced Classes Mod:
- Axe of Centaur now gives +5% physical crit chance
- Spell Trainer for summoning spells now gives percent bonus (weaker early game, stronger late game)
- Helm of Unicorn, Ammo Cart and Ammo Cart WM Upgrade provide more spell point regeneration after combat
- Replenish SP Ammo Cart upgrade now requires Warfare(Tactics) secondary skill instead of Learning (makes it more accessible for Warriors, since they can struggle having enough SP). Overheal Upgrade now requires Learning, instead of Warfare.
- Ogre's Club of Havoc fixed stun ability not working
- Pacifist ability will not reduce low level units damage by 50% anymore (thanks to Diozia)
- Fix Diplomacy not working properly
- Rebalance Cripple effects. The minimum speed of creatures is 3 instead of 2 (same stats of peasants).

#### Advanced Difficulties Mod:
- Fixed: additional abilities will not accumulate in battle replay (thanks to TheInvisible1966)

#### ERA Scripts:
- Mortal Heroes: Now Aura of Curse speciality no longer grants you a hidden spell speciality. Improved battle log, now it's less confusing.
- Removed abundant functions;

#### Game Enhancement Mod:
- Added Hota style Mana Vortex interaction: Mana Vortex is now activated manually and can only be used by a guest hero. Additionally, it's not possible to use Mana Vortex in allies' towns.

#### WoG Graphics Fix Lite:
- Update the mod to version 2.19.0;

#### WoG Scripts:
- Adventure Cave: Now abilities obtained from Hermits can be used in network battles.


### Version 2.105

#### ERA Scripts:
- enhanced creature specialists: changed hook and optimized script;
- Skeletons with artifacts: removed animation when combat is hidden;

#### WoG Scripts:
- Artillery: fixed crash when attacking towns with towers;

### Version 2.104

#### Advanced Classes Mod:
- Fixed showing Plunder message when a human player's town is captured by AI

#### ERA ERM Framework:
- Added an initialization of battle variables OnSetupBattlefield;

#### ERA Scripts:
- Now backpack artifact is fully compatible with ACM (again). By enabling this option with ACM, it allows movement points artifacts to provide movement points while in backpack.

#### Game Enhancement Mod:
- Disabled invalid Quick Combat buttons and dialogues in the Tutorial map (as the whole Quick Combat feature is disable in Tutorial).

#### WoG Scripts:
- Added a function in Masters of Life to allow injecting by external scripts.
- Refactor neutral bonuses script, boost the performance and resolve a potential variable crossing issue


### Version 2.103

#### Advanced Classes Mod:
- Fix possible being able to cast Forgetfulness on non-shooter

#### WoG:
- Fixed a crash when trying to create random maps;
- Added pictures for the Chronicle campaigns;


### Version 2.102

#### ERA:
    - ATTENTION! examples of using all innovations are in the file /Help/Era manual/era iii changelog.txt;
    
- ## updating the ERA.dll kernel to version 3.9.15:
- Updated erm_hooker.era plugin to version 3.0:
  - Switched to modern patching API from era.dll.
  - Implemented protection from overlapping patches.
  - Implemented protection from patch restoration if patched code was changed by third-party code.
  - Improved patch bridge code.
  - Added version reporting (RMB on Credits in game menu).
  - Patch report file (Debug/Era/erm hooks.txt) uses human readable ERM function names instead of numeric IDs now.
- Added support for ERM script libraries. Scripts, located in "Data/s/lib" directory are considered library scripts. They are loaded before other global scripts and before     all map scripts (both internal and external). Such scripts must be propertly written, use only named variables and functions with prefixes. They must not influence the gameplay, interface or other scripts. They should be treated as a callable collection of functions, together with related constants and data structures.
- Era Erm Framework scripts are moved to "Data/s/lib" and can be used in maps now, even in maps, disabling global ERM scripts.
- Fixed DL:H command. Any string is accepted as hint. The hint is copied to a dialog internal location and automatically freed on dialog closing. No more need to use global z-variables for custom dialog hints. Hints are not interpolated at show time anymore.
- Modified "IF:L" command to allow any string as argument and automatically escape '%' character. Previously strings with '%' led to garbage results or even crashes.
- Modified "HE:B0", "HE:B1", "HE:B3" commands to allow any string as argument.
- Rewritten WoG "ApplyString" and "NewMesMan" functions, allowing any string in multiple ERM commands (CA, LE, GE, etc):
    - Disabled syntax of setting event message to the one from event with given ID (ex, "GE:M30" for event with ID 30).
    - Deprecated syntax of using -1 instead of empty string.
- Extended SN:K(str)/(ind)/[?](strchar or char code) syntax. If result is integer variable, char code is returned instead.
- Extended 'VR:F' command with the 4-th parameter:
    - If (defaultValue) is specified and variable does not fit (minValue)..(maxValue) range, it will be set to (defaultValue):
    ```
    !!VR(intVar):F(minValue)/(maxValue)/(showErrors)/(defaultValue);
    ```
- Improved stability of dynamic ERM commands execution using 'ExecErmCmd' API. Added support for all ERM 2 variables in command parameters.
- Extended ERM fast memory buffer for string literals and string arguments in ERM commands and triggers from 1 MB to 3 MB.
- Added possibility to increase buffer size for compiled erm scripts using heroes3.ini setting. The default value is 128 MB. Single ERM command need ~0.5 KB:
    - CompiledErmBufSize = 134217728; maximum size of a buffer for compiled erm scripts (does not influence dynamic compilation on the fly using PersistErmCmd or ExecErmCmd)
- Disabled ERM tracking for Era Erm Framework mouse and keyboard handling code.
- Improved ERM tracking report formatting.
- Added new event "OnBeforeLoadGame" for plugins. It occurs right after old game leaving and before new game loading.
- Added new option "Debug.CopySavegameOnCrash" to heroes3.ini. The option is on by default and enabled copying of last used savegame to debug directory on crash, which may be useful for crash investigation.
- Moved a few messages from code into era.json for further localization:
  - era.no_memory_for_erm_optimization;
  - era.game_crash_message;
- Refactored and updated Era SDK files in "Tools/Era/SDK". For C++ use "era.h" and "era.cpp". For Delphi use "era.pas".

- Added the following functions to Era Erm Framework:
    - ```
        !?FU(Interpolate);
        ; Interpolates ERM variables inside given string (%v1, etc). Can be used for nested translation strings like %T(...) is json.
        !#VA(strPtr:x);    Source string.
        !#VA(resultPtr:x); OUT. Result string.
    
        Example:
    
        !!VRi^edu_age^:S33;
        !!VRs^edu_name^:S^Xeon^;
        !!VR(templateStr:z):S^%%s(edu_name) is %%i(edu_age) years old^;
        !!IF:M(templateStr); displays "%s(edu_name) is %i(edu_age) years old"
        !!FU(Interpolate):P(templateStr)/?(interpolatedStr:z);
        !!IF:M(interpolatedStr); displays "Xeon is 33 years old"
        ```
    - ```
        !?FU(Trim);
        ; Trims #0..#32 characters (space and control characters) from both sides of the string.
        !#VA(strPtr:x);    Source string.
        !#VA(resultPtr:x); OUT. Result string.

        Example:

        !!VR(text:z):S^    Hello World    ^;
        !!FU(Trim):P(text)/?(text);
        !!IF:M^%(text)^; displays "Hello World" without leading and trailing spaces
        ```
    - ```
        !?FU(StrPos);
        ; Finds the first occurance of needle string in the haystack string. Returns offset from string start or -1 for faulure
        !#VA(haystackPtr:x); String to search in
        !#VA(needlePtr:x);   String to seacrh for
        !#VA(result:x);      Result offset in the haystack string or -1.
        !#VA(offset:x);      Zero-based offset in haystack string to start search from. Default: 0.

        Example:

        !!VR(text:z):S^Hello World^;
        !!FU(StrPos):P(text)/^World^/?(substrPos:y);
        !!IF:M^%(substrPos)^; displays "6"
        ```
    - ```
        !?FU(StrReplace);
        ; Replaces all occurencies of Pattern string in the Source string with Replacement string. Returns final string.
        ; Can be used inside triggers only.
        !#VA(sourcePtr:x);      Original string to perform replacements in
        !#VA(patternPtr:x);     What string to replace
        !#VA(replacementPtr:x); Replacement string
        !#VA(result:x);         Result string index

        Example:
    
        !!VR(text:z):S^You should cast the spell. Spell casting increases your intelligence^;
        !!FU(StrReplace):P(text)/^cast^/^learn^/?(text);
        !!IF:M^%(text)^; You should learn the spell. Spell learning increases your intelligence
        ```
- Added the following constans to Era Erm Framework:
    - CHAT_EVENT_TYPE_XXX   for 'OnChat' event subtype
    - CHAT_EVENT_RESULT_XXX for 'OnChat' event result
- Added the following exported functions to era.dll:

  (* Compiles single ERM command without !! prefix and conditions and saves its compiled code in persisted memory storage.
     Returns non-nil opaque pointer on success and nil on failure. Trailing semicolon is optional *)
  function PersistErmCmd (CmdStr: pchar): {n} pointer; stdcall;

  (* Executes previously compiled and persisted ERM command. Use PersistErmCmd API for compilation *)
  procedure ExecPersistedErmCmd (PersistedCmd: pointer); stdcall;

  (* Translates given string. Returns static translated string address, which will never be deallocated *)
  function trStatic (const Key: pchar): pchar; stdcall;

  (* Translates given string. Pass parameters as pairs of (key, value). Returns temporary string address, which must be immediately copied to a safe location *)
  function trTemp (const Key: pchar; Params: pointer to array of pchar; LastParamIndex: integer): pchar; stdcall;

  (* Returns human readable string for ERM event ID. Usually it's ERM trigger human readable name or ERM function name.
     The caller MUST free returned memory block using MemFree from era.dll *)
  function GetTriggerReadableName (EventId: integer): {O} pchar; stdcall;

  (* Installs new hook at specified address. Returns pointer to bridge with original code. Optionally specify address of a pointer to write applied patch structure pointer to.
     It will allow to rollback the patch later.
     Handler function must use stdcall convention. It receives hook context pointer and must return non-zero value in order to execute overwritten code.  *)
  function HookCode (Addr: pointer; HandlerFunc: THookHandler; {n} AppliedPatch: ppointer): pointer; stdcall;

  type
    PHookContext = ^THookContext;
    THookContext = packed record
      EDI, ESI, EBP, ESP, EBX, EDX, ECX, EAX: integer;
      RetAddr:                                pointer;
    end;

    THookHandler = function (Context: PHookContext): LONGBOOL; stdcall;

  (* Calculates number of bytes to be overwritten during hook placement *)
  function CalcHookPatchSize (Addr: pointer): integer; stdcall;

  (* The patch will be rollback and internal memory and freed. Do not use it anymore *)
  procedure RollbackAppliedPatch ({O} AppliedPatch: pointer); stdcall;

  (* Frees applied patch structure. Use it if you don't plan to rollback it anymore *)
  procedure FreeAppliedPatch ({O} AppliedPatch: pointer); stdcall;

-  Modified some exported function signatures. Many of them now use TInt32Bool type (32 bit 0 or 1) instead of boolean for better compatiblity with ERM:

      type
        TIsCommanderIdFunc       = function (MonId: integer): TInt32Bool stdcall;
        TIsElixirOfLifeStackFunc = function (Stack: Heroes.PBattleStack): TInt32Bool stdcall;
    
      function IsCommanderId (MonId: integer): TInt32Bool; stdcall;
      function SetIsCommanderIdFunc (NewImpl: TIsCommanderIdFunc): {n} TIsCommanderIdFunc; stdcall;
      function IsElixirOfLifeStack (Stack: Heroes.PBattleStack): TInt32Bool; stdcall;
      function SetIsElixirOfLifeStackFunc (NewImpl: TIsElixirOfLifeStackFunc): {n} TIsElixirOfLifeStackFunc; stdcall;
    
      (* Returns 32-character unique key for current game process. The ID will be unique between multiple game runs. *)
      procedure GetProcessGuid: static_pchar; stdcall;


- Increased performance of "Substr" function from Era Erm Framework.
- Changed unsafe Era hooks with manually specified hook sizes to fully automatical hooks with hook length calculation using integrated disassembler engine.
- Fixed bug: "OnWinGame" and "OnLoseGame" events were not executed after "OnGameLeave", because ERM engine was disabled by that time. Now "OnWinGame" and "OnLoseGame" occur right before "OnGameLeave".
- Fixed ERM bug. Local array item access by variable index lacked lazy evaluation support. Constructions like "!!if&v1<>v1/(array[hugeValueVar])" used to produce runtime warnings. For now invalid item index is changed into 0, producing runtime error only in case of real item access.
- Fixed IsCommanderId function crashing.
- Fixed game bug: typing in chat bar produced phantom chat mouse button click events.
- Fixed crash, occuring when "Debug.TrackErm" option is disabled. The bug was introduced in version 3.9.14.
- Fixed bug: ERM memory context was lost in exceptions because of new fast exit to main menu implementation.
- Fixed WoG complete AI battle detection. Autoclosing dialog timer is not compared to 0 anymore. The "gosolo" cheat works in battles again without ERM errors.
- Deprecated exported 'ApiHook' and 'Hook' functions. 'Hook' will show error message, while ApiHook is preserved for legacy only. Use 'HookCode' instead or patcher_x86 API directly.
- Fixed old event handling bug. Triggering ERM event with disabled ERM resulted in global event not being generated either. For example, Era and plugins could not handle 'OnSavegameRead' event if ERM was disabled at the moment of savegame loading.

#### Advanced Classes Mod:
- Now piecing spell immunity no longer works on own troops
- fixed self heal on First Aid Tent when right-clicking it in combat
- Fixed ACM Before Attack/After Attack hooks.
- Fixed not granting the position of stack for war machine hints
- Fixed Scroll of Summoning not working when equipping more than 1;
- Fixed details of Fire Shield, including
    1. Now we check if the targeted stack has been casted Fire Shield by the hero, instead of checking whether the hero has casted Fire Shield on any of the stack to determine whether to summon Fire Elemental
    2. Remove all the BG usage in MF1 for Fire Shield, avoiding compatibility issues.
    3. fixed Fire Shield calculation

- Torosar now has his Block ability capped at 100% chance/95% damage block
- Fixed the descriptions of Commander specialists
- Prevent reducing the stack number of the healing creature if it has BM:B>BM:N
- Fixed Boots of Polarity giving not refreshing screen after giving movement points
- corrected Mutare specialist text
- slightly reduced Fire Shield damage scaling
- fixed commander zero movement bug with Hunter class
- Badge of Courage no longer grants Mind Immunity
- Power of the Dragon Father changed text to show it doesn't protect against Dispel
- Fixed kill count on battle replay.
- Added battle log for Natural Resistance (as many players found this ability confusing)
- Warden commander-class spells now have proper scaling based on spell modifier
- all spells cast by commanders now have a 50% chance to give +1 kill count

#### Advanced Difficulties Mod:
- correction of wrong Battle Reward calculation with CB settings (thanks to Maximo)
- Creature Bank dif settings slightly reduced commander HP bonus per week on lower difficulties
- Fixed possible to obtain battle reward when the attacking hero is killed
- Fix possible to give AI exp even when it shouldn't (reaching level cap or already level 6424).

#### Easy Cheats:
- Released new mod "Easy Cheats" with really easy to type and remember cheats and built-in ERM console. Type "help" in chat input for details (Don't forget to enable it in the Mod Manager).

#### ERA Scripts:
- Evading Halflings: Fixed the range of damage to be evaded.
- Peons:
    - Move the position of Peons button by 5 pixels to the right to not cover the income number
    - Now it's possible to send the troops from the visiting hero to work if there is no troop in the garrison
- Fixed Leprechaun bank loan not updating screen immediately
- Night Scouting: Fixed the picture of Assassin DLG.

#### Game Enhancement Mod:
- Seer Huts: Combo art pieces can no longer be chosen as the quest item in Seer Huts
- Fix not trigger victory condition after capturing all 7 Griffin Towers in Long Live the Queen - Griffin Cliff scenario
- Fix a crash of battle without boat on the sea - it is resulted by missing background of the battlefield, triggered by events from custom maps when the hero move on the sea with Fly/Water Walk.
- Fix passability after visiting prisons with game bug fixes extended enabled

#### HD mod:
- Updated to version 5.5 R6 - thanks to baratorch;

#### TrainerX:
- TrainerX requires ERA 3.9.15 to work.
- Now TrainerX can be used in any map including Valery's maps that prevents WoGifications.
- Added Ctrl-click on hero portrait in Trainer main interface to centre the camera at the hero's location

#### WoG Scripts:
- Fixed an error when clicking on the morale amount with the 10SSkills mod active;
- Neutral stack exp: Fixed the interaction with stack exp option. It is possible to enable neutral stack exp without enabling the other stack exp.
- Metamorphs: fixed messed up stats of metamorph after they are transformed and given stack exp.
- Mithril Enhancement: Fixed upgrading mines effect lasts for the whole game (should be 1 week according to description)
- Small tweak to Emerald Tower (not changing fight value on enhancement)

#### Other:
- Multiple small scripts adjustments
- Added Commander creatures into objects.txt list to support their placements onto the map;
- files small reorganization;
- added the following templates for creating random maps to the hd mod set:
  - 8xm8a;
  - 8xm8;
  - 13th Region;
  - Battle Arena;
  - Blood Star;
  - Great Sands;
  - Magic of Decateron;
  - Pentagram;
  - Penteract;
  - Tesseract;


### Version 2.101

#### ERA:
- Fixed old event handling bug. Triggering ERM event with disabled ERM resulted in global event not being generated either. For example, Era and plugins could not handle 'OnSavegameRead' event if ERM was disabled at the moment of savegame loading.

#### Game Enhancement Mod:
- Fix cheats not working

#### Random Wallpaper Mod:
- unnecessary files were removed;

#### WoG Graphics Fix Lite:
- Update the mod to version 2.18.0;


### Version 2.100

#### ERA:
    - ATTENTION! examples of using all innovations are in the file /Help/Era manual/era iii changelog.txt;
    
- updating the ERA.dll kernel to version 3.9.14:
    - added screenshot capturing support:
        Added support for capturing game screenshots in png/jpg formats. The following function was exported in era.dll:

              (*
            Captures screenshot and saves it as a file. The format is detected automatically by extension. The following extensions
            are supported: 'jpeg', 'jpg', 'png'. By default in-game cursor is also captured. Returns success flag.

            'Quality' is used to specify jpeg saving quality (0..100).
            'Flags'   is a bit mask of function flags.

            TS_FLAG_HIDE_CURSOR = 1; // Hide cursor
              *)
          - function TakeScreenshot (FilePath: pchar; Quality: integer; Flags: integer): TDwordBool; stdcall;
        - Added new option "Debug.CaptureScreenshotOnCrash" to heroes3.ini. The option allows to capture screenshot on crash and save it in "Debug/Era/screenshot.jpg".
    - improved ERM execution stability:
        - Added automatical ERM tracking reset and settings restoration on game start or load.
        - Implemented automatical "Debug/Era" directory cleanup before generating debug files on crash.
    - improved debugging facilities:
        - Added runtime API for controlling ERM tracking. It can be used to omit well tested library from final ERM tracking log or for tracking particular code units only:
            - Added new option "Debug.AllowRuntimeErmTrackingControl" to heroes3.ini. The option enables or disables runtime control on ERM tracking. It's enabled by default and should be disabled in case of complex bug tracking, where no code can be trusted.
            -  The following functions were exported in era.dll:
                - procedure DisableErmTracking; stdcall; // Pauses ERM tracking. All previously tracked info is preserved.
                - procedure EnableErmTracking; stdcall; // Resumes ERM tracking.
                - procedure RestoreErmTracking; stdcall; // Sets ERM tracking to value, specified in heroes3.ini (the one used before runtime manipulations)
                - procedure ResetErmTracking; stdcall; // Clears all previously recorded tracks.
    - improved network gaming stability:
        - ### Warning. Using "OnGameEnter" for ERM hooks in network games does not work in Era < 3.9.14.
        
        Added support for "OnGameEnter" and "OnGameLeave" events in network games. Previously savegame transfer and loading on remote side used to trigger "OnAfterSavegameLoad", but not "OnGameLeave" + "OnGameEnter". That's why using erm_hooker plugin with "OnGameEnter" event resulted in unset hooks after the first end of turn.
          In network games the sequence of events after remote side end of turn is the following:
          
            "OnGameLeave"     - here were restore UN:C patches and erm_hooker unset hooks
            "OnSavegameRead"  - reading transferred savegame
            "OnAfterLoadGame" - fully loaded trasferred savegame
            "OnGameEnter"     - install UN:C patches and ERM hooks once again

    - other:
        - ERM execution is disabled after "OnGameLeave" event. MP3 and real time triggers are not executed outside of game main loop anymore. Previously triggers were executed in the context of game main menu.
        - Updated erm_hooker.era plugin and debug map.
        - "OnAdvMapTileHint" was renamed to "OnAdventureMapTileHint". The previous name is deprecated, but is kept for compatibility reasons.
        - Deprecated 'OnAbnormalGameLeave' event. HD mod way to return from combat screen to main game menu is not supported anymore.
        - Internal settings module refactoring.
        - IP selection dialog will no be shown in multiplayer setup screen if PC has only one IP address available.
        - Fixed ERM commands tracking with ';' inside string literals (ex. \^...;...^).
        - Fixed inaccurate routine and line detection by address in DebugMaps module.
        - Fixed buttons.dll plugin debug map.

#### Random Wallpaper Mod:
- Added a new menu for all;
- Replaced the logo in the main menu;
- Fixed "empty" pictures;
- Removed .pac/.vid file due to uselessness;

#### WoG:
- Fixed a bug with the experience of creatures from previous updates;

#### WoG Scripts:
- Fixed the logic for updating creature banks;
- Enhanced monsters: fixed speed of Archdevils;
- Enhanced War Machines III: Fixed healing of enemy units;

#### Other:
- Renamed triggers "OnAdvMapTileHint" to "OnAdventureMapTileHint";
- TrainerX/Enhanced Henchmen mods now also support multilingualism;


### Version 2.99

#### ERA Scripts:
- Fixed Cover of Darkness description corruption;
- The animation for the appearance of "Assassins" due to crashing during the battle is temporarily disabled;

#### WoG Scripts:
- Fixed Creature Banks refill;


### Version 2.98

#### Other:
- missing files restored;

### Version 2.97

#### ERA:
    - ATTENTION! examples of using all innovations are in the file /Help/Era manual/era iii changelog.txt;

- updating the ERA.dll kernel to version 3.9.13:
    - Improved exceptions tolerance for ERM engine (triggers and commands). ERM memory clean up is performed in case of exception, allowing to reuse ERM engine later after recovery. Exceptions may be used, for instance, to trigger fast quit from deeply nested dialogs.
    - Improved crash/exception handling. HD and WoG handlers are not called at all. Era's handler is called only once. Crash reports become more stable and accurate. Previosly multiple exception could take place and override the same logs.
    - Added experimental (may be subject of removal) exported function to quit from any dialog in main game menu.
    - Commanders without UNDEAD flag are also handled by Elixir of Life now. Plugins may override IsElixirOfLifeStack exported function to implement other behavior.
    - Added exported functions to era.dll, more steps on moving WoG hard-coded mechanics into replaceable API format. API setters return previously set implementation functions or null.
- The button to launch the language selection dialog now works in the campaign menu window;

#### Advanced Classes Mod:
- in multiplayer games text from Estate/Natural Healer/Secret Sets ability wont show up for remote player
- fix MP issue were it was possible to select enemy commander spell (Archmage/Warden class) during combat, leading to desync
- Its now slightly more difficult to get high stats value for Prayer and Bless spell
- various fixes for MP games
- Dispel is now an Air Spell and to compensate Disguised moved to Water
- Fixed Scouting Set bonus message before combat
- Artillery Shot can no longer attack friendly troops when the active turn is enemy;
- Fixed Fire Mage not casting Fire Ball after attack if they learn Strike all around
- Fixed Magogs not damaging own troops if they are hypnotized
- Fixed losing changes inside advanced classes mod.pac

#### Game Enhancement Mod:
- Replaced the mithril icon on the resource panel @Grossmaestro;
- Removed fog of war replacement;

#### Enhanced Henchmen:
- Fixed AI not using commander's banners on Henchmen;

#### TrainerX:
- removing artifacts did not previously trigger the original removal event;
- Fixed overwriting of the artifact "Speculum" when opening the map;
- Fixed the triggering of opening the additional options dialog when "Ctrl" is pressed;
- Fixed incorrect removal of artifacts from the hero structure;


#### Random Wallpaper Mod:
- Rewritten logo plugin; added support for drawing over video and managing the name and position of the picture in both menus;

#### WoG Scripts:
- Artillery: ballista starting shot has been fixed. Now the damage is dealt as described at 100/200/300% of the unit’s normal damage;
- Fixed possibly turning off stack exp on battle replay
- Added New Creature Banks refill support;

#### Other:
- Added preview files for Armageddon's Blade campaigns;
- Minor description edits;


### Version 2.969

#### ERA:
- ERA.dll kernel update
  - regeneration with the Elixir of Life has been reduced to 100 hp;
  - added exported function SetStdRegenerationEffect for plugins;

#### Random Wallpaper Mod:
- Fixed the inability to select map size in the scenario selection dialog;


### Version 2.968

#### ERA:
    - ATTENTION! examples of using all innovations are in the file /Help/Era manual/era iii changelog.txt;

- updating the ERA.dll kernel to version 3.9.12:
    - Implemented advanced ERM memory synchronization means in network games.
    -  Added !!IP:M command to mark associative variables (SN:W, i^^, s^^) for further synchronization.
  Syntax:
    !!IP:M^var_name_1^/^var_name_2^/...;
    !!IP:M0/^array_var_name_1^/^array_var_name_2^/...;
    -  Added !!IP:S command to perform synchronization of all marked variables and arrays. Use !!IP:D to specify targets for synchronization.
    After calling it marked variables cache is cleared.
    !!IP:S is automatically called right before sending 'start battle' network event with !!IP:D-1.
    - Added GAME_TYPE_XXX constants to Era Erm Framework (see UN:V 5-th parameter).
    - Added the following global variables to Era Erm Framework:
    i^battle_isActingSideUiUser^: bool. Is TRUE if acting side player is local human and thus can use all UI actions.
    Use it to prevent non-active network player from performing state changing UI actions.
    - Added the following functions to Era Erm Framework:
        - !?FU(Array_Move);
        Copies part of the array into another part of the array, overwriting existing values in a smart way.
        - !?FU(Array_Splice);
          Deletes specified number of items from start index and inserts new items in the same position afterwards.
        - !?FU(ActivateNextStack);
          Finds and activates next stack. Returns TRUE on success and FALSE if nobody can move in this phase.
    - Implemented possibility to select desired IP for multiplayer gaming.
    Vanilla game uses the first found IP address for PC, while PC may belong to multiple networks: LAN, WLAN, Virtual LAN, Internet (white IP address).
    - Added the following exported functions to era.dll:
        - Allocates new function ID and binds it to specified name if name is free, otherwise returns already binded ID.
        This function can be used to implement custom ERM events in plugins.
        The result is 1 if new ID was allocated, 0 otherwise.
        function AllocErmFunc (FuncName: pchar; {i} out FuncId: integer): TDwordBool; stdcall;
        typedef bool (__stdcall* TAllocErmFunc) (const char* EventName, int32_t &EventId);
    - Added new event for plugins/Lua: 'OnAfterReloadLanguageData'. It occurs whenever Era reloads all language json data from disk.
    - Rewritten creature regeneration ability support.
    (!) Plugins should not hook regeneration code and should use Era 'SetRegenerationAbility' API instead.
    - Exported function 'SetRegenerationAbility' in era.dll for plugins only (like new creature plugins).
    - Removed heroes3.ini option "FixGetHostByName".
    - Fixed bug: local static string arrays indexes were incorrectly calculated for non-const indexes in ERM 2 scripts, ex. (arr[i]).
    - Fixed bug in VFS.dll, due to which Era was not working on Wine. Null mask parameter for NtQueryDirectoryFile was treated as '*'#0 instead of '*'.
    
#### Advanced Classes Mod:
- prevents message display after combats for non active player
- Added definition of frequent used artifact variables. Currently, i^acm_%(ART_ORB_OF_VULNERABILITY)_equipped^ is used in Fire Mage's Fire Ball (their immunity to their own fire ball would be ignored is Orb of Vulnerability is presented)
- Added i^acm_meleeStack^ and i^acm_meleeSide^ to help with checking the melee attacking under !?MF1. No more BG:N trick needed.
- Fixed the immunity behaviour of Fire Mage if they happen to be Hypnotized
- Reworked Fire Shield rework. Now instead of checking Creature Id to know whether they should be immune to Fire Shield, we use hook to check if they should. This also prevent Fire Shield to visually show if the target is immune.
- Added FU(ACM_GetCustomFireShieldMultiplier) to be called by 3rd party scripts to determine additional Fire Shield damage dealt by specific monsters.
- Fixed MP compatibility of Archmage/Warden's spell table. Now you can't select the spell for your opponent
- Fixed campaign transfer feature.
- Fixed compatibility with TUM Enchanted: Soul Eaters now raise correct third upgraded skeletons.
- Now you are able to choose a spell in or outside of battle
- Partially fixed MP support - now in PVP battle, the change of commander spell type would be reflected to another side.
- Fire Mage: now their Fireball/Inferno attack ignores the spell immunity of hostile unit and also protect own units.
- Paladin Exp and Brute Gold: Fixed multiple logic glitches.
- Paladin Exp: Now bonus exp from damage is maxed at 10 million
(with all the bonuses. The value can be greater without overflow, only it's for balance concern)
- Added commander class constants (it's strongly recommended to add a new .erm with all the ACM constants for convenience)
- Reset bought spells when a commander is bought from a town
- Fixed AI not using summon elemental spells
- Fixed localization of "None" English word in erm
- Added new class names for adventurers of each faction
- Fixed erm error of commander's Strike All Around script
- Fixed screen update when putting on the second artifact with the same name

#### ERA Scripts:
- Mortal Heroes: Fixed campaign transfer feature

#### Game Enhancement Mod:
- the plugin and script for obtaining local and remote versions have been rewritten. To get the local version, a function is now used that returns a string value: "!!FU(gem_GetGameVersion):P?(gameVersion:z);";
- added a check for the presence of saved VoG options settings and a warning about the need to save if they are missing;
- Added ArchBugFixes.era [sources](https://github.com/Archer30/Era-Plugins/tree/main/ArchBugFixes);
- Updated Prima.dll: Fixed not doubling spell points when visiting Mana Vortex when the hero has >127 knowledge.

#### Enhanced Henchmen:
- Fixed campaign transfer feature.

#### Random Wallpaper Mod:
- the plugin for adding a logo has been rewritten to fix a crash when trying to open the game loading window;

#### TrainerX:
- added correct opening of the map after increasing the hero’s visibility radius;

#### WoG:
- Added the "ERA_MultilingualSupport.era" plugin, which allows you to change the language of downloaded resources from Lang/.\*json if localized. The list and parameters of localizations are specified in the file /Mods/WoG/Lang/era.json;

#### WoG Scripts:
- Neutral Town: Fixed elemental creatures cannot be upgraded in hill forts. Fixed neutral town option disabling Rampart Faerie Dragon option
- Added a fix to prevent getting random monsters not allowed to spawn on the map.
- Fixed wrong mapping of external dwellings giving extra growth to creatures in town.

#### Other:
- added the missing file /Tools/H3DefTool/Grid.pcx to launch H3DefTool;
- added the missing file h3wmaped_unleashed.exe to launch the advanced map editor;
- added a manual for disabling DEP (Help/DEP_tutorial.html);
- removed unnecessary tool files;

### Version 2.967

#### Advanced Classes Mod:
- Summon Elemental: Now we use the native way for summoning elemental, corrected the shadow of the battlefield, spell book icon and potentially fixed other issues
- Fixed GM Quicksand messing up highlight
- Commander class is now replay proof
- Kill count is now adding only after kill (instead of before kill). This also fixes in some situation that the kill isn't really there but is still considered valid, for example, some block/reflect abilities of the attacking unit, that prevents a kill, or the attacking unit is killed in the process (like burned by Fire Shield).
- Fixed STOIC_WATCHMAN not giving 10% resistance as the description says
- some format changes
- Now we use hook instead of playing UN:C at needed timing to cover everything in the game and clean our code.
It fixed the not showing correct spell point in the battle [problem](https://discord.com/channels/580473641104310301/580473641104310305/1238718760123109407)
- Fixed wrong condition checked for TUM 8th creature;
- Fixed not possible to raise Wights;
- Fix and balance Fortune;
- Grand Master Fortune now:
    - steals 2 speed, 3 damage, 4 attack or 4 defense on attack (slightly less than previous value);
    - Grand Maser Fortune now respect spell immunity (Black Dragons cannot be stolen by default)
    - Lowest speed is now 2
    - If not enough stats to be stolen, battle log shows the exact value stolen;
- small correction for Spell Point regeneration display
- secret class improvements;
- Fixed duplicate option in "Choose Class" option (at the start of the game). There are two "Ask after 5 levels". Now one of them is now Ask after 2.
- Fixed artifact set detection. Equipping two artifacts with the same name no longer reduces 1 from your set pieces count..
- The max kill count for commander is now at 9999 (visual change)
- AI now can also advance their class set stats with each victory (if they mange to loot one from human. They do not drop class sets due to &1000 condition);

#### Game Enhancement Mod:
- Fixed messing the first acting unit when the speed of two stacks are the same;
- rewritten GetTime function;
- updated version check function;

#### WoG:
- added locale list for the future change locale dlg;

#### WoG Scripts:
- Attacking in melee war machines fix removed cause it is already represented in the plugin;
- Enhanced War Machines III: Fixed possible to heal hostile stacks
- Fishing well: small init message fix;


### Version 2.966

#### Advanced Difficulties Mod:
- Now ranged stack exp abilities would never be given to melee creatures.
- Reduced the rate of guards accumulation for TUM creature banks.
- Added a check to prevent faulty value being executed.
- Neutral Difficulties: Now clicking on the reset button will also disable Mixed Neutrals if it was enabled.

#### Advanced Classes Mod:
- fixed possible erm error with Necromancy;
- When Eagle Eye I (learning spell on levelling up) is enabled, it would remove itself if no spell can be learned in the future. Now if ACM is enabled, this mechanism would not be activated.
- War Machine Upgrade dialog: Fixed the interaction when clicking on upgrade button without choosing any upgrade
- Buff the Landmine spell by doing these changes:
    - Now the spell can be cast if there are native terrain creatures on enemy stack
    - Native terrain creatures will see landmine as normal but will take damage from mines (this change has to be reconsidered after latest plays-testing)
    - Improved Arcane Prophet ability (now damage increase i shown when starting the combat and not randomly selected before every cast. Damage increase directly visible in the spell book). Updated artifact description of SP Reg artifacts.
    - Druid Concentration Perk now works with battle replay.
    - Lord ability or Town plunder now has a 2 week cool-down for each town
    - Master Warrior Perk corrected name. Hybrid classes now get the same amount of crit as Master Warrior
    - Brute commander passive now also work for defending hero
    - Hypnotize duration fix thanks to SadnessPower
- Improved the mouse interaction when clicking on luck icon from hero screen
- Improved mouse interactions (whether to disable standard action or when to disable, etc)
- Fixed the name of the secret class can be revealed before it's unlocked.
- Export some text in erm to json
- Removed unused TUM art table content
- Balanced Sniper class. Now the HP as damage is 7% + 1% for every 7 kills (as discussed). The max value is at 50%. For boss creatures (MA:P >= 5000), the max value is halved (25%).
- Now 10 ss mode is enabled automatically when over 10 skills can be obtained in the game, even if the 10ss or other plugin increasing skill limit are enabled after game starts.
- Extended the clickable area of acmlist.txt - Promoted commander class info so it's more comfortable to click.
- Put a "+" sign before static speed bonus in acmlist.txt. In this way it's less confusing to me.
- ACM - hero screen hotkeys:
    - Press A - current advanced class
    - Press W - advanced classes info
    - Press E - Bonus table
    - Press R - Spell Trainer table (if Enabled)
- Fixed Alt Necromancy allows you to choose higher level creature to raise even if the Necromancy level does not meet the requirement.
- ACM Estates shows in Kingdom Overview;
- No longer disable Alt Necromancy by default when TUM is enabled as they are compatible now.
- Scouting: Now it supports extended monsters. Only monsters with strength < level 8 are allowed to appear in random events.
- Nobility: Now it supports 8th creatures (TUM);
- Fixed spell points not x10 when summoning elemental on adv map;
- Recreated creature specialists. Now it works the native way, shows bonuses in creature dlg when not in combat. Works for Ignissa as well.
- Recreated right-click for details War Machines enhancement from hero screen/hero meeting screen. Now the feature support hero meeting screen.
- Fixed a critical issue: When you check creature info in non-combat, sometimes it shows info of commanders (ACM_beforeCreatureInfoDlg_Show).
- Added UN32 icons for new specialties
- Fixed all the mouse interactions on hero's specialty icons. Now Left mouse click will trigger a normal message dialogue instead of pop-up as it should.
- Disable useless mouse interaction on set names from ACM art set DL. Added set description when clicking on set names is planned but having to manage Russian language is not easy to do.
- Fixed Lord Haart's specialty: icon and text
- Passive for Paladin commander now works for defender
- Spells learned with Eagle Eye will be reset in case of Battle Replay
- ACM - Disable ACM backpack art feature, fix compatibility with spell desc;
- Disable ACM backpack artifacts feature, release ERA Scripts backpack artifacts from ban as ES option works slightly better and seems to be more welcome (as it works also for movement points arts).
- Release Gate Key from ban. Now it can be used to lock your town as in WoG. The effect would be changed in the future when we com up with new ideas.
- Fix compatibility with spell description mod. Now the incorrect text from spell book is disabled.
- Commander's Strike All Around now doesn't show -10% attack bonus in ACM bonus table
- Added a failed safe condition for Commander's Strike All Around script for secondary targets. This sciprt won't work if the attacker, the defender and the secondary targets are all in the same side (possible with Berserk); To solve this, we need to introduce a new hook to get the actual attacking stack. But this is a rare situation so we are not doing it for now"
- Fixed mouse interaction on spell points icon (for LMB, mouse action should be 12, not 13)
- Reworked all the movement points additions. Now you don't have to worry about the max movement points got changed after you open the hero screen. Fixed Master Pathfinding not granting you at least 1700 movement points every turn. Fixed Master/Grandmaster Logistics don't work with Logistics specialty.
- Revised creature specialties display. Now all the bonus stats, including native ones are show in creature specialty description.
- Fixed Ancient not getting +4% after 100 kills
- Fixed memory leak for War Machines description on the battlefield
- Reworked drain effect. Now it should work exactly like the native Vampirism mechanism. Tell me if anything is different

#### Enhanced Henchmen:
- Fixed not able to change henchmen when there is only one creature in the hero's army;
- Fixed Cancel text;

#### ERA ERM Framework:
- FU(UpdateNextStackTurn) would be executed once in !?FU(OnBattleRound_Quit)&i^battle_round^=0 to make sure the turn order is not messed up by scripts.

#### ERA Scripts:
- Fixed unlimited skeleton summons from Skeleton Artifacts option;
- Fixed crash of Devil sacrificing
- 28 Secondary Skills: Improved the compatibility with plugins changing sec skills amount.
- Ranged Death Stare: Now Ranged Death Stare does not work on commanders and level 8 creatures (despite level 8 creatures can be affected by Melee Death Stare). Fixed erm errors. Optimised mouse hints. Fixed erm errors. FU(ES_995_CheckIfStackAffectedByDeathStare) can be used by scripters to exclude their stack from the effect of Ranged Death Stare.
- Night Scouting: Fixed Assassins not showing up.

#### Game Enhancement Mod:
- fixed rare combat crash;
- Update "Game Bug Fixes Extended":
    - Fixed Force Field cursor shadow for defending player;
    - Fixed possibly getting stuck when AI revives a killed stack;
- Changed the fix of AI value overflow from dividing creatures AI value by 15 to 10. This is to soften the issue that AIs become much less aggressive after the division.
- Recreate Dragon Heart summon as the original way can summon dragons overlapping other units ([Discussion](http://wforum.heroes35.net/showthread.php?tid=4218&pid=138936#pid138936))
- Added a general fix to ensure in a new day, the max movement points and current movement points are equal for every hero - this is helpful to prevent some wog features and scripts messing this up;

#### Secondary Skills Scrolling:
- Fixed Tactics button not working when Tactics is not on the current page;

#### TrainerX:
- Now disabling/re-enabling events, build/demolishing town buildings would still work when a event/town is under the hero clicked.
- Added reversal god mode activated by Shift-clicking on the hero's portrait in the trainer's main interface, basically set everything to minimum.
- Fixed some error in Display Events feature
Note: Since now Display Events relies on erm hook to work, loading TrainerX during the game with F12 requires one extra step: save game and load.
- Improved TrainerX's ability to load after game started. Now you don't need to Press F12 + Save and Lod (only F12 needed) when loading TrainerX after game started
- Fixed possible erm error when checking hero screen from TrainerX main dialog.
- God mode can now be used when there is no hero for changing map visions and resources.

#### WoG:
- Fixed Dwellings of Efreeti and Pit lords switching around in zlagport.def

#### WoG Fix Lite:
- updated to version 2.17;
- [Fixed Sacred Phoenix sprite](https://discord.com/channels/665742159307341827/741855494276382801/1232159404359680041)

#### WoG Scripts:
- Now the Market of Time in Titan's Winter map works correctly;
- Optimised the compatibility with Warfare;
 - Emerald Tower: Added Living enhancement;
 - Mithril Enhancement: Now mithril enhancement effects on Windmills/Waterwheels are permanent (like in WoG 3.58f. Not sure why this was changed. The cost for enhancement is more reasonable for a permanent upgrade);
- Creature Relationship: Fixed creature type got corrupted after a conflict happens;
- Fixed warfare not setting all the skills at once;
- Enhanced Monsters: Fixed Devils possibly gaining free speed with Tactic phases activated in a battle
- Enhanced Artifacts I: Now the msg of Pendant Of Second Sight, Pendant Of Free Will and Surcoat Of Counterpoise will only be shown if their effects are actually activated. Fix Garniture Of Interference not being able to be traded for a magic skill on Monday.
- Now all the monster/artifact replacement script ignores customised neutral stacks and artifacts on the map.
- First Aid I: Prevent First Aid I to revive creatures when the original troops are completely killed in any case.
- Henchmen: Small optimisation to AI henchmen selection
- Emerald: Fixed creature names messing up after enhancement.
- Emerald Towers: Clarify the info when the player has not enough to pay.
- Altar of Transformation: Fixed neutral creatures not possible to be converted.
- Emerald Towers: Fixed 6 gems (appointment fee) are always returned. They should be returned only when no enhancement or 24 shots was chosen.
- Emerald Towers: AI will now no longer enhance Undead or Living as they can't use them properly.
- Fixed banning spells from Scholars: Now spells disabled from the map (instead of from wog options) will not trigger the script of banning spells from Scholars.
- Fixed hotseat support hint for Enhanced War Machines III
- Emerald Tower: Fixed showing double dialogues when returning the appointment fee (6 gems).

### Version 2.965

#### Game Enhancement Mod:
- restored end of turn button;

#### WoG Scripts:
- Fixed non replacing banned spells for scholars;
- Moved henchmen's warlord's banner to the hero's backpack when killed - thanks to Archer30;
- Small text fixes;

### Version 2.964

#### ERA ERM Framework:
- added constants about quest types and rewards;
- added function that refreshes all quests on the map (doesn't affect custom text);

#### Game Enhancement Mod:
- added 8px offset for the drawing custom dialogs near to game window borders;;
- removed extra pcx creation;

#### WoG Scripts:
- Fixed the description of Diplomatic artifacts when Enhanced Artifacts I/II and Diplomatic Bargain are enabled - thanks to Archer30;
- Enhanced Commander: Moved the place to jump (would not make a difference for commander though) - thanks to Archer30;
- Fixed defeating neutral stacks with random heroes not completing the corresponding seer hut quest - thanks to Archer30;
- Living Scrolls && Hero Specialisation Boost: removed auto casts on the immobilized stacks;

#### ERA Scripts:
- Capture mills and gardens: Added a coordinates check as there was a report about invalid coordinates - thanks to Archer30;

#### TrainerX:
- Now removing creatures or heroes on the map would also complete the corresponding seer hut quest - thanks to Archer30;

### Version 2.963

#### Game Enhancement Mod:
- Fixed mixing of units in towns (there were pikermen in the fortress and conflux);

#### WoG Scripts:
- New battlefields: non-working fields have been fixed - thanks to Yuritsuki;

#### ERA Scripts:
- Machine Capture: fixed crash when capturing other artifacts;
- Night scouting: fixed assassin switch not working;

### Version 2.962

#### Game Enhancement Mod:
- Removed hardcore memory edits;

#### WoG Scripts:
- Warfare: Fixed crash when AI tries to get one of Warfare Skill;

#### ERA Scripts:
- Elemental Suppression: Fixed possible to lose magic skills after battle - thanks to Archer30;
- Capture War Machines: Fixed disappearing of the captured War Machines;
- Removed unused script and text for Capture War Machines - thanks to Archer30;
 
### Version 2.961

#### Game Enhancement Mod:
- Added some 1st April scripts;
- Hill Forts - the cost of upgrade is calculated based on the level of the upgraded monster instead of the pre-upgraded monster - thanks to Archer30;
- Fixed maximum hero level restriction script - thanks to Archer30;
- Optimised flexible cheats input. Now space before the first word would be ignored - thanks to Archer30

#### WoG Scripts:
- Enhanced Artifacts II: Fixed Ring of the Magi and its components may not work for spell damage boost - thanks to Archer30

#### Advanced Classes Mod:
- Fixed possible to learn spells from Artifacts with GM Scholar - thanks to Archer30;
- Added a fix for future TUM Full - thanks to Archer30;
- Updated the graphics of Magic Want to be compatible with TUM - thanks to Archer30;
- Updated localization - Big thanks to DrD_AVEL_;
- Fixed reduced necromancy rate works only for attacking hero
- Fixed Alternative Necromancy sets the rate of Necromancy instead of restraining it - thanks to Archer30;
- Soul Prism now still provides 20% bonus to Necromancy (instead of 10%) - thanks to Archer30;
- Fixed the text of Necromancy Amplifier (it provides 5% bonus instead of 10%) - thanks to Archer30;
- Optimised the dialogue of Alternative Necromancy. Now it remembers the last choice of the hero. It shows the real creature to be raised by default (instead of skeletons) - thanks to Archer30;

### Version 2.96

#### ERA:
- Updated to version 3.9.11 - thanks to Berserker;
- Updated "game bug fixes extended.dll" plugin - thanks to igrik;

#### HD mod:
- Updated to version 5.5 R6 - thanks to baratorch;

#### ERA ERM Framework:
- Added initialization of i^battle_round_^ on replay - thanks to Archer30

#### Game Enhancement Mod:
- Added Flexible Cheats feature. Now all the cheat codes from RoE/AB/SoD are supported. If a cheat code is entered with other unrelated info, it would also be recognized and applied - thanks to Archer30
- Improved the fix for mage guild in rebuilt towns (after demolishing): Now high level spells would appear in guilds. Added spell research support - thanks to Archer30

#### WoG Scripts:
- New Creature Banks: Now upon the guards of Lost Bottles are defeated, the hero would be asked whether to pick the bottle up. If the bottle is picked up, the hero can read the a random msg inside, and the bottle would vanished from the map permanently - thanks to Archer30

#### ERA Scripts:
- Custom Primary Skills: Fixed possible to distribute PS when levelling up - thanks to Archer30

#### Advanced Classes Mod:
- Fixed possible to learn spells from Artifacts with GM Scholar - thanks to Archer30
- Added a fix for future TUM Full - thanks to Archer30
- Updated the graphics of Magic Want to be compatible with TUM - thanks to Archer30
- Updated localization - thanks to PerryR;

#### Advanced Difficulties Mod:
- Replaced the icon for Primary Skills with original H3 style (was WoG) - thanks to Archer30

#### TrainerX:
- Added God Mode. Alt-click on the hero's portrait to max out Army/Movement/Mana/Fly/Primary Skills/Secondary Skills/Spells/Vision of the map/Resources - thanks to Archer30
- Added Ctrl/Alt/Shift-click on the secondary skills title to manage all the secondary skills at once - thanks to Archer30
- Fixed Scrolling on Primary Skills not working correctly when the stats is over 127 - thanks to Archer30
- Now opening the hero screen from Trainer will allow to editing any data of the hero (instead of view only) - thanks to Archer30;
