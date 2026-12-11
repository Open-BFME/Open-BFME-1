# Lane E, wave 10 — the 76 unowned dir32 rows: every reference resolves to a ledger name, and two new walls

Lane E of dispatch wave 10, model `deepseek-v4-1-flash-1017`, base `origin/master`
`c2e99e7f3a`. Queue: the 76 `body_guard_baseline.csv` lines whose detail reads
"nothing in the ledger owns 0xRVA" (the unowned half of the 169 `dir32,` rows;
lane A had the "already recorded as" half).

Read first: `20261210-laneF-wave9-dir32-datarows.md` (the data-row escape and its
three walls) and `20261211-laneF-wave9r5-dir32-adopt-owner.md` (the adopt-the-owner
recipe, the encoded-address regex traps).

**Result: 0 rows closed, 76 measured.** This note exists so the next round does not
re-derive the mapping below and does not step on the two walls.

## 1. What these rows actually are

The queue is not "a datum with no type". Re-running
`build.unrecorded_dir32_problem` over all 76 rows found **0 dead lines** and, for
every row, the same shape: the *reference* in a matched body gives its symbol an
address retail reaches **through an ILT `jmp rel32` thunk**. `base` is the thunk's
VA; the real body sits elsewhere and the ledger usually already owns it under
another name. Measured with `body_guard._text_follow` (follows up to four hops) and
`body_guard.callee_twin` (the same function the guard calls):

