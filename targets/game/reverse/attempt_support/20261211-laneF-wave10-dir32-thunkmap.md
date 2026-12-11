# Lane F, wave 10 — the dir32 ILT-thunk map is right, and none of its rows can be closed by a sanctioned tool

Lane F of dispatch wave 10, model `deepseek-v4-1-flash-1017`, base `origin/master`
`c685f6c5ea`. Queue: lane E's 30-row "VA -> ILT thunk -> ledger owner" map
(`20261211-laneE-wave10-dir32-unowned.md`), plus the four grid-owned rows.

**Result: 0 rows closed, 13 rows re-measured, one new lead (`0x012B5AB0`).** The map
is correct — every thunk in it reaches the body lane E names, re-checked here with
`body_guard._text_follow` — but for all thirteen rows in this lane's phases the
repair the map implies is refused by a tool or impossible in source. The two
refusals are below, with the tools' own words.

## 1. Phase 1, the five SupplyTruck predicates: the pin is refused, the respell breaks a `$L` tie

The five rows (`0x0040C5E0`, `0x0041C445`, `0x00425C7A`, `0x00431C87`, `0x0043D42E`)
are real ILT stubs and each of the five thunk addresses is already a matched gen-thunk
row (`?j_0000c5e0@@YAXXZ` .. `?j_0003d42e@@YAXXZ`, `target=` exactly lane E's bodies).

**Route pin, refused.** Pinning the predicate at the thunk is what lane E proposed.
`symbols.csv` gained
`?ownerNotDockingOrIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z,0x0000C5E0,route=0x002C5CA0`
and the sanctioned checker refuses it twice:

```
$ python3 tools/pin_consistency.py --check
Route pins: FAIL 1 inadmissible route= row(s) in targets/game/reverse/symbols.csv
    ?ownerNotDockingOrIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z 0x0000C5E0 (route=0x002C5CA0)
        0x0000C5E0 jumps to 0x002C5CA0, which the ledger names ?bfmeReadyB956@@YADPAUBfmeState956@@PAX@Z
        -- not ?ownerNotDockingOrIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z
$ python3 tools/pin_consistency.py --delta HEAD --new worktree
Pin delta: FAIL 1 pin(s)/row(s) name a body that already carries a different identity ...
```

`--symbol` reports `verdict: consistent` (the address is fine); what fails is the
route rule itself: a `route=` row is accepted only when the name it routes to is the
body's identity, and here the body's identity is the BfmeConv/`Bfme5Owner` stand-in.
The pin was removed, not forced. `?ownerIdle`'s four siblings fail for the same reason
(`0x2C5C10 -> ?bfmeAskEE@@YAEPAUBfmeThingEE@@@Z`, `0x2C5B70/0x2C5B30 -> ?bfme5OwnerIsB/
?bfme5OwnerIsA`, `0x2C5C40 -> ?bfmeReadyA956`). This is the same wall row 60567 of
`re_attempts.log` already records for `0x0040C5E0` ("record/pin/route all refused by
the same callee_twin rule").

**Spelling the owner instead, measured here, FAIL 6/7.** Replacing the five table
entries with `(StateTransFuncPtr)&__identifier("<owner name>")` (the `/alternatename`-
free form `luaB_debug.cpp` and `Win32Mouse_setCursor.cpp` use) compiles, and the byte
gate then fails on the TU's funclet tie exactly as lane E said:

```
FAIL ?dup_00C13F1F@@YAXXZ (...SupplyTruckStateMachineConstructor.cpp)
  $L1303 does not hold this funclet and 6 bodies in the parent's group match it equally
  ($L1317, $L1316, $L1315, $L1314, $L1313, $L1312). Byte evidence cannot tell them
  apart, so the gate will not pick one — the row needs a body it can name on its own.
Functions: FAIL 6/7
```

HEAD passes 7/7 (`DIR32 addresses: OK (16 reference(s) checked)`,
`Body guard: OK (7 row(s))`). So Wall A is not a lane-E artefact: any change to these
five reference spellings renumbers `?dup_00C13EE8…F1F`, and `eh_state_pins --fix`
cannot pick between six masked-equal candidates. The row is refused from both sides.

## 2. Phase 2, the nine placeholder ctors/dtors: no source can spell the owner

Lane E's second repair ("spell the ledger's own name, keep the retired name in a
comment") needs a **source-written reference**. None of these nine is source-written:

| row | reference writer | emitter | `?dup_` rows |
| --- | --- | --- | --- |
| 0x0044454E `??1MoveHint0043AAD0` | `MoveHint0043AAD0 m_moveHint[25]` array cleanup | InGameUIConstructor.cpp | 0 |
| 0x004376D7 `??0RadarEvent` | `RadarEvent` array/constructor table | W3DRadar*/RadarConstructor.cpp | - |
| 0x0043ECF7 `??0ConditionTemplate` | member object, ScriptEngine conditions | ScriptEngine TUs | - |
| 0x00436E7B `??0BfmeGdElem36` | `GlobalData` member | GlobalDataConstructor.cpp | **2** |
| 0x00439C2A `??0Rva001976F0` | `Rva001976F0 m_auxiliary[32]` array ctor | SidesListCtorThunk.cpp | 0 |
| 0x0042AA81 `??0Message0043DBA0` | array ctor, InGameUI cleanup table | InGameUIConstructor.cpp | 0 |
| 0x0042254D `??0Map0044B780` | same | InGameUIConstructor.cpp | 0 |
| 0x00426A8A `??0List00442C90` | same | InGameUIConstructor.cpp | 0 |
| 0x00423B41 `??1RadiusDecalTemplate` | same | InGameUIConstructor.cpp | 0 |

The compiler emits the array's ctor/dtor reference from the element type's own
mangled name, so the emitter can only change the *class name*, and the ledger owners
are all address-derived placeholders (`?noop@Rva0043AAE0Noop`, `?forward@
Rva00339580Forwarder`, `??0Rva001075E0`, `?invoke@Rva00442C90ByteOutForwarder`,
`?get@Rva00083440Self`, two `tg_` grids). Consequences measured:

- Renaming the class to the owner's placeholder reads as a `name_regression` of a
  descriptive name (`RadarEvent`, `Message0043DBA0`, `Map0044B780`) — refused.
- Where both names are placeholders (`Rva001976F0 -> Rva001976D0`) a single C++ class
  cannot carry both spellings: its ctor would become the owner's name and its dtor
  `??1Rva001976D0@@QAE@XZ`, which is **not** in the ledger, so the rename trades one
  baseline line for a new one. The dtor the tree emits today
  (`??1Rva001976F0`, 0x001976F0) *is* matched, so the class name is load-bearing for it.
- `/alternatename` does not help: the previous row in `GameLogicDestructorThunk.cpp`
  (line 589) aliases a dtor to the matched body, but the object still *names* the
  retired symbol at the DIR32 site, which is exactly what the guard reads.

So the nine need a real identity for each placeholder body first (a naming/identity
lane), not a dir32 repair. That is a different queue.

## 3. Phase 3, the four grid-owned rows

`tg_0044b780`, `tg_00344050`, `tg_00668000`, `tg_000fd1d0` are the bodies the thunks
reach; a `tg_` row is a gen_small grid, not a function identity, so the reference
cannot resolve by name until the grid body becomes a real matched row. Two of the four
(`??0Map0044B780`, `??1Map0044B780`) are emitted out of `InGameUIConstructor.cpp`'s
`Map0044B780 storage[3]` array, i.e. they need `std::map`/`std::list` instantiations at
the grid addresses (STLport source, header-heavy) — the member-type repair lane E
suggested ends in a header edit, which this lane may not take. Banked.

## 4. New lead this round: `0x012B5AB0` `?gameWindowFieldList@@3PAUGameWindowParse@@A`

The one row where the map produced something actionable. Two measured facts:

1. **The table has external linkage in retail**, and ours does not. A file-scope
   `static GameWindowParse gameWindowFieldList[]` is emitted under the *undecorated*
   name `_gameWindowFieldList` (proved with a two-line probe compile: `static` array of
   a POD struct -> `_gameWindowFieldList`), while retail's reference names
   `?gameWindowFieldList@@3PAUGameWindowParse@@A`. Dropping `static` makes the object
   define the decorated name (verified in `build/match/...game^window^manager^script.obj`).
2. **Retail's table has 47 entries + terminator (0x180 B); ours had 46.** The single
   missing entry is index 4, between `SYSTEMCALLBACK` and `INPUTCALLBACK`:

```
index 4: token "WINCLASS" (VA 0x010F918C) -> fn VA 0x008867A0 = RVA 0x004867A0
         = ?Rva004867A0@@YA_NPADPAVWinInstanceData@@0PAX@Z  (matched,
           game/GameEngine/Source/GameClient/GUI/parseInputCallback_Thunk.cpp)
```

With both fixes the array is byte-for-byte retail's, and `add_data_match` still
refuses — this is where the row stays open:

```
add_data_match: ... does not verify: +0x4: relocation to TU-local
  ?parseName@@YA_NPADPAVWinInstanceData@@0PAX@Z cannot be placed
```

All 47 parser bodies are `static` in that TU, and a data row may not carry a
relocation to a TU-local symbol. Closing `0x012B5AB0` therefore needs the 47 parsers
made external **and** rowed (e.g. `parseName` `0x004866F0` already is), then the table
row verifies with 94 relocations on target. Both edits were reverted, not left in the
tree.

## 5. The `??_7` rows in this queue: the guard wants a row that has never existed

For the 29 vtable rows still in the `dir32,` baseline,
`dir32_record_guard.function_owner_problem` answers one of two things:

- `??_7<C>@@6B@` (primary): `no matched, non-generated ??_G/??_E deleting destructor row
  of <C> proves its vtable` — `RunOffMapBehaviorModuleData`, `CrateCollideModuleData`,
  `OpenContainModuleData`, `GarrisonContainModuleData`, `AIGuardPickUpCrateState`,
  `LoadScreen0051BF30`, `ConnectionManager`.
- secondary tables (`@@6BThing@@@`, `@@6BSnapshot@@@`, `@@6B<Iface>@@@`):
  `no matched functions.csv row <name> at RVA 0x...`.

`functions.csv` currently holds **zero** `??_7` rows (`grep -c '^??_7'` -> 0), so the
second answer has no precedent to copy: it would be the first vtable row in the
ledger, and its slots' relocations would then be held to the same DIR32 rule that put
the row in the baseline. Not attempted here.

## 6. Unowned data rows, re-checked, all previously measured walls

`___xi_a/___xi_z/___xc_a/___xc_z` (0x012A5000.., linker section delimiters, no
definition any TU owns), `?_EnableTriangleDraw@SortingRendererClass@@0_NA` (0x012D71A4)
and `?_Table@CRC@@0PAKA` (0x012D9DF0) (private statics: `data_rows.symbol_size` has no
sizing stub, wave 9 §4), `?lastActiveVertexBuffer` 0x01306F34 (linkage is
load-bearing, wave 9 §5), the four StringBase statics and the two `??_B` guards
(wave 9 §6/E), `?MasterShaderList`/`?MasterFilterList` (0x012BAE40/0x012BAE60, five
unrowed shader objects and five missing filter lists), `?g_bfmeDefaultString1284` and
`?g_default012D5298` (0x012D5298, stale emitters — no source spells them), and the 16
STL spellings (`??1?$_Rb_tree@…`, `??_F?$vector@…`, `??1?$queue@…`).

## 7. Leads, in the order they are worth taking

1. `0x012B5AB0`: make the 47 `GameWindowParse` parsers external and row them
   (`?parseName@…` 0x004866F0, `?parseStatus@…` 0x00487300, ... are already matched
   rows in `parse*_Thunk.cpp`), add the WINCLASS entry, then `add_data_match` verifies
   0x180 B with 94 relocations and the baseline line goes. That is one row and a
   genuine linkage repair (the parser unit's `extern` reference cannot link today).
2. The five SupplyTruck predicates close the moment the BfmeConv/Bfme5Owner stand-in
   bodies at `0x2C5B30/0x2C5B70/0x2C5C10/0x2C5C40/0x2C5CA0` get their real identities
   (they are 37-68-byte `bool`/pointer predicates); then the `route=` pin in §1 is
   admissible. Nothing else will move them.
3. `??_7` coverage: one `??_G`/`??_E` row of `CrateCollideModuleData`,
   `OpenContainModuleData`, `GarrisonContainModuleData`, `RunOffMapBehaviorModuleData`,
   `AIGuardPickUpCrateState`, `LoadScreen0051BF30`, `ConnectionManager` each closes its
   primary table row; the secondary tables need the first vtable row in `functions.csv`,
   which is a maintainer decision, not a lane edit.
4. Do not re-derive: the map in `20261211-laneE-wave10-dir32-unowned.md` was correct
   for all 30 rows on 2026-12-11 at `c685f6c5ea`.
