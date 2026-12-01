# Per-unit `??1*Member` destructor stand-ins: the decision table

Lane squad38, branch `squad/38-member-dtors`, 10 commits
(`17113e46cc`, `db2d495ff6`, `421d6209af`, `1d3015cd29`, `87e8c44e08`,
`dfbfc63265`, `764b849c69`, `27b8f25644`, `d338b32da6`, `61d2e832b7`).
Census 2026-11-30 16:46 at `0f9e00a444`.

## Finding the work (do this first, it is fast)

```
python3 tools/link_check.py --next --limit 900 --publish /tmp/q.csv
```

`--next` ranks *blocker names* by the bytes their fix alone unlocks and
`--publish` writes one CSV row per name with the exact files it blocks. Filter
`name.startswith('??1') and kind == 'unresolved'` and the whole lane is one
screen of rows; every row is by construction the *only* blocker of its files.
The census index `build/link_census/link_index.pkl` (a pickle: `meta`,
`objects`, `strong`, `comdat`, `aliases`) answers "is this alias target
actually defined somewhere, and is its COMDAT retail-equal" in one line —
use it before picking a binder (a `wrong` COMDAT means do not bind there).

## The four shapes, in order of preference

1. **Name rowed at the same address as a body that IS defined** ->
   one `/alternatename:<standin>=<rowname>` appended after the code (appending
   near the top renumbers `$L` funclet labels and trips the funclet-pin
   check). `alias_guard` compares addresses, so this always passes when the
   symbols.csv addresses agree; `alias_unknown` means the stand-in has no row
   and this shape is refused.
   Proven: `??1BfmeSharedString` -> `?releaseBuffer@?$StringBase@D@@AAEXXZ`
   (0x00887940), `??1BfmeObjectList` -> `??1?$_List_base@PAVObject@@...@_STL@@`,
   `??1?$vector@URva000FAA30Elem@@...` -> `?j_0002a081@@YAXXZ`.
2. **No ledger row at all, because retail inlined it** -> the *declaration*
   is what pulls the name in. Replace `~T();` with `~T() {}` (trivial, in
   class) and the call disappears with the rows still matching.
   Proven: `??1Gen_t_000ef440_k4` (retail's 0x000EF440 body is the enclosing
   `_Rb_tree` dtor), `??1RubbleRiseElement` (0x0c-byte trivially
   destructible element). Check with `tools/dis_retail.py <rva> <len>`: it
   prints the *ledger's* name for the body at that address, which tells you
   whether the address is the element dtor or its container.
3. **`/alternatename` to a `?j_` ILT when the pin is a five-byte jump stub**
   (the `??1BfmeDelayedLuaEventList` case: four TUs, one line each).
4. **New symbols.csv pin** only as a last resort: any *new* pin of a
   destructor decoration at an ILT address fails `ilt_guard` (see the
   GlobalData element-dtor note). Reuse an existing row.

## What is left in the lane

`link_check --next` still lists `??1BfmeQuickMatchScreenBase`,
`??1?$_Vector_base@VGen_003A8A70@@`, `??1?$_Vector_base@VRva00762170@@`,
`??1Gen_ctor_004b02a0`, `??1BfmeBase1283`, `??1UpgradeModuleModuleData`,
`??1AIDeadState`, `??1AIFollowWaypointPathExactState`, `??1Rva000C8480Owner`,
`??1Rva000E5450Record`, `??1Node@?$SList@VTagBlockIndex@@`,
`??1Rva00C6DAA0Init`, `??1Rva00C6DB30Init`. Several have no row — try shape 2
before anything else. `??1Rva00899F00Base` is a real wall: its siblings at
0x00899380 (`??1Gen_uwm_00899380`, `??1Rva00899500HeaderedDeleting`) exist
but both COMDATs are marked `wrong`, so there is nothing honest to bind to.

## Cross-lane blocker (nobody in this lane can finish until it is fixed)

`??1BFMERetailAsciiString@@QAE@XZ` is a **strong/exclusive** 5-byte body at
0xD828 in `game/GameEngine/Source/Common/CarvedBFMERetailAsciiStringDestructor.cpp`,
while ~99 mini-TUs spell `~BFMERetailAsciiString() { releaseBuffer(); }`
inline and emit a COMDAT of the same name. Every one of those units reports
`duplicate ??1BFMERetailAsciiString@@QAE@XZ` and cannot link — for many of
them it is the *last* blocker (CastleBehavior ×2, BfmeThingBHG, SlowDeath,
AudioEventInfo, Rva0061A5F0, LanLobby, …). The carve is off-limits to this
lane; the owner should make the carved definition a COMDAT (an `inline` on the
out-of-line member) so the copies fold.
