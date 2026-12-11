# Lane A, wave 10 — the 93 "already recorded as `<name>`" dir32 rows

Lane A of dispatch wave 10, 2026-12-11, base `origin/master` `8a35fe89`, model
`deepseek-v4-1-flash-1017`. Queue: the 93 `dir32,` lines of
`targets/game/reverse/body_guard_baseline.csv` whose reason reads

> retail 0xRVA is already recorded as `<name>`; reference that name, not a new one

Read `20261210-laneD-wave9-dir32-identities.md` first: the gate's five passing
shapes and the naming rule (`ENCODED_ADDRESS_RE`) are recorded there and this
note does not repeat them. What follows is what this lane measured on top.

## 1. Re-measure the whole queue before reasoning about one row

`repair_queue.py pass-test '<line>'` deletes the line, builds the source the
record's own locator names, and restores the line on failure. Run over all 93
rows it took 15 minutes and settled the queue's shape:

| disposition | rows |
| --- | --- |
| closed by this lane | 12 |
| emitter exists, still fails its own check | 28 |
| no unit in `game/` spells the datum (`no source spells <name>`) | 54 |
| green only because the locator cannot fool a `.asm` build | 1 (restored) |

So 54 rows are not source repairs at all: they close when the C++ unit that
reads the datum is written, exactly as wave 9 recorded. Do not spend a pass on
`pass-test` output for them.

## 2. Recipes that closed rows (reuse these first)

Both keep the descriptive class name — which is what makes them survive the
`name_regression` hook — and change only *how the table is referenced*.

1. **`novtable` + explicit store, when the store is the ctor's first store.**
   ```cpp
   extern "C" void *__identifier("<recorded table>")[];
   class __declspec(novtable) C : public Base {
   public:
       C() : Base(...) { *(volatile void **)this = (void *)__identifier("<recorded table>"); }
   };
   ```
   Works when the ctor has no member-initialiser list (body stores only) or the
   implicit store already came first: `AIGuardPickUpCrateState`,
   `DockingState`/`HarvestingState` (the `RegroupingState` precedent in the same
   file), `Rva008038F0Tail`.
2. **First member is the table pointer** (the `TinyVfptrCtors` shape) for the
   nine-byte `mov eax,ecx / mov [eax],imm32 / ret` constructors:
   `Rva007F9130VfptrCtor` in `UnclaimedVfptrCtors.cpp`.
3. **`extern "C" ... __identifier(...)` plus one `#define`** when the unit
   already names the table through a private extern that only explicit stores
   read: the mangled name becomes the recorded one and every use site keeps
   emitting the same address. Closed `0x01073758` (28 sites in the bulk FX
   unit), `0x01105A28` and `0x01111824`; the same shape was already used for
   the sibling tables in those files, so look for the precedent in the file
   before inventing one.

Measured **failure** of recipe 1: `PartitionFilter010956C4` (and its sibling at
0x01095734). Retail stores the vptr *between* member-initialiser stores; the
explicit store lands after them, and the row stops matching (1/1 rows fail).
A class with a non-empty member-initialiser list and retail's vptr in the middle
of it cannot use this shape.

## 3. Walls measured this wave (do not re-trial)

| rows | wall |
| --- | --- |
| `0x004128FA` | Renaming `BfmeGdElem36` to the recorded `GdElemSlot` closes all six `??1` refs but re-keys the three array-construct sites to `??0GdElemSlot` at base **0x00436E7B**, which is the last byte of retail's `jmp rel32` at 0x00436E77 — verified from the image; no ledger row can own it. Same record as `20261207-laned-dir32-identity-recipe-and-open-rows.md`. |
| `0x010C8E30` | Tail-base rename to `??_7BfmeWorkerInterfaceTail1@@6B@` (recorded) fixes the base table and re-keys the derived table to `??_7SupplyTruckAIUpdate@@6BBfmeWorkerInterfaceTail1@@@` against retail 0x010C8E90, recorded as the **primary** `??_7SupplyTruckAIUpdate@@6B@`. One class name cannot both spell 0x010C8E90 (old name's only merit) and be recorded at 0x010C8E30. |
| `0x01095734`, `0x011060C0`, `0x01089644` | `name_regression` refuses the recorded spelling outright: *"descriptive-to-placeholder regression"* (`PartitionFilter01095734` → `Rva0014A580FunctorValueWrapper`). Do not fight the hook; the recorded name has to be adopted by the naming lane or by `dir32_record.py retire`, and `retire` refuses while the old spelling appears under `game/`. |
| `0x010EA21C`, `0x010EA230` | The recorded bases are `BfmeBaseP`/`BfmeBaseQ`; ours are the real header types `SubsystemInterface`/`Snapshot`. Adopting them is a descriptive→placeholder downgrade (refused) *and* needs `class_gate` to accept private copies of canonical classes. |
| `0x01083CFC`, `0x01083D34`, `0x010860B0`, `0x01095FBC`, `0x010C995C` | Shape B: the record holds a **scalar** (`?R2Data...`, `?Gen...`, `?g_target_...`) at an address our vtable reference reads. Renaming a class after a scalar asserts something false. |
| `0x0107388B` | The emitter is `game/Libraries/Source/WWVegas/WWLib/string_base.h`; a header edit costs the full gate and is out of a lane's scope. |
| `0x0134B0E8` | Same shape in `dx8renderer.h`: the head path is a header edit. |
| `0x013436B8` | `pass-test` says PASS and it is a **false green**: the locator resolves to `game/gen_asm/d_009148c0.asm`, which already spells the recorded `@@2` name, while the row's own `@@0` spelling belongs to a C++ unit nobody has written. The line was restored. |
| `0x01111F04`, `0x01111F18`, `0x01111F1C` | Duplicate recorded decorations of a three-level hierarchy; the rename is placeholder→placeholder, and `docs/naming_evidence.md` forbids renaming placeholders by hand. |
| `0x010EB560`, `0x01127A34`, `0x0111BD80`, `0x0134B280`, `0x01129D30` | **Closed**: their lines were dead (the units no longer emit the reference). Re-measured by hand before deleting. |

`0x01127A34` closed as a dead line, and `0x01105A28`/`0x01111824` closed under
recipe 3 -- a private extern respelled to a recorded `??_7` name never trips
`name_regression`, because the class names do not move.

## 4. The rebase trap this lane hit

`body_guard_baseline.csv` is merged with the `union` driver, so replaying a
commit onto a newer master can **re-add a line the commit deletes** while the
pre-commit gate stays green (a present line excuses its own row). One commit of
this lane landed with its source edit but without its deletion, and another was
dropped entirely by a rebase. After every `git pull --rebase`, check that each
line you closed is still gone:

```sh
git show origin/master:targets/game/reverse/body_guard_baseline.csv | grep -c 0xRVA
```

`build/wave10/push2.sh`-style loops should assert this after the push, not
before it.

## 5. What is left, by name

`build/dispatch100/wave10/laneA-dir32-recorded.txt` rows 3, 6-9, 18-36, 38-43,
47, 49-50, 56-58, 60-63, 66-76, 79-90, 92-93 are the 54 emitterless rows: each
needs the C++ unit that reads the datum, and section 2 of the wave-9 note
decides which spelling will then pass. The 28 `EMITTER-FAILS` rows are the walls
tabulated in section 3 plus `0x01129D30`-style stale lines that will close on
the next re-measure after their units are touched.
