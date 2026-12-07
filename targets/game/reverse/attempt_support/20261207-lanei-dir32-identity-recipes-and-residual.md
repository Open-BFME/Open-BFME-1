# Lane I wave 3: the dir32 identity rows that close, and the three recipes

Lane I (dispatch 2026-12-07, wave 3) worked
`build/dispatch100/wave3/laneI-items.txt` -- 24 `dir32` identity rows of the
"already recorded as `<CANONICAL>`; reference that name" shape. This note
extends `20261207-laned-dir32-identity-recipe-and-open-rows.md` (wave 2) with
what actually closes a row and what does not.

## Three of the 24 rows were already retired on origin/master

`0x01097C60` (`??_7AIAttackAimAtTargetState@?A0x66c5bdcd@@6B@`) and both
`0x01097DC0` rows (`??_7AIAttackFireWeaponState@?A0x249e4e26@@6B@`,
`...@?A0x66c5bdcd@@6B@`): no line remains in `body_guard_baseline.csv`. 21 rows
were open when this lane started.

## The gate rule, restated

`build.py:verify_dir32_addresses` computes each reference's retail address from
the **target bytes**: `base = retail dword - compiled addend`. So the address a
reference is checked at is decided by the store instruction retail has there,
not by any ordering. A reference passes when the record holds its symbol at
that address (`dir32_addresses.csv`), or -- for an unrecorded symbol -- when
`unrecorded_dir32_problem` finds no other recorded name at the address and a
data row or an encoded address backs it. `others` (any recorded name at the
address) is what blocks a fresh spelling.

## Recipe 1 (new, closes the class-identity rows): add the named level

`??_7X@@6B<Y>@@@`, where Y is the class that *owns* the vtable slots, is the
name MSVC emits for X's Y-subobject table. If a unit has collapsed a level of
the shipped hierarchy (X derives straight from Y), the emitted name is the
shorter `??_7X@@6B@` or `??_7X@@6B<W>@@@`, and inserting the missing **empty**
level with an inline forwarding constructor reproduces retail's name with no
byte change, no new pin and no new symbol:

```cpp
class YBase : public Y                    // no members, no new virtuals
{
public:
    YBase(Thing *thing, const ModuleData *moduleData)
        : Y(thing, moduleData) {}          // inline: MSVC emits nothing
};
class X : public YBase { ... };
```

Closed this way in this lane:

| row | emitted before | emitted now | unit |
|-----|----------------|-------------|------|
| `dir32,0x010AEFC4` | `??_7HordeContain@@6BTransportContain@@@` | `??_7HordeContain@@6BSiegeEngineContainBase@@@` | `HordeContainConstructor.cpp` |
| `dir32,0x010A5F8C` | `??_7RunOffMapBehavior@@6BObjectModule@@@` | `??_7RunOffMapBehavior@@6BRunOffMapBehaviorBase@@@` | `RunOffMapBehaviorCtorThunk.cpp` |
| `dir32,0x010AA21C` | `??_7CivilianSpawnCollide@@6BObjectModule@@@` | `??_7CivilianSpawnCollide@@6BCivilianSpawnCollideBase@@@` | `CivilianSpawnCollideCtorThunk.cpp` |
| `dir32,0x010BD53C` | `??_7DelayedWeaponSetUpgradeUpdate@@6BObjectModule@@@` | `??_7DelayedWeaponSetUpgradeUpdate@@6BDWSU_DeepBase@@@` | `DelayedWeaponSetUpgradeUpdateCtorModuleFactory.cpp` |

The same recipe claims the *deep* slot of a chain: `DWSU_DeepBase` was inserted
under `DWSU_UpdateModule`, not in place of it, and the emitted name became the
deep base's. `HordeContainConstructor.cpp` and
`DelayedWeaponSetUpgradeUpdateCtorModuleFactory.cpp` had both been attempted in
the opposite direction before (naming the level itself after the record), and
both attempts failed on an undefined constructor -- the forwarding level is what
makes the call still resolve to the pinned base constructor.

## Recipe 2: correct a matched row's identity

When the class rename changes the decorated name of a row that is already
matched, the row needs
`tools/add_match.py NAME RVA SIZE SOURCE --replace-rva RVA --correct-identity OLDNAME --identity-evidence targets/game/reverse/identity_evidence/NOTE.md --model M`.
`??0AIMoveAndTightenState@@QAE@PAVStateMachine@@PBD@Z` (retail 0x0017F3F0,
`game/GameEngine/Source/Common/BfmeStateBC.cpp`) landed this way; the evidence
file is `identity_evidence/aimoveandtightenstate-named-ctor.md`.

**The `ilt_guard` pre-commit hook fires on any changed name**, so a rename has
to be tested with `tools/ilt_oracle.py check NAME 0xRVA` first. It is worth the
30 seconds: for 0x0017F3F0 only
`??0AIMoveAndTightenState@@QAE@PAVStateMachine@@PBD@Z` is CONFIRMED, and the
whole `PAX`/`PAXPBD`/by-value-`AsciiString` family is CONTRADICTED. For
0x000023A1 it confirms `??0TransportContain@@QAE@PAVThing@@PBVModuleData@@@Z`
and contradicts **every** `SiegeEngineContainBase` constructor spelling -- which
is exactly why recipe 1 must use an inline forwarder rather than a declared
constructor.

## Recipe 3: keep the retired spelling in the emitting unit's comment

`repair_queue.py pass-test` locates the unit by grepping the decorated name
first and the identifiers inside it second. `??_7BfmeStateBC@@6B@` locates
fine (one unit spells `BfmeStateBC`); `??_7X@@6BObjectModule@@@` does not,
because dozens of units spell `ObjectModule` and `X`. Leaving the full retired
decorated name in a comment of the **emitting** unit makes the tool build the
right unit; a comment in a different unit is a false green.

