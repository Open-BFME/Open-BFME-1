# The census queue's top non-family rows are exhausted (squad22, 2026-11-30)

`python3 tools/link_check.py --next` ranks by bytes unlocked *at census
bae96e9c26*. Every non-family row I could measure this session was already
fixed, or the emission is already byte-identical to retail and the "blocker"
is an artefact of the census. Measurements, so the next agent does not
re-derive them:

| queue row | bytes | what is actually true now |
| --- | --- | --- |
| `?aiMoveToPosition@AICommandInterface` | 2,067 | Six TUs still emit the name. All six bodies are **byte-identical to retail 0x000D86C0's 219 bytes** once relocations are masked (`build.read_object_symbol_bytes` + `build.read_target_bytes`). Identical COMDATs dedupe, so there is nothing to fix. The two TUs whose source once differed already carry the `#define aiMoveToPosition(...)` declaration-hiding macro (ScriptActions.cpp, AIPlayer.cpp). |
| `?isMobile@Object` | 1,148 | Already fixed: Object.cpp:2507-2514 documents that the ZH body was removed and `ObjectIsMobileBody.cpp` owns the 118-byte retail body at 0x001C9270. |
| `?next@FootprintIterator001A1460` | 901 | No longer duplicated. Verified by reading the symbol out of every object: only `FootprintIterator001A1460.cpp` emits the 312-byte body; the Typhon/terrain and clearance TUs declare it. |
| `?g_012EF4F0@@3PAVManager012EF4F0@@A` | 613 | Already a matched data row (`data_rows.csv` 0x012EF4F0, its own note says "link queue rank 17 had the name unresolved"). |
| `?addBridge@W3DBridgeBuffer` | 721 | Already fixed: W3DBridgeBuffer.cpp:932-940 documents the second strong definition was deleted in favour of the thunk unit's 364-byte row. |
| `?setMapSelected@QuickMatchPreferences` | 663 | Single definer already (`QuickMatchPreferences_setMapSelected.cpp`, row 0x000AD070 matched, 159 B). Nothing shadows it. |
| `?rva0007E0F0@GameLODManager` | 868 | Not a placeholder to bind: the same RVA already carries the pinned row `?findStaticLODLevel@GameLODManager@@QAE?AW4StaticGameLODLevel@@XZ` (0x0007E0F0, 94 B). No source in the tree spells `rva0007E0F0` any more, so the census object that did is obsolete. |
| `??1RefHandle008958D0` | 552 | Documented wall; `near`'s one `serve` (BfmeConv1993.cpp) resolves onto it, so it is not re-entry. |

## What this means

The pass signal is not "the queue number goes down" — it is a *live* blocker
line printed for a file, i.e. `unresolved` / `duplicate` /
`comdat ... not retail's body` / `selected ... not retail's`. Those appear only
for names newer than the census. Two such lines did exist and both are now
gone (commits e9e2d0acc6 and 7ac4ea6d5f).

The reliable route to new work is therefore:

1. `./build.sh <file>` on a candidate first (directive: census staleness is
   noise for 22.8k objects), then
2. `python3 tools/link_check.py <file>` and read the blocker lines, or
3. `python3 tools/link_check.py near` for respell-shaped files, or
4. `--refresh` when the board is quiet (hours; 22.7k stale objects here).

## Two live shapes worth taking next

- `game/GameEngine/Source/GameLogic/Object/Behavior/BezierProjectileBehavior_update.cpp`
  (row 0x001F0960, 1,733 B, matched) has **five** unresolved calls and is not a
  `near` file: `?allow@Rva0025ED50RootFilter`, `?getAimPosition@WeaponTemplate`,
  `?getPlayerMask@PartitionFilter`, `?iterate@PartitionManager@@QAE?AURva0025ED50WideResult@@...`,
  `?setPosition@Object`. None of them has a pinned row, so each needs a real
  body or a stub binding; that is a whole-TU project, not a one-liner.
- The ZH-header accessor family is **not** batchable the way I hoped: a scan of
  all 2,605 objects carrying a `wrong` copy found **zero** TUs that define an
  accessor-shaped function in a local class (`build/fam_cand.json` is that
  empty shortlist). 142 of the wrong accessor names have a retail copy in
  another object (losers), 203 have none. The losers are emitted by donor
  headers, not by local views, so the fix is not "read the member directly" —
  and their harm is decided by COMDAT selection, which link_check already
  arbitrates.
