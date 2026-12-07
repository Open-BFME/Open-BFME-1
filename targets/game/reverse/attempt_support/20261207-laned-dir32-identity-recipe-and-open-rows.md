# Lane D wave 2: which dir32 identity rows close, and the recipe that closes them

Lane D (dispatch 2026-12-07, wave 2) worked the 24 `dir32` rows in
`build/dispatch100/wave2/laneD-items.txt`. This note extends
`20261206-lane4-dir32-identity-taxonomy.md` (the wave-1 shapes) with what this lane
measured, so the next agent starts from the working recipe instead of re-deriving it.

## The gate's actual rule (read this before planning a row)

`tools/build.py:verify_dir32_addresses` checks two things per reference, in this order:

1. `expected = recorded[sym] if sym in recorded else first.setdefault(sym, base)` --
   a symbol **already in `dir32_addresses.csv` needs only address agreement**. The
   `unrecorded_dir32_problem` call (whose "already recorded as X" message the baseline
   lines quote) runs **only for a symbol that is not recorded**.
2. For an unrecorded symbol: `data.get(sym) == base` (a matched `data_rows.csv` row at
   that VA) passes; a name that spells `base` or `base - 0x400000` passes; a primary
   vtable `??_7C@@6B@` passes when retail's table at that VA reaches a matched,
   non-generated `??_G`/`??_E` row of C and no other class's.

So the repair that always closes a single-name row is: **make the source spell one of
the names the record already holds at that address**. `dir32_record.py retire` is not
needed while another recorded spelling exists, and the two recorded spellings at one
address (e.g. `??_7Rva00087320@@6B@` and `??_7Rva00087370Deleting@@6B@` at 0x0107C7DC)
do *not* block each other, because neither is "unrecorded" any more.

`tools/repair_queue.py pass-test` locates the row's unit by the identifiers inside the
decorated name (`locate_by_identifier`), and refuses when more than one matched unit
spells the identifier. Practical consequence: after renaming the private view
everywhere, leave the **old identifier in a comment in the emitting unit** so the tool
builds the unit that really emits the reference. A comment in a different unit is a
false green -- do not do it.

## Closed in this lane

| row | row's private view | recorded spelling adopted |
|-----|--------------------|---------------------------|
| `dir32,0x0107C7DC,??_7MapObjectBase@@6B@` | `MapObjectBase` (MapObjectDestructor.cpp, WorldHeightMapValidateName.cpp) | `Rva00087370Deleting` |
| `dir32,0x01097144,??_7PlayerFilter0028AE90@@6B@` | `PlayerFilter0028AE90` | `Rva0016A9F0FunctorValueWrapper` |
| `dir32,0x01097144,??_7PlayerFilter002A1780@@6B@` | `PlayerFilter002A1780` | `Rva0016A9F0FunctorValueWrapper` |
| `dir32,0x01097144,??_7PlayerFilter0041E9E0@@6B@` | `PlayerFilter0041E9E0` | `Rva0016A9F0FunctorValueWrapper` |

`dir32,0x01097144,??_7PlayerFilter002A1780@@6B@`-style clusters close one row per
commit; the three 0x01097144 rows above are three private views of **one** retail
table, so they were closed separately but with one shared justification: the recorded
class is already spelled that way by
`game/GameEngine/Source/GameLogic/AI/AIAttackFireWeaponStateUpdateThunk.cpp:270` and
`game/GameEngine/Source/GameLogic/Object/Update/LargeGroupBonusUpdate_update.cpp:228`.

## Still open, with the exact reason

- `0x004128FA,??1BfmeGdElem36@@QAE@XZ` -- blocked. The element class is one class
  (donor `include/Common/GlobalData.h`, `GlobalData::TerrainLighting`, 0x24 B) and
  renaming the view to the recorded `GdElemSlot` closes all six `??1` references, but
  the three array-construct sites then read `??0GdElemSlot@@QAE@XZ` against base
  **0x00436E7B, which is the last operand byte of retail's `jmp rel32` at 0x00436E77**
  -- no matched row can own it -- and its own exemption line is keyed to the old name
  (baselines only shrink). Dropping the element constructor is refuted: 4/10 rows in
  `GlobalDataConstructor.cpp` stop byte-matching. Recorded in `re_attempts.log`.
