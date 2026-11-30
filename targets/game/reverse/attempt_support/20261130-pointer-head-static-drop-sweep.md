# The pointer-head / static-drop data-row lane: a rebuilt picker and eleven walls

squad10, 2026-11-30. 78 rows landed across ten commits. This note replaces the
"regex filter was too strict" state the previous batch left: the picker below
returns the whole pool, and the walls are now measured, not guessed.

## Rebuilding the picker (the previous sweep returned 0 because of this)

Everything starts from `targets/game/reverse/dir32_addresses.csv`, not from
`functions.csv`. Three joins, all cheap:

1. Unowned names. Parse `dir32_addresses.csv` (name, va) and drop every name
   whose VA **or** whose name is already in `data_rows.csv`. Keep only
   namespace-scope globals: `^\?([A-Za-z_]\w*)(@\w+)?@@3[A-Z]` (this excludes
   function-local statics `?x@?1??f@@...` and, deliberately, everything the
   lexer cannot spell as one identifier).
2. Retail bytes. `build.read_target_bytes(va - 0x400000, 8)` (`import build`
   from `tools/`), keep the candidates whose first four bytes are
   `00000000`. That was 379 names / 328 unique VAs from 2507 unowned names.
3. Who defines it. `rg -n -w -f <ident-list> game` (one pass, not one grep per
   name -- this is where the earlier filter went wrong: `-f` with `-w` works,
   but the list must be the *identifier* column, not the address column).
   Classify each hit line: `extern` (declaration), `static` (internal
   linkage), or a definition (`ident` followed by `=`, `;` or `[` and a type
   token before it). Split into the two productive families:
   - **already defined externally** -> only a row is missing (no source edit);
   - **only declared `extern`, no definition anywhere** -> drop `extern` on
     that one line, scoped-build the TU, then row it.

## What landed

Ten commits, 78 rows, each verified by `add_data_match` (compiles the TU,
proves the size from the object, compares every retail byte and relocation):

- fifteen zero-filled singleton heads already defined externally
  (DamageFXStore, TerrainTypes, Version, CDManager, GameStateMap,
  HeaderTemplateManager, EstablishConnectionsMenu, listboxChatWindowLanGame
  (+ID), listboxChatWindowID, listboxGamesID, GameResultsQueue, ThePinger,
  CameraShakerSystem, OptionGroupName, g_rva00545D60);
- ten option-flag latches in `ShowOptions.cpp` (`extern` -> definition);
- five null heads their units only declared `extern`
  (g_Va012F49B0, g_bfmeRingReset, g_obj12F49F4, rva0050BA40_listboxInfo,
  g_012F4801);
- nine popup-menu state words in the `PopupJoinGameState` / `PopupReplayState`
  namespaces;
- nine Diplomacy / LAN-lobby gadget arrays (already external);
- three file-scope statics that retail links as external words
  (quickMatchMinPoints, buttonSelectMap, listboxLobbyPlayers);
- five FXParticleSystem emission-velocity source cells;
- seventy-two `g_bfmeStateNNVJ` words `?bfmeClearStateVJ` (0x004F0970) zeroes,
  which had **no declaration-side definition anywhere** -- the single largest
  homogeneous family in the pool.

## Walls, measured (do not re-derive)

1. **Diplomacy.cpp theLayout / theWindow / theAnimateWindowManager
   (0x012F3878..80).** Dropping `static` reorders the layout-vtable load ahead
   of the stores in `?ShowDiplomacy@@YAX_N@Z`: `Functions FAIL 1/94`, the store
   pair around 0x012F3878 comes out transposed. Same effect as listboxIgnore
   in WOLBuddyOverlayShutdown. They stay unowned until a body-side fix exists.
2. **ScoreKeeperReset.cpp scoringBuilding{Mask,Destroy,Create}** map to
   `?scoringBuildingMask@@3V?$BitFlags@$0HE@@@A` -- the record's *name* says
   `BitFlags<304>`, the TU spells its private view `BitFlags<116>`. A `static`
   drop cannot fix a mangled type argument; this needs a shared
   KindOfMaskType reconciliation, not a data row.
3. **The 0x012F6D00 FX block is not all zero.** Only 0x012F6D40..50 hold four
   zero bytes; 0x012F6D00..3C and 0x012F6D54..84 hold live heap pointers
   (0xFFE41509, ...) because the baseline is a *captured process image*.
   A zero initializer can never own those cells; they need the real
   pointer-valued definition with its relocation.
4. **`?parentPopupID@PopupJoinGameState@@3HA` (0x012F3F44)** is recorded as a
   plain int while our member mangles `@@3W4NameKeyType@@A`. One spelling is
   wrong; no row can own both. Same class as the buttonHideID note in
   20261201-dir32-name-ownership-recipes.md.
5. **`0x012ED600` carries twenty recorded names** -- TheMemoryPoolFactory,
   TheNameKeyGenerator, TheBfmeGenAE, nine `g_bfmeKeyGen*` aliases... Both of
   our TUs define one of them externally. Owning either is a coin flip the
   byte gate cannot see, so neither was rowed. Resolve the identity from a
   matched caller before touching it.
6. **RecorderPlaybackFile.cpp g_recorderSavedGlobalValue / Flag
   (0x012ED620/624)** are `static` *because* their body's GlobalData loads are
   scheduled ahead of the stores; its own comment says so. Dropping `static`
   is exactly the reordering lever. Leave them.
7. **`?g_bfmeState05VJ@@3HA` (0x012F4520)** is the one state word with no
   declaring unit: it needs its own owner, not the `extern` drop.
8. **Three remaining `extern`-only candidates have non-zero retail content**,
   so a zero initializer would be a lie: g_012B7860 (0x012B7860, string
   pointer table), g_rva01142408 (0x01142408, 0..7 int table),
   g_rva012B4C0C (0x012B4C0C, signed neighbour deltas).

## What is left for the next agent

- 222 names in the pool are `extern`-only. The biggest untouched family is the
  102 `extern const StaticNameKey TheKey_team*` declarations in
  `game/GameEngine/Source/Common/RTS/TeamTemplateInfoConstructor.cpp`
  (0x012A75D0.. block). Two facts measured here: the cells are **8 bytes
  apart** (so StaticNameKey is 8 bytes, not 4), and that TU's stand-in class
  has no data member and no ctor that takes the key string, so a definition
  needs the class reconciled first -- which is a header-class job, not a data
  row. Retail holds zero in all of them.
- `?g_bfmeE1014@@3PAVBfmeE1014@@A` / `?gameInfoWindowLayout@@3PAX*`
  (0x012F3A90) share one VA with three recorded spellings; pick after a
  matched caller says which one lives there.
- `?LocationHash@@` / `?DuplicateLocationHash@@` / `?SideHash@@`
  (0x012D71C8/D8/E8, 16 bytes apart, all zero) are defined in **two** TUs
  (meshmdl.cpp and meshmdl_sidehash.cpp); choose the owner the same way.
- Everything above is a data row, so none of it moves `progress.py`; the value
  is resolved `unresolved` lines and dir32 gate debt.
