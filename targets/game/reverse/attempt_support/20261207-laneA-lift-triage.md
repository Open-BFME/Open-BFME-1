# Lane A (lifts) triage — wave 2, 2026-12-07

Model `deepseek-v4-1-flash`. Read before taking a lift assignment: it records what
the donor actually contains for the five "donor TU" lifts, which families the
remaining 81 servable lifts fall into, and the two tooling deadlocks that no
amount of codegen work can pass.

Nothing here is a ledger change. No row was repointed and no body was left in
`game/`.

## 1. Queue shape (`python3 tools/lift_lane.py --limit 200 --min-size 0`)

101 lift rows, 73,588 B. 81 servable, 14 suspect extent, 6 retired by a
dead-end verdict.

Cross-referencing every servable RVA against `targets/game/reverse/re_attempts.log`
by the row's own `target_rva` field:

- **73 of 81 servable lifts already carry at least one verdict.** Median attempt
  count is 8; 18 lifts have 10+ verdicts and the largest single spend is 150 min
  (`?update@WaypointMap@@QAEXXZ` 0x00454EF0, 14 verdicts, best 0.86).
- **8 servable lifts have no verdict at all**, and all 8 are `asm_only`
  MMX/SSE kernels: `Rva009C72C0BinkSse` (95 B), `Rva009C7200BinkSse` (188 B),
  `Rva009C7140BinkSse` (192 B), `bfmeExpand3to5Mmx` (202 B),
  `bfmeExpand4to5Mmx` (232 B), `bfmeInterpRowsMmx` (288 B),
  `bfmeInterpRows2Mmx` (293 B), `bfmeInterpRows5Mmx` (358 B).

