# Wave 4 lane A: dir32 identity rows — what closed, what the hooks refuse

Lane A of dispatch wave 4 worked `build/dispatch100/wave4/laneA-items.txt` — 24
`dir32` rows of the "retail <VA> is already recorded as `<CANONICAL>`; reference
that name" shape. This note extends
`20261207-lanei-dir32-identity-recipes-and-residual.md` (wave 3, same lane shape)
with the four rows that closed and the nineteen that did not, each with the exact
blocker, so the next agent starts from here instead of re-deriving it.

## Closed in this run (4 rows, 3 commits)

| row | recorded identity | recipe |
|-----|-------------------|--------|
| `dir32,0x010C64B0,??_7DeployStyleAIUpdateRva002B53E0@@6BAIUpdateInterface@@@` | `??_7DeployStyleAIUpdate@@6BDeployStyleAIUpdateBase@@@` | recipe 1 + recipe 2 (`??1DeployStyleAIUpdate@@MAE@XZ` is the protected dtor; `add_match --correct-identity`) |
| `dir32,0x010EAD58,??_7BfmeDBaseB@Rva003828E0@@6B@` | `??_7BfmeDBaseB@@6B@` | flatten the `namespace Rva003828E0` around the base; the pin `??1BfmeDBaseB@Rva003828E0@@UAE@XZ` follows |
| `dir32,0x010F3554,??_7Gen_0042B9F0@@6BBfmeDBaseB@Rva003828E0@@@` | `??_7Gen_0042B9F0@@6BBfmeDBaseB@@@` | same edit, same unit, same commit (two lines, one change) |
| `dir32,0x010ECB78,??_7BfmeThingAVB@@6BSubsystemInterface@@@` | `??_7BfmeThingAVB@@6BS4Base009A1A40@@@` | recipe 1 with a level name the naming hook accepts |

Two rows in the item list needed no work: `dir32,0x010C64B0` was still open when
the slice started but closed here, and `dir32,0x010FA3B8,?s_commandButtonFieldParseTable@…`
is **already gone** from `body_guard_baseline.csv` on origin/master — ControlBar.cpp
carries a TU-local `#define s_commandButtonFieldParseTable m_commandButtonFieldParseTable`
bridge that already spells the recorded name.

## What decides whether recipe 1 is allowed: the naming hook, not the dir32 gate

Inserting the missing empty level (`??_7X@@6B<Y>@@@` names the base subobject
that owns the vptr) closes a row only when `Y` is a name
`tools/name_regression.py` accepts. That hook treats `Bfme*`, `Rva<8 hex>`,
`Gen_<8 hex>` and the other spellings in its `OPAQUE` pattern as converter
placeholders and refuses a descriptive-to-placeholder substitution **at commit
time**:

    name_regression: 1 descriptive-to-placeholder regression(s), 0 documented correction(s)
    PRE-COMMIT FAILED: descriptive names regressed

`s4Base009A1A40`/`S4Base009A1A40` passes (it is not in `OPAQUE`); `BfmeBaseVUQ`
does not. The sanctioned override is a `name_corrections.json` entry, whose
documented purpose is a correction that an evidence file *refutes* — not an
inserted stand-in level. So the rows whose recorded level is a stand-in are left
for a `dir32_record.py record` proposal (full gate) instead of being forced
through the naming baseline.

## Residual rows and their exact blockers

### A. The record holds a converter stand-in for a class the source names properly

Renaming the class to the recorded spelling would regress the naming policy, and
inserting the recorded level does the same. All of these need
`dir32_record.py record` (a full-gate proposal) or a naming-lane decision.

- `0x010EA21C,??_7Gen_00378650@@6BSnapshot@@@` — recorded
  `??_7Gen_00378650@@6BBfmeBaseQ@@@` (+1 more, `_bfmeVftARCc`).
- `0x010EA230,??_7Gen_00378650@@6BSubsystemInterface@@@` — recorded
  `??_7Gen_00378650@@6BBfmeBaseP@@@` (+1 more, `_bfmeVftARCb`).
- `0x010EB560,??_7GameLogic@@6BSnapshot@@@` — recorded
  `??_7GameLogic@@6BBfmeBaseVUQ@@@`. `GameLogicConstructor.cpp` derives
  `GameLogic : public SubsystemInterface, public Snapshot`; the level was written
  and built (`DIR32 OK`, body untouched) and the only thing that refused it was
  `name_regression: Snapshot -> BfmeBaseVUQ`.
- `0x010F7118,??_7_bfme_AptGameWindow@@6BS4Owner@@@` — recorded
  `??_7_bfme_AptGameWindow@@6BGen_dtor_004654c0Base@@@` (+1 more). `Gen_` level.
- `0x010C722C,??_7FoundationAIUpdateIface3@@6B@` — recorded
  `??_7Rva002B9D50@@6B@`, the table of the 9-byte placeholder vfptr ctor at
  0x002B9D50 (`TinyVfptrCtors.cpp`). `FoundationAIUpdateCtor.cpp` emits the
  interface's own table; the interface name is witnessed by
  `??_7CastleBehavior@@6BFoundationAIUpdateIface3@@@` at 0x010E9B00.
- `0x010C9280,??_7SupplyTruckStateMachine@@6B@` — recorded
  `??_7Rva002C59E0TailDtor@@6B@`.
