# Lane F, wave 10 round 4 — the 125 dir32 rows: 0 closable, and the four tool thresholds that decide them

Lane F of dispatch wave 10 round 4, model `deepseek-v4-1-flash-1017`, base
`origin/master` `54c8e1a93b`. Queue: the remaining `dir32,` lines of
`targets/game/reverse/body_guard_baseline.csv` — 125 at the start of this round,
125 after it. Lane E's map (`20261211-laneE-wave10-dir32-unowned.md`) plus lane
F round 5's adopt-the-owner recipe (`20261211-laneF-wave9r5-dir32-adopt-owner.md`)
are the inputs; this note records what is *left* after both, measured with the
tools' own words, so the next round does not re-derive it.

**Result: 0 rows closed.** This is not a report of a failed attempt on twenty
rows: it is the measurement that the remaining queue has no close that any
sanctioned tool will accept. Section 1 says which repair is still possible for
which row; sections 2-5 say, with the tool's refusal text, why the four repairs
the lane file proposes are refused; section 6 is the emitter inventory that
bounds the whole queue.

**Phase 1 is already three-fifths landed.** `47f8f81e5c` pinned
`?ownerIdle` (0x00425C7A), `?isForcedIntoWantingState` (0x00431C87) and
`?ownerAvailableForSupplying` (0x0043D42E) at their ILT thunks. The two that
remain are walled below (§2, §3).

## 1. What is left, by shape, and which repair each shape admits

`build.unrecorded_dir32_problem` over all 125 rows at this base still finds **0
dead lines** (the one it reported live during this round was this agent's own
uncommitted probe pin). Classification:

| shape | rows | the only repair that can land |
| --- | --- | --- |
| primary vtable `??_7C@@6B@` | 27 | our source must emit the class's own vptr store; 26 fail on the `??_G` rule (§4), 3 of the 27 are misrecorded and cannot be re-recorded (§5) |
| secondary vtable `??_7C@@6B<Base>@@@` | 36 | none: `VTABLE_RE` cannot match the name, so the vtable branch of the predicate is unreachable (§4) |
| function-local static (`@?1??`, `??_B`, `?$S`) | 11 | none: the name is a TU counter, not a spelling |
| "the name encodes 0x…" | 5 | the name must be *in* `symbol_map` or `dir32_addresses`; every pin is refused (§2) |
| funclet (`??_F`, `??_9`) | 3 | none: pinning lands inside another body (§3) |
| everything else | 43 | per row; 40 of the 125 have an emitter at all (§6) |

`repair_queue.locate_source` answers a source for **40 of 125** rows. A row with
no emitter cannot be closed by any tool this lane may run: `pass-test` needs the
source to delete the line (`no source spells <name>; nothing left to verify`,
restores the line), and there is no other writer of
`body_guard_baseline.csv` (`body_guard.py` offers only `--shadow` and
`--assert-shrink-only`; no prune). So 85 of the 125 rows are out of reach before
any question of identity arises.

## 2. Threshold A: `pin_consistency --delta` admits a shared-body pin only below p_false 1e-3

The natural repair for a reference whose operand is an ILT thunk is a pin of the
referenced name at the thunk, which is what closed lane F's three phase-1 rows.
`--delta` refuses it unless the name is proven to displace the placeholder that
currently names the body. Measured for `?isForcedIntoBusyState
@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` at `0x0001C445`
(body `0x002C5B70`, whose only other name is the `?bfme5OwnerIsB` stand-in):

```
Pin delta: WARNING alias-row ?bfme5OwnerIsB@@YADPAVBfme5Owner@@@Z 0x002C5B70: ...
Pin delta: FAIL
  [pin-on-other-identity] ?isForcedIntoBusyState@... 0x0001C445
  only alias spellings name body 0x002C5B70; a real name displaces them only when
  retail's ILT CONFIRMS it there with p_false < 0.001 (here CONFIRMED, p_false
  1.04e-03) or with a verified Identity-Override ...
```

`ilt_oracle check` CONFIRMS that name at that slot and the row's predicate then
answers `None`, so the *only* thing between this row and a close is 4% over the
bound. The bound is deliberate and this lane does not move it.

