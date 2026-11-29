# 0x001FB5D0 FireWeaponWhenDamagedBehavior constructor: exact without the header patch, blocked on secondary-vtable records

Measured 2026-11-29 (Wine 11, MSVC 7.1) with `tools/probe.py`. BFME 2 donor reference: `inputs/reference/open-bfme-2` at e2e99959 (was 0630f0ef). No donor source was used.

## What changed since the 2026-10 banks

| Source | Body | Result |
|---|---|---|
| `targets/game/reverse/attempts/0x001fb5d0.cpp` (now this constructor) | `??0FireWeaponWhenDamagedBehavior@@QAE@PAVThing@@PBVModuleData@@@Z` 0x001FB5D0 | EXACT 652/652, 42 relocations |
| `dtor_001fb0c0.cpp.txt` | `??1FireWeaponWhenDamagedBehavior@@UAE@XZ` 0x001FB0C0 | EXACT 226/226, 13 relocations; its object also emits `??_G` EXACT 30/30 |
| `deleting_dtor_001fb900.cpp.txt` | `??_GFireWeaponWhenDamagedBehavior@@UAEPAXI@Z` 0x001FB900 | EXACT 30/30 |

The constructor no longer needs the shared `game/GameEngine/Include/GameLogic/Module/UpdateModule.h` `m_pad(-1)` edit or its full gate. It uses the private module-base view that the matched module constructor and destructor units use (`OpenContainConstructorThunk.cpp` style). That view gives `+0x14 = 0, +0x18 = +0x1C = -1`. The three sources share one class view, so the objects agree on the five vtable names:

- `??_7FireWeaponWhenDamagedBehavior@@6BObjectModule@@@`
- `...6BBehaviorModuleInterface@@@`
- `...6BUpdateModule@@@`
- `...6BUpgradeMux@@@`
- `...6BDamageModuleInterface@@@`

## The remaining blocker (a record-ownership rule, not bytes)

`dir32_addresses.csv` records the class's five tables under the refuted names `??_7MobMemberSlavedUpdate@@6B<base>@@@` (0x010A3F04, 0x010A3E40, 0x010A3E34, 0x010A3DE8, 0x010A3DD4). The scoped DIR32 check refuses a new name at a recorded address ("already recorded as ..., reference that name"). The only way to change a name there is `tools/dir32_record.py retire OLD --for NEW`, and retire never succeeds for these tables:

- `dir32_record_guard.function_owner_problem` proves vtable ownership only for PRIMARY tables (`VTABLE_RE = ??_7C@@6B@`), through a matched `??_G`/`??_E` row of class C reached from the table's slots.
- All five names here are SECONDARY tables (`6B<base>@@@`). They therefore fall through to the function-row test and fail. The other admitted ownership, a data row named exactly NEW at that VA, would overlap the existing 348-byte `_g_Rva010A3DD4DispatchTables` block row.
- The data-block route is already recorded as `false-reject dir32-recorded-name-precedence` and must not be retried another way.

Correcting the two destructor identities first (`add_match.py --correct-identity`) does not help: the deleting destructor proves only a primary table, and the class has none (its first table is `6BObjectModule@@@`).

Landing needs a project-level decision, one of:
1. Extend the retire rule to secondary tables of a class, for example a secondary table reached by the same constructor or destructor that stores a proven sibling table.
2. Split the dispatch-block data row into per-table rows carrying the vtable names.
3. Accept landing under the recorded MobMemberSlavedUpdate names. That is rejected: it ships a refuted class name.

Until then, the three sources above are the landing set: identity-correct 0x001FB0C0 and 0x001FB900, then land 0x001FB5D0 with `--replace-rva`.
