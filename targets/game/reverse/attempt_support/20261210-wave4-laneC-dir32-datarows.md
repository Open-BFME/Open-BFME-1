# Wave 4 lane C: the dir32 "nothing in the ledger owns 0xADDR" data rows

Date: 2026-12-10. Model deepseek-v4-1-flash-1017.
Slice: `build/dispatch100/wave4/laneC-items.txt`, 24 rows. State after this run:

- **already closed on master:** `0x010E84E4` — no baseline line left, and
  `Rva00350F50ParserRegistrationCtor.cpp:18` already spells
  `extern "C" int g_Va010E84E4[]`.
- **landed (7 rows, 2 commits):** the six `HordeGarrisonContain` subobject
  tables (`d95646edde`) and `_g_010E8538` (`9ac05e25cd`).
- **blocked (16 rows):** two families, both structural, below.

## What actually closes a row of this shape

Only three things can make `unrecorded_dir32_problem` return `None`
(`tools/build.py:3636`), and for a compiler-generated vtable two of them are
closed:

1. **A data row** (`data_rows.csv`) — refused: `add_data_match.py` answers
   *"`??_7X@@6B<base>@@@` cannot be named from its TU"*, because
   `data_rows.symbol_size` proves a size with a `sizeof` probe and a vtable has
   no C++ spelling. `--size` does not help; it only disambiguates proven sizes.
2. **A `dir32_addresses.csv` line** — refused: `dir32_record_guard` re-runs
   `unrecorded_dir32_problem` on every added line, so a name no other identity
   backs can never be recorded; `dir32_record.py record` additionally needs the
   full gate's proposal. This is the blocker the wave-3 lane-J and wave-4 lane-A
   notes both ended on.
3. **An address-carrying name** (`ENCODED_ADDRESS_RE`) — works, and is what
   landed here, but only where the *same class name does not also name a second
   retail address*.

## Landed: an address name per subobject

`HordeGarrisonContainCtor.cpp` reproduced retail's nine stores byte-exactly but
the six tables are unowned. Its bases were private stand-in classes
(`OpenContainPrimaryBase`, `template<int> OpenContainSecondaryBase`,
`OpenContainWideSecondaryBase`), and no other derived class in that TU uses
them, so each one can carry the address its own store proves
(`dis_retail 0x00248F90`: `+0x00 0x010AFDC0`, `+0x0c 0x010AFCF8`,
`+0x10 0x010AFCE8`, `+0x20 0x010AFB40`, `+0x24 0x010AFB24`, `+0x28 0x010AFB20`,
`+0x2c 0x010AFB10`, `+0x30 0x010AFAD4`, `+0x34 0x010AFAC4`). Layout and store
order are unchanged, so the constructor still matches and the DIR32 gate now
resolves every store. Three sibling lines (`0x010AFAC4`, `0x010AFAD4`,
`0x010AFB10`) closed with the same edit and were verified by pass-test too.

`_g_010E8538` (`Rva00352810ParserRegistrationCtor.cpp`) is the same idea one
step down: `g_010E8538` -> `g_Va010E8538`, the recipe `d542c5c8e4` and
`1a746b8486` used.

Two things cost time and are worth knowing:

- `repair_queue.py pass-test` locates the emitter by grepping the decorated
  name; keep the retired spelling in a comment of the emitting unit or it
  answers *"no source spells X"*.
- A baseline deletion needs a `Verifier-Change:` trailer in the message, or the
  commit-msg hook refuses it.

## Blocked A: one class name, two retail addresses

`ProneUpdateConstructor.cpp` was renamed, built and refused; this is the
measured shape of the family:

    DIR32 addresses: FAIL 2 reference(s) to a name dir32_addresses.csv does not
    record and no ledger identity backs
      ??0ProneUpdate@@QAEPAVThing... +0x17: ??_7BehaviorModuleInterfaceRva010C1330@@6B@:
        retail 0x0109C9D0 is already recorded as ??_7ALU_Iface1@@6B@ (+52 more)
      ??0ProneUpdate@@QAEPAVThing... +0x1e: ??_7UpdateModuleInterfaceRva010C1324@@6B@:
        retail 0x0109CBA0 is already recorded as ??_7ALU_Iface2@@6B@ (+41 more)