## 3. Threshold B: `route=` and `Identity-Override:` are both unavailable here

Both are documented escapes and both are machine-checked, so neither applies:

- **`route=`** (`pin_consistency.route_verdict`, the `E9` arm) requires
  `name in scanner.identities.get(body)`, i.e. the thunk's *target* must already
  carry a matched, identity-naming row for the same name. For the SupplyTruck
  predicates the target is `?bfmeReadyB956` / `?bfme5OwnerIsB` / `?bfmeAskEE` /
  `?bfme5OwnerIsA` / `?bfmeReadyA956`, so the note would be refused with
  `0x0040C5E0 jumps to 0x002C5CA0, which the ledger names ?bfmeReadyB956…, not
  ?ownerNotDockingOrIdle…`. Lane E's lead 1 ("pin at the thunk with a `route=`
  note") is therefore dead for all five rows, not just the two remaining ones.
- **`Identity-Override:`** (`pin_consistency.verify_override`) requires the
  cited caller's retail bytes to hold an **E8/E9 to the address** and its object
  a **REL32** naming the symbol at that site. A condition-table entry is a DIR32
  and no call site exists, so no override can be written for a table row.

Also measured: a **funclet** cannot be pinned at all. `??_F?$list@U?$pair@
VAsciiString@@W4ObjectID@@@_STL@@…@_STL@@QAEXXZ` (0x004488EC) is the only
function name in the queue that `ilt_oracle` CONFIRMS exactly, and `--delta`
refuses the pin:

```
[pin-inside-body] ??_F?$list@U?$pair@VAsciiString@@W4ObjectID@@@…
  walk 0x004488EC lands +0x3C inside ?copy@Rva004488B0FourBlockRecord@@QAEX…
  (0x004488B0, 104 bytes)
```

## 4. Threshold C: the vtable rows split into one unreachable half and one blocked half

`??_7` names are judged by `dir32_record_guard.function_owner_problem`, but the
predicate only reaches that branch for a name `VTABLE_RE = ^\?\?_7(.+)@@6B@$`
matches **and** that is absent from `symbol_map`.

- **36 secondary rows cannot ever be judged.** `??_7Object@@6BSnapshot@@@`,
  `??_7ProneUpdate@@6BObjectModule@@@`, `??_7ActiveBody@@6BBodyModuleInterface@@@`
  and their kindred do not match `VTABLE_RE` (the name continues past `@@6B`), so
  `function_owner_problem` falls into its *function* branch and answers
  `no matched functions.csv row ??_7Object@@6BSnapshot@@@ at RVA 0x0089EE44`.
  No `??_7` row exists anywhere in `functions.csv` (0 of 92,000+ rows), so that
  branch can never succeed. The only other path is a `dir32_addresses.csv` entry,
  and `dir32_record record` only adds what the full gate *proposes*, which
  requires the predicate to pass first — circular.
- **26 of the 27 primary rows fail on one rule**: `no matched, non-generated
  ??_G/??_E deleting destructor row of <C> proves its vtable` (25 of them) or
  `retail's table at 0x… does not reach a matched deleting destructor of <C>`
  (`PorcupineFormationBodyModule`, `AttributeModifierAuraUpdate`). The per-class
  list is §7. Writing each class's scalar-deleting destructor as real C++ *does*
  unlock its vtable row in the predicate — but the baseline line still cannot be
  deleted, because the vtable reference is a compiler-emitted vptr store with no
  source spelling (`pass-test` → `locate_by_identifier` refuses, more than one
  unit spells the class). So a `??_G` recovery is progress on the *row*, not a
  closed *line*, until a full gate rewrites the baseline.

There is a second, harder reason a `??_7` row cannot be spelled from source: C++
cannot name a vtable symbol. Where our source stores a foreign vtable it uses a
stand-in (`extern "C" void *bfmeVft1030B[]` in
`BfmeConv1030.cpp`/`BfmeConv1843.cpp` for 0x0112EB34, `_bfmeVftAIHarvestMachine`
for 0x01096650, `_bfmeVftTH` for 0x0109DEF0). Those references can only become
`??_7…` names if the TU declares the real class and stores its own vptr.

