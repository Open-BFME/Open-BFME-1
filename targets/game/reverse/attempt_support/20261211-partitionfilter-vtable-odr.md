# ??_7PartitionFilter@@6B@ (0x00C83B5C): 126 private class views, none provable

Wave 9, lane C (linking), queue row 4. Blocked before any source edit: the
COMDAT can be neither corrected nor verified from inside the five judged units.
Everything below is measured against census `e646f34103` (2026-11-10) and the
retail image.

## The row

`python3 tools/link_check.py next` served row 4: `losers`, `??_7PartitionFilter@@6B@`,
2,577 B in 5 files. Per-file verdicts (`--census-only`):

| file | own copy | also |
|---|---|---|
| `Object/Behavior/BezierProjectileBehavior_update.cpp` | ok | `selected` not retail's; `unresolved ?j_00001c17@WeaponTemplate@@...` |
| `Object/PartitionFilterRejectByKindOfDestructor.cpp` | `comdat` not retail's | `selected` not retail's |
| `Object/Update/PartitionFilterFlammableDestructor.cpp` | ok | `selected` not retail's |
| `Object/Damage/TransitionDamageFXRubbleNeighbors.cpp` | ok | `selected` not retail's |
| `Object/Update/ProductionExitUpdate/QueueProductionExitUpdateQueryRallyOverride.cpp` | ok | `selected` not retail's |

Four of the five are blocked only by the *kept* copy, which no edit in them
touches.

## Retail truth for the base table (new measurement)

`??_7PartitionFilter@@6B@` is 12 bytes at RVA 0x00C83B5C
(`python3 tools/vtable_lookup.py 0x01083B5C`):

| slot | retail | resolves to |
|---|---|---|
| 0 | 0x00443CB6 | ILT `?j_00043cb6` -> **0x000C3BB0**, a 31-byte `??_G` (`test byte [esp+4],1` / `mov [esi],0x01083B5C` / call dtor / `operator delete`), rowed as the placeholder `??_GRva000C3BB0Deleting@@UAEPAXI@Z` in `Common/ScalarDeletingDestructors.cpp` |
| 1 | 0x0088C500 | `__purecall` |
| 2 | 0x0043B9E4 | ILT `?j_0003b9e4` -> **0x000C3BA0**, 4 bytes `or eax,-1; ret`, rowed as `?get@Rva000C3BA0@@QAEHXZ` |

So the retail base class is `[virtual ~PartitionFilter, virtual Bool allow(Object*) = 0,
virtual Int getPlayerMask()]`, in that declaration order. Every derived filter's
7-byte dtor stores this table, which is why 126 objects carry it.

## Why every copy is unprovable

`RetailTruth._judge` proves a copy retail only when *every* relocation referent
resolves to a pinned address. Census copy groups for the name:

| copies | verdict | digest | note |
|---|---|---|---|
| 57 | unknown | 5e87e975e8 | 3-slot `[dtor, allow, getPlayerMask]` |
| 29 | unknown | e8badbe92c | |
| 20+3+1 | **wrong** | 748ee807eb, b07c5c0196, 7df6ded586 | 2-slot `[purecall, dtor]` (Zero Hour's declaration order) |
| 8 | unknown | 1f918fb566 | |
| 5 | unknown | 80109e090f | |
| 4 | unknown | singletons | |

Two referent names have no retail address, so no copy can ever be proven:

- `??_GPartitionFilter@@UAEPAXI@Z`: 106 copies, one digest `f342d2cb78`, no pin
  (`??_GRva000C3BB0Deleting` holds the row at 0x000C3BB0 instead);
- `?getPlayerMask@PartitionFilter@@UAEHXZ`: **zero** copies; the census resolves
  it through `selected_stubs.obj`, so the slot-2 referent of every 3-slot copy is
  unprovable by construction.

`keep_rule` with no proven copy keeps the *first* unknown digest and charges
every other digest. The kept copy is `object.obj`'s — and that one is **wrong**,
not merely unknown: `game/GameEngine/Source/GameLogic/Object/Object.cpp` has no
private view of the class at all; it takes Zero Hour's
`inputs/reference/CnC_Generals_Zero_Hour/.../PartitionManager.h`, whose
`class PartitionFilter { virtual Bool allow(Object *objOther) = 0; }` is a
1-slot table retail never shipped. `judge_selected` therefore returns `wrong`
for the holder, and every 3-slot file in the family is charged `selected`.

## The 24 wrong copies (all Zero Hour-header holders)

`object`, `ai`, `aiplayer`, `aipathfind`, `aistates`, `partitionmanager`,
`scriptactions`, `scriptconditions`, `team`, `playerGarrisonAllUnits`,
`buildassistant`, `propagandaTowerBehavior`, `railroadGuideAIUpdate`,
`dozerAIUpdate`, `stealthDetectorUpdate`, `hordeUpdate`, `fireSpreadUpdate`,
`particleUplinkCannonUpdate`, `spectreGunshipUpdate`,
`partitionFilterPolygonTriggerDestructor`, `partitionFilterRejectBuildingsDestructor`,
`partitionFilterRejectByKindOfDestructor`, `aIAttackFireWeaponStateUpdateThunk`
(`virtual void slot2() = 0;`), plus `Object/Update/AIUpdate.obj`.

## What closing it would take (none of it is an edit in these five units)

1. Pin the two referents, with the vtable slot as the evidence:
   `??_GPartitionFilter@@UAEPAXI@Z` at 0x00043CB6 `route=0x000C3BB0` (mirrors the
   nine `??_GPartitionFilter<Class>` pins already in `symbols.csv`) and
   `?getPlayerMask@PartitionFilter@@UAEHXZ` at 0x0003B9E4 `route=0x000C3BA0`. Only
   then can *any* copy be proven retail; without the second pin the 3-slot group
   stays unknown and the first-unknown rule still charges every other digest.
2. Reconcile the holder. `Object.cpp`, `ai.cpp`, `player.cpp`, `ScriptActions.cpp`
   and 20 other TUs reach the class through the Zero Hour reference header, which
   cannot be edited. They need a TU-local view (a private declaration before the
   Zero Hour include, or a `#define` guard) that emits the 3-slot table — a
   per-file decision that changes COMDATs the ledger already matches, so each must
   be byte-checked.
3. Land the 21 remaining 2-slot `[purecall, dtor]` declarations as 3-slot
   `[dtor, allow, mask]` (`game/GameLogic/Object/PartitionFilter*Destructor.cpp`
   and the small units listed in the survey below).
4. Rebuild the census (`link_census.py --build --history`) and re-run.
   **`--census-only` cannot verify any of this**: the repaired copies live in
   other objects, and a cold worktree judges them from the stale index. This row
   is not closable against `e646f34103`.

Scope survey: `rg -l 'class PartitionFilter' game --glob '*.cpp'` is **135
files**; most already carry the 3-slot form, 21 carry the 2-slot Zero Hour order
and a handful carry `[dtor, allow]` only (`Object/Update/AIUpdate/Rva002C3FE0HeightClearance.cpp`)
or `[dtor, allow, slot2=0]`.

## Ruled out

- Reordering the declaration in the five judged files only: the kept copy is
  another object's, so `selected` stands and the reordered copies still lose by
  digest.
- `/alternatename`: the name *is* defined by the judged units, so there is
  nothing to alias (same finding as the `??0Matrix3D` note).
- Renaming the private class views: the table is a real retail identity, so a
  rename moves the conflict to a name with no retail home.
- Hand-editing `symbols.csv`: gate-read, and pins are a lane of their own.