| retail VA | reference as the tree spells it | thunk reaches | ledger owner of that body |
| --- | --- | --- | --- |
| 0x0040C5E0 | `?ownerNotDockingOrIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | 0x002C5CA0 | `?bfmeReadyB956@@YADPAUBfmeState956@@PAX@Z` (BfmeConv956.cpp) |
| 0x0041C445 | `?isForcedIntoBusyState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | 0x002C5B70 | `?bfme5OwnerIsB@@YADPAVBfme5Owner@@@Z` (Bfme5CtxChain.cpp) |
| 0x00425C7A | `?ownerIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | 0x002C5C10 | `?bfmeAskEE@@YAEPAUBfmeThingEE@@@Z` (BfmeOneHundredNinety.cpp) |
| 0x00431C87 | `?isForcedIntoWantingState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | 0x002C5B30 | `?bfme5OwnerIsA@@YADPAVBfme5Owner@@@Z` (Bfme5CtxChain.cpp) |
| 0x0043D42E | `?ownerAvailableForSupplying@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | 0x002C5C40 | `?bfmeReadyA956@@YADPAUBfmeState956@@PAX@Z` (BfmeConv956.cpp) |
| 0x00418949 | `??1List00442C90@@QAE@XZ` | 0x000CEBD0 | `??1?$_List_base@PAVObject@@…@_STL@@QAE@XZ` (OpenContain.cpp) |
| 0x00426A8A | `??0List00442C90@@QAE@XZ` | 0x00442C90 | `?invoke@Rva00442C90ByteOutForwarder@@QAEXXZ` (LocalByteOutForwarders.cpp) |
| 0x0042254D | `??0Map0044B780@@QAE@XZ` | 0x0044B780 | `tg_0044b780` (gen_small/tgrid_002.cpp) |
| 0x00438BBD | `??1Map0044B780@@QAE@XZ` | 0x0044A980 | `??1?$_Rb_tree@…Gen_t_0044a980_p4pod…@_STL@@QAE@XZ` (gen_small/tgrid_116.cpp) |
| 0x0042AA81 | `??0Message0043DBA0@@QAE@XZ` | 0x0043DBA0 | `?dup_0043dba0@@YAXXZ` (AudioEventRTS.cpp) |
| 0x004376AA | `??1Message0043DBA0@@QAE@XZ` | 0x008881D0 | `??1?$_List_base@UICoord2D@@…@_STL@@QAE@XZ` (StringBase.cpp) |
| 0x0044454E | `??1MoveHint0043AAD0@@QAE@XZ` | 0x0043AAE0 | `?noop@Rva0043AAE0Noop@@QAEXXZ` (InGameUIBodies.cpp) |
| 0x004376D7 | `??0RadarEvent@@QAE@XZ` | 0x001075E0 | `??0Rva001075E0@@QAE@XZ` (Q1ConstantFieldConstructors.cpp) |
| 0x0043ECF7 | `??0ConditionTemplate@@QAE@XZ` | 0x00339580 | `?forward@Rva00339580Forwarder@@QAEPAV1@XZ` (ThisReturningForwarders.cpp) |
| 0x00436E7B | `??0BfmeGdElem36@@QAE@XZ` | 0x00083440 | `?get@Rva00083440Self@@QAEPAXXZ` (Rva0006TinyLeaves.cpp) |
| 0x00423B41 | `??1RadiusDecalTemplate@@QAE@XZ` | 0x001D6450 | `??1?$pair@…Gen_t_001d6450…@_STL@@QAE@XZ` (gen_small/tgrid_107.cpp) |
| 0x0041AF00 | `??1?$map@VAsciiString@@H…@_STL@@QAE@XZ` | 0x003418C0 | `??1?$_Rb_tree@…Gen_t_003418c0_p4pod…@_STL@@QAE@XZ` (gen_small/tgrid_111.cpp) |
| 0x0042BC01 | `??0?$map@VAsciiString@@H…@_STL@@QAE@XZ` | 0x00344050 | `tg_00344050` (gen_small/tgrid_002.cpp) |
| 0x0043C961 | `??1?$map@GHU?$FileIDLess…@_STL@@QAE@XZ` | 0x00667900 | `??1?$_Rb_tree@…Gen_t_00667900_p4pod…@_STL@@QAE@XZ` (gen_small/tgrid_120.cpp) |
| 0x00443649 | `??0?$map@GHU?$FileIDLess…@_STL@@QAE@XZ` | 0x00668000 | `tg_00668000` (gen_small/tgrid_002.cpp) |
| 0x0042A392 | `??_F?$vector@UGen00026F35@@…@_STL@@QAEXXZ` | 0x006A1770 | `?body@Rva006A1770Body@@QAEPAXXZ` (Rva00696FD0TinyBodies.cpp) |
| 0x0043EE50 | `??_F?$vector@W4ScienceType@@…@_STL@@QAEXXZ` | 0x0033D8A0 | `?invoke@Rva0033D8A0ByteOutForwarder@@QAEXXZ` (LocalByteOutForwarders.cpp) |
| 0x004488EC | `??_F?$list@U?$pair@VAsciiString@@W4ObjectID…@_STL@@QAEXXZ` | 0x00344B10 | `?invoke@Rva00344B10ByteOutForwarder@@QAEXXZ` (LocalByteOutForwarders.cpp) |
| 0x00448DD3 | `??1?$list@PAVDrawable@@…@_STL@@QAE@XZ` | 0x000FD1D0 | `tg_000fd1d0` (HordeContainDestructors.cpp) |
| 0x00446D44 | `??1?$queue@URva006AADB0Element…@_STL@@QAE@XZ` | 0x006A6DC0 | `??1?$deque@UGen_t_006a6dc0_p12cd…@_STL@@QAE@XZ` (gen_small/tgrid_126.cpp) |
| 0x004046F6 | `??1Rva006967A0@@QAE@XZ` | 0x00696870 | `??1PlayingAudioRef@@QAE@XZ` (MilesAudioManagerAllocatePlayingAudio.cpp) |
| 0x0041E6F0 | `??1Rva0069CEE0@@QAE@XZ` | 0x00887940 | `??1?$_Rb_tree@I…@_STL@@QAE@XZ` (StringBase.cpp) |
| 0x00423A1F | `??0Rva006ABC60@@QAE@XZ` | 0x006ACB90 | `??0InitializeAudioSlot006ACB90@@QAE@XZ` (InitializeAudioSlot006ACB90.cpp) |
| 0x00439C2A | `??0Rva001976F0@@QAE@XZ` | 0x001976D0 | `??0Rva001976D0@@QAE@XZ` (R3ScalarFieldConstructors.cpp) |
| 0x0043B2B9 | `??1Rva00478100@@QAE@XZ` | 0x000775F0 | `??1?$_Rb_tree@VAsciiString@@…@_STL@@QAE@XZ` (PeerDefs.cpp) |

## 2. The repair the table implies, and why it is not a byte-match change

`unrecorded_dir32_problem` returns `None` as soon as
`symbol_map[new_name]` exists and `callee_twin(base - 0x400000, candidates)` is
true — and `callee_twin` follows the thunk. So spelling **the ledger's own name
for the body retail's thunk reaches** closes the row with no byte change: a DIR32
operand is masked, so only the symbol name moves. Two rules from wave 9 still
apply: keep the retired decorated name verbatim in a comment in the emitting TU
(`pass-test` resolves the row's source by that spelling), and never keep the old
name as a `#define` (`duplicate_global` reads it as a definition).