## 5. Threshold D: the three primary rows that DO satisfy the rule cannot be re-recorded

`function_owner_problem` answers `None` for exactly three rows —
`??_7TurretStateMachine@@6B@` 0x0109B828, `??_7Rva0078CFB0SentenceHolder@@6B@`
0x01126DA0, `??_7_Locale_impl@_STL@@6B@` 0x0112EB34 — and all three are
`already recorded as` a different name, so the close is
`dir32_record.py retire OLD --for NEW`. `retire_problem` refuses each because the
retired placeholder is still spelled in `game/`:

```
??_7Rva0018C2D0TailDtor@@6B@ --for ??_7TurretStateMachine@@6B@
  refused: … still appears in game/GameEngine/Source/Common/VptrTailJumpDestructors.cpp
_bfmeVft1030B --for ??_7_Locale_impl@_STL@@6B@
  refused: … still appears in game/GameEngine/Source/Common/BfmeConv1030.cpp,
           game/GameEngine/Source/Common/BfmeConv1843.cpp
??_7Gen0078D1C0@@6B@ --for ??_7Rva0078CFB0SentenceHolder@@6B@
  refused: … still appears in Q4NewNiladicFactories.cpp, Gen0078D1C0Ctor.cpp,
           Rva0078D270GameWindowHostDtor.cpp (+1 more)
```

Each refusal is a rename the lane may not make by hand: the retired spelling's
class carries its own matched rows (`??1Rva0018C2D0TailDtor`,
`??0Gen0078D1C0` at 0x0078D1C0, `??1Rva0078CFB0SentenceHolder` at 0x0078CFB0),
so renaming it renames those symbols too and needs `add_match --replace-existing`
on each — with the new names competing with rows that already exist elsewhere.
That is a maintainer ruling, not a spelling.

## 6. The emitter inventory (40 of 125 rows)

```
0x004046F6 MilesAudioManagerConstructor.cpp        0x01089644 S2DualVptrDerivedCtors.cpp
0x0040C5E0 SupplyTruckStateMachineConstructor.cpp  0x01095704 AIFindClosestRepulsor.cpp
0x004128FA GlobalDataConstructor.cpp               0x01096650 AIHarvestMachine.cpp
0x0041C445 SupplyTruckStateMachineConstructor.cpp  0x0109EE44 PlayerListConstructorClean.cpp
0x0041E6F0 MilesAudioManagerConstructor.cpp        0x010E7A18 PlayerListConstructorClean.cpp
0x0042A8E2 GameLogicConstructor.cpp                0x010EA21C Bfme5VectorMemberDtors.cpp
0x00436E7B GlobalDataConstructor.cpp               0x010EA230 Bfme5VectorMemberDtors.cpp
0x00951DB0 gen_asm/d_004844f0.asm                  0x010EDBC8 PlayerListConstructorClean.cpp
0x01070EC0 Libraries/Source/string/StringBase.cpp  0x010F0AE0 BfmeConv1134.cpp
0x01070EE0 Libraries/Source/string/StringBase.cpp  0x010F154C PlayerListConstructorClean.cpp
0x0107388B WWLib/string_base.h                     0x010F37DC PlayerListConstructorClean.cpp
0x010860C4 BuildAssistant_moveObjectsForConstruction.cpp
0x010F5B24 PlayerListConstructorClean.cpp          0x012F0770 Rva012F0770Global.cpp
0x01111F04 Q4NewInlineCtorAdjusted.cpp             0x012F0898 WeaponEvacuate00251530.cpp
0x01111F18 Q4NewInlineCtorAdjusted.cpp             0x01336E10 StringBase.cpp
0x01111F1C Q4NewInlineCtorAdjusted.cpp             0x01336E2C StringBase.cpp
0x0111C0AC PlayerListConstructorClean.cpp          0x01336E30 StringBase.cpp
0x0111EDD0 Gen006EF850Constructor.cpp              0x01336E4C StringBase.cpp
0x01126D84 Rva0078CFB0SentenceHolder.cpp           0x013436B8 gen_asm/d_009148c0.asm
0x01126DA0 Rva0078CFB0SentenceHolder.cpp           0x0134B0E8 Libraries/Source/WWVegas/WW3D2/dxwrapper.cpp
0x012BAE60 W3DShaderManager.cpp
```

