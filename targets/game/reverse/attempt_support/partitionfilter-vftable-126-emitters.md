# `??_7PartitionFilter@@6B@` — 126 emitters, no retail-true copy (link queue 0f9e00a444 row 5)

Status: **blocked, class-contract job, not a minimal link repair.** Recorded
2026-12-01 by squad34 (census 2026-11-30 `0f9e00a444`), `model=deepseek-v4-1-flash`.

## What the census says

Queue row 5 (`losers`, 2,149 B in 4 files):

- `game/GameEngine/Source/GameLogic/Object/Behavior/BezierProjectileBehavior_update.cpp` — 1,728 B
- `game/GameEngine/Source/GameLogic/Object/Damage/TransitionDamageFXRubbleNeighbors.cpp` — 407 B
- `game/GameEngine/Source/GameLogic/Object/PartitionFilterRejectByKindOfDestructor.cpp` — 7 B
- `game/GameEngine/Source/GameLogic/Object/Update/PartitionFilterFlammableDestructor.cpp` — 7 B

Per-file census blame (`link_check.py --census-only`):

- the two `PartitionFilter*Destructor.cpp` TUs carry **comdat `??_7PartitionFilter@@6B@`** ("not retail's body") **and** selected;
- `TransitionDamageFXRubbleNeighbors.cpp` and (by the same shape) the Bezier TU carry only **selected** — i.e. their own COMDAT copy is acceptable, but the copy the link *keeps* is not retail's.

## Measured facts (not hypotheses)

Retail's table, read straight out of the baseline image (`dir32_addresses.csv`
`??_7PartitionFilter@@6B@,0x01083B5C` → RVA `0x00C83B5C`):

```
00C83B5C  b6 3c 44 00 | 00 c5 c8 00 | e4 b9 43 00   == 3 slots, 12 bytes
  slot0 -> 0x00043CB6  ?j_00043cb6  jmp ??_GRva000C3BB0Deleting@@UAEPAXI@Z (0x000C3BB0)
  slot1 -> 0x0088C500  __purecall
  slot2 -> 0x0003B9E4  ?j_0003b9e4  jmp ?get@Rva000C3BA0@@QAEHXZ (0x000C3BA0)
```

So retail's class is: `virtual ~PartitionFilter(); virtual Bool allow(Object*) = 0; virtual Int getPlayerMask();`
in exactly that declaration order, and its slot-0/slot-2 targets are ILT
thunks of two bodies this repo already rows (`functions.csv`:
`??_GRva000C3BB0Deleting@@UAEPAXI@Z` 0x000C3BB0 31 B, `?get@Rva000C3BA0@@QAEHXZ`
0x000C3BA0 4 B "aligned thunk 0x0003B9E4").

Census index (`build/link_census/link_index.pkl`, key `comdat`): 126 COMDAT
copies of the symbol in **no** verdict other than `wrong`/`unknown` — **zero
copies are `right`**, and the census reports zero `right` vftables for the whole
tree, so this is not a special case of one bad TU:

| shape hash | verdict | copies | example emitters |
|---|---|---|---|
| `5e87e975e8be` | unknown | 57 | PropagandaTowerBehavior, TeamUpdateState, AIFindClosestRepulsor |
| `e8badbe92c23` | unknown | 29 | BuildAssistantAddBibs, AerialPathfinderSeparationPush |
| `748ee807ebf1` | **wrong** | 19 | **Object, AIPathfind, AIStates, PartitionManager, AIPlayer, ScriptActions** — these are early in link order, so one of them is the copy the link keeps |
| `b07c5c019616` | **wrong** | 3 | the three `PartitionFilter*Destructor` TUs |
| `1f918fb56603`, `80109e090f12`, `7df6ded58657`, `a2d52b59230b`, `6cfadf15ce8c`, `b78baccc84e6` | unknown/wrong | 1–8 each | BfmeConv891, AIFindAllyNear, … |

## Why no minimal repair exists from this row's four files

1. Three declaration shapes are in play (2-slot `{dtor, allow}`, 3-slot
   `{dtor, allow, getPlayerMask}`, and the `PartitionFilterRejectByKindOfDestructor.cpp`
   variant that declares `allow` **first**), so the shapes are not byte-equal to
   retail's 3-slot table.
2. The two names retail's slots point at (`??_GPartitionFilter@@UAEPAXI@Z`,
   `?getPlayerMask@PartitionFilter@@QAEHXZ`) have **no ledger address**, which is
   exactly why the 3-slot copies read `unknown` instead of `right`. A byte-true
   copy needs both names pinned at the ILT addresses `0x00043CB6` / `0x0003B9E4`
   (the sibling pattern in `symbols.csv` is
   `??_GPartitionFilterFlammable@@UAEPAXI@Z,0x0003E595,vtable 0x00CBE9EC slot zero…`).
3. `selected` is decided over **all 126 definers**, not over the row's four
   files: the kept copy comes from `Object.cpp` / `AIPathfind.cpp` / … . Making
   only the four queue files correct leaves the file-level `selected` blocker in
   place, and fixing the 19 `wrong` emitters would newly flag the ~100 `unknown`
   ones.
4. Removing an emitter is not free either: each `PartitionFilter*Destructor` TU
   emits the base table because its class body defines the inline
   `virtual ~PartitionFilter() {}`; making that dtor non-inline adds a real
   `call ??1PartitionFilter` to matched dtor bodies (their notes already say
   "body re-seats ??_7PartitionFilter (inlined base dtor)"), i.e. a byte
   regression on landed rows.

## What the next agent should do (one owner, one commit)

Treat it as `docs` class-contract work, not a link edit:

1. `python3 tools/class_contract.py` on `PartitionFilter` to fix **one**
   canonical declaration: `~PartitionFilter`, `allow` pure, `getPlayerMask`
   (retail order from the table above).
2. Add the two pins (`??_GPartitionFilter@@UAEPAXI@Z` → 0x00043CB6,
   `?getPlayerMask@PartitionFilter@@QAEHXZ` → 0x0003B9E4) and verify each with
   `pin_consistency.py --symbol` — both must read "0x…→ body extent … owned-by"
   for the retail twin, or the copies stay `unknown`.
3. Convert **every** emitter to that one declaration in one batch (126 objects;
   `rg -l "class PartitionFilter" game/`), because the `selected` rule keys on
   the link-order first definer and partial conversion only moves the blocker.
4. Re-run the daily census and re-read this row before spending a second wave
   on it; `link_check.py --census-only <file>` gives the four file verdicts in
   ~35 s each.

Everything above is reproducible without a full build: the retail table comes
from the baseline image, the copy inventory from the published index
(`pickle build/link_census/link_index.pkl`, keys `objects`, `comdat`).