The interface class yields two tables: its own, recorded at 0x0109C9D0 /
0x0109CBA0, and the derived class's subobject table. One name cannot encode both
addresses, so the rename trades the finding for a worse one. Rows:

- `0x010BAFA0 ??_7AttributeModifierAuraUpdate@@6BPB_Iface2@@@` — `PB_Iface2`'s
  own table is recorded at 0x0109CBA0, and
  `??_7UpdateModule@@6BPB_Iface2@@@` at 0x0109CBAC is recorded too.
- `0x010BAFB0 ??_7AttributeModifierAuraUpdate@@6BPB_Iface1@@@` — 0x0109C9D0 and
  `??_7UpdateModule@@6BPB_Iface1@@@` at 0x0109CCD0.
- `0x010BB074 ??_7AttributeModifierAuraUpdate@@6BPB_DeepBase@@@` — same, plus
  `PB_DeepBase`'s constructor is the shared ObjectModule call.
- `0x010C1324 ??_7ProneUpdate@@6BUpdateModuleInterface@@@` — measured above.
- `0x010C1330 ??_7ProneUpdate@@6BBehaviorModuleInterface@@@` — measured above.
- `0x010C13F4 ??_7ProneUpdate@@6BObjectModule@@@` — `??0ObjectModule@@QAE@PAVThing@@PBVModuleData@@@Z`
  is pinned in `symbols.csv:3409`; the class name is load-bearing for that pin
  as well as for the 0x0109CD94 standalone table.

## Blocked B: the base is a shipped EA class with a pinned constructor

`Snapshot`, `SubsystemInterface`, `Thing`, `ObjectModule` are real names owned by
`game/GameEngine/Include/...`, and their constructors are pinned
(`??0SubsystemInterface@@QAE@XZ` at `symbols.csv:3957`). Renaming the class
renames the pinned constructor, so the scoped build loses the callee. There is
no honest address name for a class whose name is already correct:

- `0x010E7A18 ??_7ScriptEngine@@6BSnapshot@@@`, `0x010E7A30 …6BSubsystemInterface@@@`
- `0x010EDBC8 ??_7LivingWorldLogic@@6BSnapshot@@@`, `0x010EDBDC …6BSubsystemInterface@@@`
- `0x010F37DC ??_7GameClient@@6BSnapshot@@@`, `0x010F37F0 …6BSubsystemInterface@@@`
- `0x010F5B24 ??_7InGameUI@@6BSnapshot@@@`
- `0x010F154C ??_7Drawable@@6BSnapshot@@@` (`DrawableDestructor.cpp` includes
  `snapshot.h`, so the class is the header's).
- `0x010F1560 ??_7Drawable@@6BThing@@@` and
  `0x010F1560 ??_7Drawable@@6BGen_dtor_00132940@@@` — one retail table, two
  spellings from two TUs. `Gen_dtor_00132940` is Thing's address-named deleting
  destructor (0x00132940), so `DrawableDestructor.cpp`'s primary base *is* Thing.
  Both rows stay open until something owns 0x010F1560; the only clean edit is to
  make that unit spell `Thing`, which removes one of the two spellings, not the
  unowned address.

## Leads

- The whole family closes the day a ledger identity owns each address. Two
  routes exist and neither is per-commit: a full-gate `dir32_record.py record`
  (needs `propose_dir32_addresses`, 40-60 min) or any data row owning the VA.
- `0x010F1560` is a pure dedup win: teach `DrawableDestructor.cpp` to say
  `Thing` and one of its two lines goes away with no new unowned name.
- The `??_7ALU_*` spellings in `dir32_addresses.csv` show what a *per-class*
  base-name convention looks like (`ALU_UpdateModule@@6BALU_Iface1@@@`); a new
  module class should adopt it from the start so its tables can be recorded.