That recipe is what the `0x32DD` precedent in
`SupplyTruckStateMachineConstructor.cpp:41-49` already does:

```cpp
extern void j_000032dd();                       // C++ mangles this to ?j_000032dd@@YAXXZ
StateConditionInfo((StateTransFuncPtr)j_000032dd, 5, 0)
```

The plausibly-spellable subset is: the five `SupplyTruckStateMachine` predicates
(`j_0000c5e0`, `j_0001c445`, `j_00025c7a`, `j_00031c87`, `j_0003d42e`), the four
non-STL ctors/dtors (`??0RadarEvent` → `??0Rva001075E0`, `??0ConditionTemplate` →
`?forward@Rva00339580Forwarder`, `??0BfmeGdElem36` → `?get@Rva00083440Self`,
`??1MoveHint0043AAD0` → `?noop@Rva0043AAE0Noop`), and `??0Rva001976F0` →
`??0Rva001976D0`. The other sixteen need an STL/`gen_small` spelling
(`??1?$_Rb_tree@…`, `tg_…`) that no source can name honestly.

## 3. Wall A (measured here, not in any earlier note): the repair re-resolves an `$L` funclet tie

`game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/SupplyTruckStateMachineConstructor.cpp`
holds the five predicate table entries **and** six `?dup_` rows whose identity is a
`$L` funclet position (`?dup_00C13EE8`, `…EF3`, `…EFE`, `…F09`, `…F14`, `…F1F`).
Renaming one referenced symbol renumbers that tie. With all five table entries
moved to their thunk names the scoped build fails 6/7:

```
FAIL ?dup_00C13F1F@@YAXXZ (…SupplyTruckStateMachineConstructor.cpp)
  …: $L1303 does not hold this funclet and 6 bodies in the parent's group match it
  equally ($L1317, $L1316, $L1315, $L1314, $L1313, $L1312). Byte evidence cannot
  tell them apart, so the gate will not pick one — the row needs a body it can
  name on its own.
Functions: FAIL 6/7
```

With **one** symbol renamed (`ownerIdle` only) it still fails 3/7. HEAD passes
7/7 (`DIR32 addresses: OK (16 reference(s) checked)`, `Body guard: OK (7 row(s))`),
so the tie is sensitive to the reference spelling itself, deterministically.
That is the same shape as wave 9 §4a (`vertmaterial.cpp`), now measured twice, so
treat it as a rule: **before attempting this repair, count the emitter's `?dup_`
rows**; a TU that carries any cannot take the repair at all.

`?dup_` counts for this queue's emitters:
`MilesAudioManagerConstructor.cpp` 9, `GlobalDataConstructor.cpp` 2,
`W3DShaderManager.cpp` 2, `StringBase.cpp` 1,
`Rva0003CE07PeerResponseQueueThunk.cpp` 0, `PlayerListConstructorClean.cpp` 0.

## 4. Wall B (new, and it is a trap): `??_7<Class>@@6BSnapshot@@@` rows locate to the wrong TU

The seven `??_7…@@6BSnapshot@@@` rows of this queue resolve to
`game/GameEngine/Source/Common/RTS/PlayerListConstructorClean.cpp` from
`repair_queue.locate_source`, because that file *spells the decorated names
literally* inside `__identifier("??_7…")`. It is not their emitter — it carries a
single ledger row and no `?dup_`. A `pass-test` there deletes the baseline line
while the real reference elsewhere still fails: a false green. Do not run it.

`dir32_record_guard.function_owner_problem` gives the actual standard for these,
measured on four of the seven:

```
??_7Object@@6BSnapshot@@@: no matched functions.csv row ??_7Object@@6BSnapshot@@@ at RVA 0x00C9EE44
??_7ScriptEngine@@6BSnapshot@@@: no matched functions.csv row … at RVA 0x00CE7A18
??_7Drawable@@6BSnapshot@@@: no matched functions.csv row … at RVA 0x00CF154C
??_7MilesAudioManager@@6BSnapshot@@@: no matched functions.csv row … at RVA 0x00D1C0AC
```