Two of those 40 are `gen_asm` dumps (never editable), four are `StringBase.cpp`
(the string family has one owner and `--size` cannot name a function-local
static), one is a header (`string_base.h`). That leaves 33 rows whose emitting
TU is a file this lane may edit, and §2-§5 covers each shape among them.

## 7. Per-class `??_G` coverage debt (the 26 unrunnable primary rows)

`no matched, non-generated ??_G/??_E deleting destructor row of C`: NameKeyGenerator,
Rva000CBA50, Rva000CBAF0, Rva000FC2E0Filter, RunOffMapBehaviorModuleData,
PartitionFilterRepulsor, Rva001812B0AIHordeMachine, Locomotor,
?$BezierProjectileBehaviorSecondaryBase@$01, GateOpenAndCloseBehaviorModuleData,
CrateCollideModuleData, OpenContainModuleData, GarrisonContainModuleData,
SupplyTruckStateMachine, ControlBar, LoadScreen0051BF30, ConnectionManager,
Gen006EF850, GDIFileStream, Rva00789900Init, Rva0078CFB0SentenceHolderBase,
ProjectedShadowManager. `retail's table does not reach a matched deleting
destructor of C`: PorcupineFormationBodyModule, AttributeModifierAuraUpdate.

`??_GConnectionManager@@QAEPAXI@Z` is matched (0x00681E10,
`ConnectionManagerDeletingDestructor.cpp`) and 0x0111A2B0 still answers "no
matched ??_G/??_E of ConnectionManager" — so the rule is not satisfied by a
same-class deleting dtor alone: `vtable_slot_targets` must reach it from the
table at the recorded VA. That row is the cheapest one to re-measure: either the
deleting dtor is not in slot range (the table walk stops at the next recorded
start) or the class spelling differs.

## 8. Three two-owner contradictions, each now with an exact line number