`tools/progress.py:asm_only_bodies` deliberately classifies a function whose
whole body is mnemonic `__asm` as a lift ("a hand disassembly the compiler
merely assembles"). So these eight cannot be closed by re-spelling; they need C++
that emits the same MMX, and the one measured attempt failed on exactly that:
`?bfmeUnpack8to16Mmx@@YAXPBXPAXH@Z` 0x009C6E40 (53 B) compiled with
`/Oy-` and standard `mmintrin` low/high unsigned-byte unpack into 67 B with
stack realignment and MM1-vs-MM7 scheduling (re_log 50028).
`?rva0072EAA0@Rva006D2130Elem@@QAEXXZ` 0x0072EAA0 (35 B) is the mirror case: it
was recorded `converted` by inline assembly reproducing the frame, which is why
the row is still a lift.

Conclusion: the servable set is a hard tail, not an untouched queue.

## 2. The five "donor TU" lifts: what the donor actually holds

Checked against `inputs/reference/bfme2-rebuild` revision `910e375232`,
`src/Code/<path>`.

| target | donor body | donor size vs BFME 1 | usable? |
| --- | --- | --- | --- |
| `Weapon::reloadWithBonus` 0x001E8720 (371 B) | `Object/Weapon.cpp:1365` | same signature | **exhausted already** |
| `AIHuntState::update` 0x0017E480 (800 B) | `AI/AIStates.cpp:2637` | 828 vs 800 | **exhausted already** |
| `StructureCollapseUpdate::update` 0x002AE950 (944 B) | `Update/StructureCollapseUpdate.cpp:258` | 1011 vs 944 | structural only |
| `LineGroupClass::Render` 0x0098ED30 (4100 B) | `WW3D2/linegrp.cpp` (17 functions) | 4371 vs 4100 | **not yet donor-diffed** |
| `ActionManager::canDoSpecialPowerAtLocation` 0x000C6930 (3447 B) | `RTS/ActionManager.cpp:441` | 3521 vs 3447 | donor levers already tried |

Two of the five are not usable at all:

- `InGameUI::createReplayControl` 0x00440B40 (1091 B): donor body is 40 B. The
  BFME 1 body at that RVA is `?init@InGameUI@@UAEXXZ` (SubsystemInterface slot 1,
  vtable 0x010F5B38 via ILT 0x00425027). Lift name is wrong for the extent.
- `WeaponStore::postProcessLoad` 0x0023E5F0 (1017 B): donor body is 58 B. The
  BFME 1 body is `?parseHordeContainComboHorde@@YAXPAVINI@@PAX1PBX@Z`
  (FieldParse ComboHorde 0x00CAF664 via ILT 0x0004A417). Lift name is wrong, and
  `brief.py` already flags it: the body reads 3 stack slots for a 0-argument name.

`InGameUI::createMouseoverHint` (0x004445C0, 2194 B vs donor `InGameUI.cpp:1509`
1901 B) and `InGameUI::postDraw` (0x004469F0, 3333 B vs donor `InGameUI.cpp:1653`
2854 B) both have donor bodies, but their residues are regalloc frame-slot
allocation (17 structural diffs) and they inherit the `InGameUI.cpp` landing
blocker below.

`AIPathfind.cpp` is a false lead: the donor file holds only
`Path::prependNode` and `Path::appendNode`. `Pathfinder::findPath` (0x003F2F60)
and `Pathfinder::findClosestPath` (0x003F3460) have no donor body anywhere in
the tree.

## 3. Blocker families across the remaining 73

1. **regalloc / frame-slot packing** (largest group). Residues of 6–61 bytes in
   400–1000 B bodies, with the exact window named in the log. The 6-byte group
   (`0x0049FC90` 818 B `+0x179`; `0x000F1430` 415 B `+0xE8`) has ~150 and ~10
   measured variants respectively and `permute.py` runs of 653–1439 trials with
   no gain.
2. **codegen-order / x87**. `0x0098ED30` is 35 B at `+0x63A` and the log states
   the residue "tracks local-symbol count", i.e. an allocator heuristic, not a
   source spelling. `0x0027E5A0` is `fcompp` vs `fcomp st(1)`+`fstp st(0)`
   (24 spellings inert). `0x001E8720` is one 15-byte window.
3. **eh / degenerate null-action frame**. `0x0072EAA0` and the six siblings the
   2026-11 log lists (`0x003C7D20`, `0x004C6A70`, `0x004C6AA0`, `0x002C4910`,
   `0x001B9D00`, `0x00149470`, `0x004DAFA0`) all want a VC7.1 registration frame
   whose unwind action is NULL; every destructible-local spelling emits the
   state store, and the optimiser deletes the frame whenever it deletes the dtor
   call.
4. **identity: the row name is not the body's identity.** These cannot land as
   named and the rename belongs to the naming lane, not to a lift seat:
   `??1ReplenishUnitsBehavior` 0x00204B50 is `ReplenishUnitsBehavior::update`;
   `??1AnimalAIUpdate` 0x0027E5A0 is `AIUpdateInterface::update` (ilt_oracle
   CONFIRMED, lift CONTRADICTED); `??1WeaponSetSpecialAbilityUpdate` 0x002A9850
   is `SpecialAbilityUpdate::triggerAbilityEffect`; `?dispatchEvents@
   BFMENetworkBackend` 0x0065CA50 / `?Thread_Function@PSThreadClass` is
   contradicted under both decorations; `?canDoSpecialPowerAtLocation` needs the
   `PBV`/`PBUCoord3D` mangling settled (private class-key body).
5. **MMX/SSE**: section 1.

## 4. Two tooling deadlocks (codegen cannot pass these)

- `??4?$vector@VAsciiString@@...@_STL@@QAEAAV01@ABV01@@Z` 0x000DE2C0 (212 B) is
  byte-exact from `Rva000DE460RecordAssignment.cpp`; it fails only on callee
  identity. `pin_consistency` refuses the second `?_M_clear` candidate:
  retail has two instruction-identical clears, `0x000630B0` (element dtor
  `??1BFMERetailAsciiString`, i.e. AsciiString) and `0x007578F0` (element dtor
  `??1BfmeHandleCX`), and the ledger spells both with `Gen_t_*_p4cd`
  placeholders. Separating the two names is a `symbols.csv` decision.
  Full detail: `000de2c0-vector-asciistring-assign-callees.md`.
- `?rva0077AB30@W3DModelDraw@@QAEXXZ` 0x0077AB30 (475 B) re-probes EXACT, and is
  refused because `symbols.csv` pins `stopClientParticleSystems` to it while the
  only caller is `~W3DModelDraw` (0x0077B090), itself still a MASM lift. The
  destructor is blocked on layout: BFME members `+0x8C..+0x208` have no
  witnessed types (`name_oracle` unwitnessed, `bfme_layout.py` stops at `+0x65`)
  and a corrected `W3DModelDraw` header is a full gate. Landing the destructor
  would break this deadlock; the destructor cannot land first.

`?Rva00249820@HordeGarrisonContain@@UAEXPBVDamageInfo@@@Z` 0x00249820 (409 B) is
the one live link wart in the lane: its naked file
`HordeGarrisonContainDestructorThunk.cpp` emits the stale object symbol
`??1HordeGarrisonContain`, which duplicates the real implicit destructor
0x0021A2B0 in `HordeGarrisonContainDeletingDestructor.cpp`; both files are
blocked only by that duplicate. The 409 B body is effectively unattempted (one
5-minute draft: 444 B, 337 non-reloc diffs, shape 0.604) and is a
`list`-copy + two-list traversal over `this+0x10` with callees
`_M_allocate(0xC)`/`_M_deallocate(0xC)` and four `?j_` thunks
(`0x0001FED3`, `0x000385F5`, `0x00049382`, `0x00014506`). Converting it is the
cheapest route to two extra matched rows.

## 5. What this pass measured

`?updateGenericScripts@Team@@QAEXXZ` 0x000F1430, true extent 415 B (ledger
412 B). Bank re-probes 414 B / 135 non-reloc diffs / shape 0.969 / 5 structural,
first structural at retail +0xE8. Read the window: retail computes the row-name
address as `(0x18C - this) + (this + 0x64) + m_slot04`, i.e. the member offset
0x1F0 materialised through a this-relative decomposition, in the order
`mem-delta`, `+ebp`, `+proto`. Two spellings measured this pass and both are
inert or worse:

- `const AsciiString &nm = proto->name(i); msg.concat(nm);` — byte-identical to
  the bank (135 diffs).
- hoisting `AsciiString *names = proto->slot_1f0` above the loop — 425 B,
  285 diffs, 11 structural (regression).

`?Render@LineGroupClass@@QAEXAAVRenderInfoClass@@@Z` 0x0098ED30, 4100 B. The
2026-11 logs describe the +0x63A residue as two reversed `fld`s; the window is
actually `fxch st(1)` / `fmul [ebp-0xE4]` / `fld [ebp-0xE0]` / `fmul st(2)` /
`faddp st(1)` / `fxch st(2)` / `fmul [ebp-0xE8]` / `faddp st(2)` / `fxch st(1)` /
`fadd [ebp-0xDC]` / `fstp [eax-4]`, i.e. a 4-component dot product whose stack
rotation the allocator picks. `linegrp.cpp` in the donor carries the whole class
(17 functions) including this Render at 4371 B, so a donor diff of the row-2
expression is still the one untried lever here.