Two rows in this list cannot be located at all (`0x010AEFC4`, `0x010A1DE4`
family): the tool answers "no source spells" or picks a unit that merely shares
a token. Verify the emitter yourself with `build.py` plus
`strings build/match/<unit>.obj | rg '<Class>@@6B'` before believing a green.

## Still open, with the exact blocker

All thirteen remaining rows share one blocker: **`dir32_addresses.csv` holds an
address-derived placeholder or a different class at the address**, so making
the source reference it means either asserting a placeholder identity or
re-recording the address (a full-gate `dir32_record.py` proposal).

- `0x0109B828,??_7TurretStateMachine@@6B@` -- recorded
  `??_7Rva0018C2D0TailDtor@@6B@`. Placeholder vs. the real EA class name; 15
  units spell `TurretStateMachine`.
- `0x010A2580,??_7BridgeBehaviorInterface@@6B@` -- recorded
  `??_7Rva001F1F20@@6B@`; same shape, 18 units.
- `0x010AE8E0,??_7HordeContainEleventhBase@@6B@` -- recorded
  `??_7Rva002321A0@@6B@`; the standalone class table is recorded nowhere, 5
  units (`HordeContain*`, `AODHordeContain*`) spell the class.
- `0x010B7C6C,??_7SpecialPowerUpdateInterface@@6B@` -- recorded
  `??_7Rva0026A700@@6B@` plus `_SpecialAbilityUpdateBase_vtbl20`.
- `0x010A7348,??_7BodyModuleInterface@@6B@` -- recorded
  `??_7BfmeDamageModuleInterface@@6B@ (+2 more)`; 125 units spell the
  interface.
- `0x010A7718 / 0x010A77E8 / 0x010A78B0` (`??_7ActiveBody@@6BBodyModuleInterface@@@`,
  `...@@6BBehaviorModuleInterface@@@`, `...@@6BObjectModule@@@`) -- recorded
  `??_7Rva0020F8E0Owner@@6B@`, `...@@6BRva0020F8E0_Iface1@@@`,
  `...@@6BRva0020F8E0_DeepBase@@@`; the placeholder class would have to replace
  `ActiveBody` everywhere.
- `0x0109D860,?TheFieldParse@?1??getFieldParse@LocomotorTemplate@@...@4QBU3@B`
  -- recorded `?g_0109D860@@3PADA`, a **different type** (pointer datum, not a
  `const FieldParse[]`): the local static cannot spell it.
- `0x0109DEF0,??_7Locomotor@@6B@` -- recorded `_bfmeVftTH`, an `extern "C"`
  datum; a C++ class cannot emit that spelling, and 279 units spell
  `Locomotor`.
- `0x010A4210,??_7GateOpenAndCloseBehaviorModuleData@@6B@` -- recorded
  `??_7GateProxyBehaviorModuleData@@6B@`. Both are plausible EA names and both
  families exist in this tree (`GateOpenAndCloseBehavior*` units and
  `GateProxyBehaviorModuleDataDeletingDestructor.cpp`); 9 matched rows carry
  the current spelling. This is a naming-lane decision, not a dir32 repair.
- `0x010A1DE4 / 0x010A1E00` (`??_7?$BezierProjectileBehaviorSecondaryBase@$01@@6B@`,
  `...@$00@@6B@`) -- 0x010A1DE4 already carries eight recorded names, one of
  them the template `??_7?$BfmeBasePB@$00@@6B@`; 0x010A1E00 carries
  `??_7Rva001EF4F0@@6B@`. Closing them means giving the two identical
  interface slots two different identities, one of them a placeholder.
- `0x010A8E18,??_7PorcupineFormationBodyModule@@6B@` -- recorded
  `??_7PorcupineFormationBodyModule@@6BBodyModuleInterface@@@`. Retail's store
  at +0x2B points at the *interface* table, so retail's first vptr belongs to
  `BodyModuleInterface` while this unit's primary base is `BehaviorModule`;
  reordering the bases moves every member offset, and inserting a level only
  adds a store retail does not have. It needs the class layout reconciled
  against `class_contract.py`, not a rename.
- `0x010BAD08,??_7AttributeModifierAuraUpdate@@6B@` -- recorded
  `??_7AttributeModifierAuraUpdate@@6BAttributeModifierAuraUpdateInterface@@@`.
  The unit already declares that interface as a base; the same layout-order
  blocker as Porcupine (`UpdateModule` is primary here, the interface is not).
- `0x010BBE90,??_7BattlePlanUpdate@@6BSpecialPowerUpdateInterface@@@` -- recorded
  `??_7BattlePlanUpdate@@6BBattlePlanUpdateSecondaryBase@@@`. Naming the level
  `BattlePlanUpdateSecondaryBase` (measured) makes the ctor store that level's
  **own** table at 0x010B7C6C, which the record answers with
  `??_7Rva0026A700@@6B@`: the two rows are one decision about a class whose
  name the ledger only has a placeholder for. Banked together with
  `0x010B7C6C` on purpose.

## Tooling note for the next agent

`git pull --rebase` while other lanes delete **adjacent** baseline lines
conflicts on the whole region even though both sides only deleted their own
line. Resolution: delete both lines, drop the markers, `git add`, `git rebase
--continue`; the pre-commit hook then re-runs `check_csv` and the pin delta.
A rebase rejected by the pre-commit message hook needs the
`Verifier-Change:` trailer for every `body_guard_baseline.csv` deletion.