1. **`TheDX8MeshRenderer` 0x0134B0E8.** The tree defines it twice:
   `dx8renderer.cpp:74` as an object (`DX8MeshRendererClass TheDX8MeshRenderer;`,
   the row's name) and `Rva008FD2A0Inv.cpp:10` as a pointer
   (`DX8MeshRendererClass *TheDX8MeshRenderer;`, the record's name at that VA).
   ~30 TUs read it as a pointer (`->Flush()`, `if (TheDX8MeshRenderer != 0)`).
   The line that forces the wrong one is the header:
   `game/Libraries/Source/WWVegas/WW3D2/dx8renderer.h:396`
   `extern DX8MeshRendererClass TheDX8MeshRenderer;`. Retyping that one line to
   `DX8MeshRendererClass *` pays the full gate once and then closes the row —
   that is the largest single-row lever left in this queue.
2. **`?g_rva012F0770` 0x012F0770.** `Rva012F0770Global.cpp` defines the real
   `ShellGameLoadScreen g_rva012F0770` (its dynamic initializer is a matched row
   at 0x00C6B140), while `data_rows.csv:1673` gives the same VA to the 8-byte
   stand-in `?TheBfmeObject_00C6FE50@@3VGen_00C6FE50Target@@A`
   (`BfmeObject00C6FE50Data.cpp`). One address, two definitions; the row needs
   the stand-in row deleted *and* the datum re-owned, in that order.
3. **`Rva000FC2E0Filter` 0x010860C4.** `BuildAssistant_moveObjectsForConstruction.cpp:277`
   declares a PartitionFilter whose ctor is "the 32-byte body at 0x000FC2E0" and
   whose vtable is 0x010860C4, while `functions.csv:2956` gives
   0x000FC2E0 to `??0DecalMeshClass@@QAE@PAVMeshClass@@PAVDecalSystemClass@@@Z`
   (32 bytes, `DecalMeshClass_ctor.cpp`) and `dir32_addresses.csv` gives
   0x010860C4 to `??_7DecalMeshClass@@6B@`. Both reconstructions are 32 bytes at
   one address: one of them is wrong and byte evidence cannot say which.

## 9. The five phase-2 respells, each measured dead (do not retry)

The lane file's phase 2 lists the rows whose reference could name the ledger's
own symbol. Each of the plausible ones is dead for a reason a tool states:

1. **`??1BfmeGdElem36` + `??0BfmeGdElem36` 0x004128FA / 0x00436E7B
   (`GlobalDataConstructor.cpp`) → `GdElemSlot`.** The class is a stand-in for
   the 36-byte terrain-lighting slot and the record already owns the dtor's
   operand: `??1GdElemSlot@@QAE@XZ,0x004128FA`. The rename still fails, twice
   over: `??0GdElemSlot@@QAE@XZ` is CONTRADICTED where retail's ctor operand
   reaches (`ilt_oracle check … 0x36E7B` → `CONTRADICTED p_false=3.26e-04`,
   slot 44158), so renaming the class *moves* the ctor finding instead of
   closing it and leaves a new unbaselined one (`0x36E7B` is an `E9` thunk to
   `0x00083440`, i.e. a thunk target the ILT does not name `??0GdElemSlot`); and
   the TU carries 2 `?dup_` rows, which is §3's rule.
2. **`??1Rva00386070` 0x0042A8E2 (`GameLogicConstructor.cpp`) →
   `??1Rva00386080AsciiStringElement`.** The class's *constructor* is a matched
   row under the old spelling (`??0Rva00386070@@QAE@XZ` 0x00386070), and the
   array construction calls it: renaming the class renames that call to
   `??0Rva00386080AsciiStringElement`, which no ledger row carries, so the byte
   gate emits a zero displacement (`unresolved call`) and the TU fails. The two
   ledger names disagree with each other as well — the ctor places the class at
   0x00386070, the dtor's name at 0x00386080.
3. **`??0Rva001976F0` 0x00439C2A → `??0Rva001976D0`.** The body the operand's
   thunk reaches *is* `??0Rva001976D0@@QAE@XZ` (matched, 23 B,
   `R3ScalarFieldConstructors.cpp`), and the predicate would pass on that name.
   But no single emitter exists — three units spell the class
   (`R4TwoMemberDestructors.cpp:78`, `SidesListCtorThunk.cpp:125`,
   `SidesListDestructorThunk.cpp:126`), `locate_source` refuses, so `pass-test`
   cannot delete the line; and renaming the class renames the matched
   `??1Rva001976F0@@QAE@XZ` row at 0x001976F0.
4. **`??_7Gen006EF850@@6B@` 0x0111EDD0 → `??_7W3DDisplay@@6B@`.** Renaming the
   class renames the matched `??0Gen006EF850@@QAE@XZ` body and its size check;
   wave 9 §6 already recorded this and put the three W3DDisplay statics in a
   separate view instead.
5. **`??_7Rva000FC2E0Filter@@6B@` 0x010860C4 → `??_7DecalMeshClass@@6B@`.**
   Not a name dispute: two 32-byte reconstructions claim 0x000FC2E0 (§8.3).

## 10. Leads for the next round

1. **Do not re-run this lane's survey.** The 85 emitterless rows are outside what
   any tool can close; the 40 emitter rows are classified above by refusal text.
2. **The one cheap unlock is the `dx8renderer.h:396` retype** (§8.1): one header
   line, one full gate, then the row closes on the byte gate alone.
3. **`?isForcedIntoBusyState` is 4% from a pin** (§2). It needs the bound, not a
   lane edit. If a maintainer ever admits p_false ≤ 1.1e-3 with a recorded
   reason, that row closes with one symbols.csv row.
4. **`??_G` recovery is progress but not a close** (§4). Land such bodies through
   `add_match` when `next_work.py` serves them; the vtable line stays until a
   full gate rewrites the baseline, so do not claim a dir32 close from it.
5. **The 11 function-local statics are unreachable by name** — the number in
   `?$S198`, `?obj@?1??`, `??_B?1??` is the TU's static counter, so no source
   edit renames them (`data_rows.symbol_size` has no `@1??…` stub; `--size` does
   not override it). Only a verifier change (`--private-access`/`@1??` sizing)
   unlocks the family.