i.e. the secondary vtable needs its own `??_7` functions.csv row at that RVA (or a
`??_G`/`??_E` coverage repair) before the reference can resolve. Unchanged from
wave 9's "??_7 rows are blocked on `??_G`/`??_E` coverage or on a recorded second
name".

## 5. Wall C: the 57 rows with no emitter cannot be deleted by any sanctioned tool

`repair_queue.pass-test` needs the row's source; for 57 of the 76 rows
`locate_source` answers nothing, and `pass-test` then refuses with "no source
spells X; nothing left to verify" and restores the line. `add_data_match` cannot
help either: it needs a *definition* in the object, and these are references from
TU-local tables. So a data row can make the predicate answer `None` and still
leave the baseline line in place, which is not a repair this lane may claim.

## 6. Wall D: function-local statics still cannot be rowed, even with `--size`

The four StringBase rows are `static Rva008877A0Type obj` / `Rva008876E0Type obj`
locals of two inline getters (`StringBase.cpp:119-129`):

```
?obj@?1??getRva008876E0Singleton@@YAPAXXZ@4VRva008876E0Type@@A 0x01336E10
  add_data_match: no size is proven for …: … cannot be named from its TU
  (--size 28 does not override it; data_rows.symbol_size has no derived-access
   stub for the @1??… function-local form)
?obj@?1??getRva008877A0Singleton@@YAPAXXZ@$AVRva008877A0Type@@A 0x01070EC0
  add_data_match: … is not defined once in …string^base.obj
```

The two `??_B` guard rows at 0x01336E2C / 0x01336E4C fail the encoded-address test
instead (`the name encodes 0x008876E0 but retail reads 0x01336E2C`), and the only
respell that would satisfy it renames the getter for every row that depends on it.
Measured layout, for whoever revisits it: the standalone copies are 0x1C apart in
one run (0x01336E10, guard 0x01336E2C, 0x01336E30, guard 0x01336E4C) and 0x20
apart in the other (0x01070EC0, 0x01070EE0); `sizeof(Rva00887x0Type) == 0x1c`
(0x18 CRITICAL_SECTION + `bool m_flag18`).

## 7. Wall E: two rows are already contradicted on identity

- `0x004046F6` `??1Rva006967A0`: `MilesAudioManagerConstructor.cpp:173-177` records
  the measurement — the ILT order contradicts `PlayingAudioRef`, so the class keeps
  its address name (evidence `identity_evidence/006967a0-handle-ctor.md`).
  Naming `??1PlayingAudioRef` would pass the guard and over-claim the identity.
- `0x0134B0E8`-class contradictions aside, `?MasterShaderList` (0x012BAE40) and
  `?MasterFilterList` (0x012BAE60) are still exactly where wave 9 round 5 left
  them (five shader objects / five missing filter lists) and are already recorded
  `blocked`; they are in this queue but not this lane's to re-bank.

## 8. Leads for the next round

1. **A pin at the thunk is the clean way through Wall A.** `symbols.csv` may not be
   hand-edited, but the guard resolves a function through `symbol_map`, so a
   sanctioned pin of `?ownerNotDockingOrIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z`
   at RVA `0x0000C5E0` with the `route=0x002C5CA0` note AGENTS.md asks for on a
   pin "only called through" would close all five predicate rows **with no source
   change at all** — no `$L` renumber, no byte risk. That needs a pin tool, not a
   lane edit; it is the highest-value item left in this queue (5 rows, one commit).
2. The second-highest cluster is the four non-STL ctors/dtors in §2
   (`RadarEvent`, `ConditionTemplate`, `BfmeGdElem36`, `MoveHint`, plus
   `Rva001976F0`). Each needs an emitter without `?dup_` rows; `GlobalDataConstructor.cpp`
   and `MilesAudioManagerConstructor.cpp` both carry them, so check §3's counts
   first.
3. The sixteen STL rows need the `_Rb_tree`/`_List_base`/`tg_` spelling that only
   a matched instantiation row can provide. Where the ledger owner is a
   `gen_small/tgrid` row (`tg_0044b780`, `tg_00344050`, `tg_00668000`,
   `tg_000fd1d0`), the reference names a *grid*, not a function: those four are
   evidence that the placeholder ctor/dtor view of the member is wrong, not that
   the reference has a name — start from the member's real type.
4. Re-run the predicate before quoting any of this: the queue's text already drifted
   once between wave 9 rounds, and another lane is deleting the "already recorded
   as" half of the same baseline.