- `0x0042A8E2,??1Rva00386070@@QAE@XZ` -- shape C. One class, two retail addresses: the
  constructor is the matched row `??0Rva00386070@@QAE@XZ` at 0x00386070
  (`Q1ConstantFieldConstructors.cpp`), the destructor is recorded as
  `??1Rva00386080AsciiStringElement@@QAE@XZ` at 0x0042A8E2. Renaming the class in
  `GameLogicConstructor.cpp` makes the ctor reference spell 0x00386080 against base
  0x00386070 (refused by the encoded-address rule); keeping the class name leaves the
  dtor reference recorded as a different class. Needs one identity for the class in
  the ledger first (naming lane or `add_match --correct-identity`).
- `0x004392AC,??1?$vector@PAVUpdateModule...` -- the recorded name is
  `??1Rva00387FB0IntVector@@QAE@XZ`, a different instantiation's placeholder; a
  template instantiation cannot adopt a private class name without changing which
  type the unit holds.
- `0x01073758,?g_vtbl_01073758@@3PAPAXA` -- five recorded names at the address
  (`??_7?$DLListClass@VSortingNodeStruct@@@@6B@`, `??_7ModuleTemplate@FXParticleSystem@@6B@`,
  `_ModuleTemplate_vtbl0`, `_bfmeVftDMD`, `_bfmeVftModuleTemplate`); adopting any one
  leaves the others, and `retire` needs an owned NEW. Adopting a `extern "C"` datum
  name (`_bfmeVftModuleTemplate`, already spelled by
  `CategoryModuleTemplate06DestructorThunk.cpp`) is the cheapest next attempt.
- `0x0107388B,?TheNullChr@...` -- shape D: the reference is emitted from
  `game/Libraries/Source/WWVegas/WWLib/string_base.h`; a header edit costs the full
  gate and is out of scope for a lane.
- `0x0107F984,??_7NameKeyGenerator@@6B@` -- the recorded name is
  `??_7Rva0008FE00Owner@@6B@`, and that row's own note
  (`Rva0008FE00Destructor.cpp`) says the semantic identity is unproven and an earlier
  `NameKeyGenerator` comparison was *false*. Adopting the recorded placeholder would
  contradict the ledger note; a real fix is a naming-lane decision.
- `0x01081238,?g_rva01081238@@3QBDB` -- 24 recorded spellings of one byte at the
  address (shape A). Only `dir32_record.py retire` can thin it, and every retire needs
  an owned NEW.
- `0x01083CFC,0x01083D34,0x010860B0,0x01095FBC` -- shape B: the recorded identity is a
  **scalar** (`?R2Data01083CFC@@3HA`, `?Gen01083D34@@3HA`, `?g_target_000FBDC0@@3HA`,
  `?g_target_0015B910@@3HA`) at an address our vtable reference reads. Renaming a class
  after a scalar asserts something false and mangles differently.
- `0x010860C4,??_7Rva000FC2E0Filter@@6B@` -- the recorded `??_7DecalMeshClass@@6B@` is
  a WW3D mesh class (constructor `??0DecalMeshClass@@QAE@PAVMeshClass@@PAVDecalSystemClass@@@Z`
  at 0x000FC2E0 is what the private name `Rva000FC2E0Filter` was built from), and the
  BuildAssistant local filter is a `PartitionFilter`. The record also cannot be
  re-proven: `function_owner_problem` reports retail's table walk at 0x010860C4 does
  not reach `??_GDecalMeshClass` even though the row note says the ctor installs that
  table.