- `0x010C93F8,??_7DockingState@@6B@` — recorded `??_7Rva002C61F0State@@6B@`.
- `0x010C9460,??_7HarvestingState@@6B@` — recorded `??_7Rva002C6260State@@6B@`.
- `0x010C94C8,??_7SupplyTruckBusyState@@6B@` — recorded `??_7Rva002C62D0State@@6B@`.
- `0x010C9538,??_7SupplyTruckIdleState@@6B@` — recorded `??_7Rva002C63A0State@@6B@`.
  The five `Rva…State` records come from `StateSelfNamingCtors.cpp`, whose own
  comment says every name there is address-derived on purpose, "the literal is
  what the constructor passes, not provably what the class is called". The
  self-naming literal (`"SupplyTruckIdleState"`, `"ST_DOCKING"`, …) is a lead for
  the naming lane, not identity evidence for this gate.
- `0x010FB888,??_7ControlBar@@6B@` — recorded `??_7Rva0049DA40Object@@6B@`.
- `0x011060C0,??_7FunctorWrapper011060C0@@6B@` — recorded
  `??_7Rva0051BDE0FunctorSingleWrapper@@6B@`; `Rva` prefix is opaque to the hook.

### B. Entangled pair — one edit fixes both, but one of the two cannot be spelled

- `0x010C8E30,??_7Rva010C8E90Base@@6B@` recorded
  `??_7BfmeWorkerInterfaceTail1@@6B@` (+1 more, `??_7Rva002C5570@@6B@`).
- `0x010C8E90,??_7SupplyTruckAIUpdate@@6BRva010C8E90Base@@@` recorded
  `??_7SupplyTruckAIUpdate@@6B@`.

Both live in `SupplyTruckAIUpdate_ctor.cpp`, whose `Rva010C8E90Base` is the
`+0x340` base. Renaming it to `BfmeWorkerInterfaceTail1` was tried and built:
0x010C8E30 goes clean and 0x010C8E90 becomes
`??_7SupplyTruckAIUpdate@@6BBfmeWorkerInterfaceTail1@@@`, a **new** finding
("0x010C8E90 is already recorded as ??_7SupplyTruckAIUpdate@@6B@"). A secondary
subobject's table cannot be named `??_7<Class>@@6B@`, so the record at 0x010C8E90
is what has to move; until it does, fixing 0x010C8E30 only relocates the finding.

### C. The record holds a different kind of symbol than the source references

- `0x010C995C,??_7RootFilter0041E9E0@@6B@` — recorded `?g_target_002C74F0@@3HA`,
  an `int` datum.
- `0x010F0AE0,??_9@$BBI@AE` — a virtual-base vcall thunk; recorded
  `??_7BfmeA1134@@6B@` (+1 more, `_g_bfmeV1134`). A vftable reference is not a
  `??_9` thunk, so nothing in C++ makes the two spellings one name.
- `0x01105A28,?g_01105A28@@3QBDB` — a `const bool[]`; recorded
  `??_7BfmeAptScreenLanLobby@@6B@`. Retail's dword there is a vtable, and the
  source reaches it through a data symbol.
- `0x0110B638,?g_shellMenuSchemeImageFieldParse@@3QBUFieldParse@@B` — recorded
  `?g_shellMenuSchemeImageFieldParse@@3QBEB`: the record's type is
  `const unsigned char[]`, not `const FieldParse[]`. A `FieldParse[]` definition
  cannot emit a `QBEB` name.

### D. The class name lives in a header

- `0x0110B5F0,?m_shellMenuSchemeFieldParseTable@ShellMenuSchemeManager@@2QBUFieldParse@@B`
  — recorded `?m_shellMenuSchemeFieldParseTable@BfmeShellMenuSchemeManager@@…`.
  `ShellMenuScheme.cpp` defines the table against
  `game/GameEngine/Include/GameClient/ShellMenuScheme.h`, so the rename is a
  header edit and pays the full gate. Skip it in a per-commit lane.

## Tooling notes for the next agent

- `repair_queue.py pass-test` locates a row's unit by grepping the fully decorated
  name first and the identifiers inside it second. When the placeholder spelling
  is gone from the source, the tool answers *"no source spells `<name>`"*, or —
  worse — picks a unit that merely shares a token and reports a **false green**.
  It did exactly that for `0x010EB560`: it built
  `PlayerListConstructorClean.cpp`, printed `DIR32 addresses: OK` and deleted the
  line while the real emitter (`GameLogicConstructor.cpp`) was untouched. Leave
  the retired decorated spelling in a comment of the **emitting** unit, then
  re-run; the line is only deleted when the emitter itself builds clean.
- `dir32_record.py retire OLD --for NEW` refuses every vftable target: NEW must be
  ledger-owned at OLD's address (a `data_rows.csv` row, a `?j_` row, a matched
  non-generated function row, or a primary vtable whose slots reach a matched
  deleting destructor of the class). A standalone interface table has none of
  those, so a placeholder record cannot be retired from source alone. This is the
  blocker behind both this note and the wave-3 note.
- A pin follows a class rename. `Bfme5ClearingDtor.cpp`'s base destructor pin was
  `??1BfmeDBaseB@Rva003828E0@@UAE@XZ` at 0x003828E0; renaming the class without
  renaming the pin fails the build with
  `unresolved call(s): ??1BfmeDBaseB@@UAE@XZ`, and `pin_consistency.py --check`
  stays green once both names move together.
