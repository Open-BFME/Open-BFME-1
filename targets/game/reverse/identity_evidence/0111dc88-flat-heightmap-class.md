# The class behind vtable 0x0111DC88 is FlatHeightMapRenderObjClass

The rows between 0x006D1C80 and 0x006D41C3 were split between two class names.
`adjustTerrainLOD`, `ReleaseResources`, `ReAcquireResources`, `reset` and
`updateCenter` carried `FlatHeightMapRenderObjClass`; the constructor, the
destructor and the rest carried `HeightMapRenderObjClass`. They are one class.

## Established from BFME 1 retail

`python3 tools/ilt_oracle.py check NAME RVA` contradicts every
`HeightMapRenderObjClass` name below and confirms the replacement. Each check is
independent (a different decorated name in a different thunk slot).

| RVA | Old name | Confirmed name | p_false |
| --- | --- | --- | ---: |
| `0x006D1C80` | `??0HeightMapRenderObjClass@@QAE@H@Z` | `??0FlatHeightMapRenderObjClass@@QAE@_N@Z` | 1.1e-3 |
| `0x006D1D80` | `?doPartialUpdate@HeightMapRenderObjClass@@UAEX...` | `?doPartialUpdate@FlatHeightMapRenderObjClass@@UAEX...` | 2.6e-4 |
| `0x006D2280` | `?rva006D2280@HeightMapRenderObjClass@@UAEX_N@Z` | `?staticLightingChanged@FlatHeightMapRenderObjClass@@UAEX_N@Z` | 1.0e-3 |
| `0x006D2690` | `?freeMapResources@HeightMapRenderObjClass@@UAEHXZ` | `?releaseTiles@FlatHeightMapRenderObjClass@@IAEXXZ` | 9.1e-4 |
| `0x006D25C0` | `?handle@Rva006D25C0@@W7AEXXZ` | `??_EFlatHeightMapRenderObjClass@@W7AEPAXI@Z` | 7.8e-4 |
| `0x006D25D0` | (partial) | `??_EFlatHeightMapRenderObjClass@@WMM@AEPAXI@Z` | 9.1e-4 |
| `0x006D33B0` | `??1HeightMapRenderObjClass@@UAE@XZ` | `??1FlatHeightMapRenderObjClass@@UAE@XZ` | 7.8e-4 |
| `0x006D3450` | `??_GHeightMapRenderObjClass@@UAEPAXI@Z` | `??_GFlatHeightMapRenderObjClass@@UAEPAXI@Z` | 2.6e-3 |
| `0x006D3480` | `?rva006D3480@HeightMapRenderObjClass@@QAEX...` | `?Render@FlatHeightMapRenderObjClass@@UAEX...` | 2.0e-4 |

The class name was not picked to fit one slot. About 610,000 candidates (every
capitalised identifier in the Zero Hour tree, `game/` and the retail image, plus
affix variants) were scored against the destructor, deleting destructor,
`doPartialUpdate` and both adjustor slots together. `FlatHeightMapRenderObjClass`
fits all of them; no other candidate fits more than two addresses.

The bodies agree with the names:

- The constructor and destructor write one global, 0x012F8008, and the
  constructor reads a one-byte argument (`mov al,[esp+..]`), hence `bool`.
- 0x006D2690 deletes the 0xC4-byte tile array at +0x30D8 and clears the three
  counts after it. The destructor calls it first.
- The two adjustor thunks subtract 8 and 0xCC, the offsets of two of the vtables
  the constructor installs, and jump to 0x006D3450 through ILT 0x0004822F.

## Carried from Zero Hour

`GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/FlatHeightMap.h`
declares `releaseTiles` (protected), `doPartialUpdate`, `staticLightingChanged`,
`Render` and the `m_tiles`/`m_numTiles`/`m_tilesWidth`/`m_tilesHeight` block, and
its destructor is `releaseTiles(); TheFlatHeightMap = NULL;`. That names the
global at 0x012F8008.

## Inferred

- The constructor parameter keeps the older working name `useDepthFade`; only
  its type is evidenced.

## Boundary of 0x006D25D0

Retail holds `81 E9 CC 00 00 00 E9 54 5C 97 FF`, then `0xCC` padding to
0x006D25E0. The former row `?j_006d25d6@@YAXXZ` covered only the jump at +6.

## What landed and what did not

Landed: `doPartialUpdate` and the two adjustor thunks. The compiler emits both
thunks from the class in `FlatHeightMap.cpp` once `Snapshot` has its virtual
destructor (`inputs/reference/shims/snapshotinline`), which gives the +0xCC
table its first slot.

Confirmed but still under the old name in `functions.csv`:

- `0x006D3450`: a `??_GFlatHeightMapRenderObjClass` row was tried and matches
  30/30 bytes. `pin_consistency.py --delta` then refuses the
  `??_EFlatHeightMapRenderObjClass@@UAEPAXI@Z` pin both thunks need, because the
  body already carries the `??_G` spelling; `abi-view=` is refused too, since no
  `call` reaches the body. The weak-alias pin was kept, as for `GameClient`.
- `0x006D1C80`, `0x006D33B0`: bytes match under the new class, but
  `dir32_addresses.csv` records the vtables and 0x012F8008 under the old names.
- `0x006D2690`: `releaseTiles` matches; the destructor unit still calls it as
  `freeMapResources`, so it has to move together with the destructor.
- `0x006D2280`, `0x006D3480`: not tried.

## Checking 0x006D33B0 with the oracle

Pass the VA: `ilt_oracle.py check NAME 0xAD33B0`. Given `0x6D33B0`, the command
line takes the value for a VA, because 0x002D33B0 is also a thunk target, and
prints CONTRADICTED for the wrong function.