- `0x01089644,??_7Rva001129B0@@6BSubsystemInterface@@@` -- `S2DualVptrDerivedCtors.cpp`
  emits a dual-base ctor class; the recorded spellings are
  `??_7BfmeOwnCE@@6BSubsystemInterface@@@` and
  `??_7Rva001129B0@@6BGenBase009A1A30@@@`. The second base is spelled after its vtable
  by our unit (`GenBase01073744`) and after its constructor (0x009A1A30) by the record;
  adopting the recorded spelling needs that base renamed, and the
  `@@6BSubsystemInterface@@@` table is emitted for the *first* base. Worth one more
  attempt with `GenBase009A1A30` as the base spelling.
- `0x010956C4,??_7PartitionFilter010956C4@@6B@` -- the address is owned by the matched
  **data row** `?g_010956C4@@3PAPBXA`; the class name already encodes its own address
  (rule 5 would pass) but the data row makes `others` non-empty, so the reference must
  become the data symbol.
- `0x01095704,??_7PartitionFilterRepulsor@@6B@` and
  `0x01095734,??_7PartitionFilter01095734@@6B@` -- recorded
  `??_7ParticleEmitterPrototypeClass@@6B@` and
  `??_7Rva0014A580FunctorValueWrapper@@6B@`: a particle-emitter prototype and a functor
  wrapper for two `PartitionFilter` views. Adopting either asserts an identity the
  shape contradicts; unify only with target evidence (the 0x01097144 rows were adopted
  because the recorded class is a filter elsewhere in the tree).
- `0x01096348,??_7AIGuardPickUpCrateState@@6B@` -- nothing is *recorded* at the
  address; the matched data row `_g_Va01096348`
  (`game/GameEngine/Source/Common/BfmeStateAU.cpp`, 72 B) owns it. Making the reference
  spell that datum needs the class to stop being polymorphic (it hands the table to the
  compiler) or a hand store; the hand store was measured and breaks the unit's EH
  funclet rows (`?dup_00C0516B`/`?dup_00C05197` become ambiguous, 1-2/7 rows fail) when
  the derived virtual destructor is dropped, and keeping it re-emits the private
  vtable.
- `0x01096650,_bfmeVftAIHarvestMachine` -- the address is not in `dir32_addresses.csv`
  at all any more; `game/GameEngine/Source/GameLogic/AI/AIHarvestMachine.cpp` maps the
  name to `??_7AIHarvestMachine@@6B@` with `/alternatename`, so the recorded spelling
  has to be re-recorded (full gate) or the unit has to stop referencing the datum.
- `0x01097144,??_7PartitionFilterSamePlayer@@6B@` -- **not** closed on purpose. The
  identifier is spelled by five units, and `GameEngine/Source/GameLogic/AI/AIStates.cpp`
  gets the type from Zero Hour's own
  `GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h:637`, so its
  reference cannot be renamed without a reference-header change; `PartitionManager.cpp`
  also defines `PartitionFilterSamePlayer::allow`. Renaming the two private views
  leaves the AIStates.cpp reference unrecorded, and `pass-test` would then locate a
  unit that does not emit it (false green). Needs a decision: either the record adopts
  `??_7PartitionFilterSamePlayer@@6B@` (full-gate proposal, and the alias is a real
  Zero Hour class name) or AIStates.cpp stops using the reference header's type.
- `0x01097238,??_7Rva001812B0AIHordeMachine@@6B@` -- recorded
  `??_7Rva0016ABA0TailDtor@@6B@`; check
  `game/GameEngine/Source/Common/VptrTailJumpDestructors.cpp` for which table the tail
  destructor re-seats before adopting that name for an AI horde machine.

## Cost per row (measured)

One closed row costs one rename of every unit that spells the private view, one
`build.py` per affected unit (~7 s each), one `pass-test`, and -- because
`tools/name_regression.py` flags descriptive-to-placeholder renames -- one
`name_corrections.json` entry with the source snapshots' digests and a tracked evidence
file. `build/scratch/corr.py` (untracked) does the JSON entry, preserving the file's
CRLF terminators; the checker reads `name_corrections.json` and the evidence file from
the **index**, so stage them before re-running it.
