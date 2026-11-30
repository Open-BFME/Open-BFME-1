# The unresolved-symbol lane: six screened leads, 2026-12-01 (squad2)

`tools/next_work.py --tier link` lists 6911 units that do not link. `link_check.py`
now answers a full per-file verdict (~85-130 s each), and the productive vein is
the **named** `unresolved <symbol>` line, not the counts. Two repairs landed this
session by fixing a *mangled-name* mismatch, not by writing a body:

- `?m_terrainTypeFieldParseTable@TerrainType@@2QBUFieldParse@@B` was emitted as
  `@@1` because the ZH header puts the member in a `protected:` section. One
  TU-local `#define protected public` in TerrainTypes.cpp (commit 57b8e27585)
  made INITerrain.cpp and Rva000C29F0Get.cpp resolve it.
- `?m_commandButtonFieldParseTable@CommandButton@@2QBUFieldParse@@B` was emitted
  as `?s_...@@1...` because the shim header keeps the pre-release `s_` spelling.
  A TU-local `#define s_commandButtonFieldParseTable
  m_commandButtonFieldParseTable` in ControlBar.cpp (commit c2b31ccb0d) both
  resolves the two consumers (Rva000B7F60Get.cpp, INICommandButton.cpp) and
  clears the dir32 0x010FA3B8 gate-debt row.

## How to reproduce the screening cheaply

```bash
python3 tools/link_check.py <unit>            # read the `unresolved` line
grep -rn '<bare member name>' game inputs/reference/shims   # find our spelling
strings <obj> | grep '<member name>'          # confirm the mangling we emit
```

Access digits: `@@0` private static, `@@1` protected, `@@2` public. A retail
`@@2` against our `@@1` is the mismatch above. `@@3` is a namespace-scope global.

## Leads screened but not landed (each has its exact next action)

| unit | unresolved | why it is not a rename | next action |
| --- | --- | --- | --- |
| Bfme/Rva001B4230Get.cpp | `?g_0109D860@@3PADA` | dir32 0x0109D860, no data row; retail bytes are a `FieldParse` table (body_guard says the name is `?TheFieldParse@?1??getFieldParse@LocomotorTemplate@@...`) | carve the table with `tools/add_data_match.py`, then the leaf links |
| Rva001D5F70Constant.cpp, GenericObjectCreationNuggetParseDebris.cpp | `?GenericObjectCreationNuggetCommonFields@@3QBUFieldParse@@B` | dir32 0x0109F320, referenced by two units, defined by none | same: data row at 0x0109F320 with the token strings and matched parse callees |
| Bfme/Rva000E3750Get.cpp | `?g_010847E0@@3QBDB` | address-named double at 0x010847E0, no data row | data row, single `BfmeK` constant |
| Rva00008DCDListCtorThunk.cpp | `?tg_004c4500@@YAXXZ` | 0x004C4500 is already matched as `??0?$list@HV?$allocator@H@_STL@@@_STL@@QAE@ABV?$allocator@H@1@@Z` in `game/gen_small/tgrid_001.cpp`; C++ cannot name a ctor to tail-jump to it | emit the STL ctor in this TU (`#include <list>`, construct a `list<int>`) so the COMDAT resolves, or move the thunk row into a TU that already does |
| BfmeConv769.cpp / BfmeConv770.cpp | `?bfmeCallDSC@@YGHPAX@Z` / `?bfmeCallDSD@@YGDPAX@Z` | ILT 0x00027471 is an 8-byte jmp to `?compareNoCase@?$StringBase@D@@QBEHABV1@@Z` (0x00490570); the consumer's `__stdcall void*(void*)` prototype does not describe that callee | re-derive the consumer body against the real StringBase callee; the pinned `bfme*` names are placeholders |
| UpgradeModuleDataCtorThunk.cpp | `_UpgradeModuleModuleDataCtor` | the retail body at 0x00049AA3 is a direct tail jump into `??0UpgradeModuleModuleData@@QAE@XZ` (matched, 0x00128D20); a ctor cannot be called as a free function | keep the row and emit the jump from a TU whose class can name the ctor call, or land the alias as its own matched thunk |

## Negative result, do not repeat

`Image_getStatus.cpp`'s `duplicate ?getStatus@Image@@QBEIXZ` comes from the local
`class Image` in `game/GameEngineDevice/Source/W3DDevice/GameClient/RadialImage006F1AC0Draw.cpp`
(line ~80, in-class inline). Turning that inline body into a declaration does
free the COMDAT, but it also un-inlines the call at its line ~87: the TU's own
matched row then fails byte comparison (`Functions: FAIL 1/3`). The duplicate
needs a fix on the *row* side (move 0x005D1C00 to the definer the link keeps),
not on the source side.

`tools/bfme2_sweep.py ranked|near` is unusable in a worktree until someone
reruns `scan`: `build/bfme2_sweep/binary.json` records a sha256 receipt over
`build.EXE`, the donor `game.dat`, *this* checkout's functions.csv and the donor
functions.csv, so a shared cache copied in from another checkout is always
"stale inputs".
