# Finish tier, second pass: one technique landed, two knots closed

2026-12-01, squad15 (deepseek-v4-1-flash). Read with
`20261130-finish-tier-landing-gates.md` (the six byte-EXACT stashes) and
`20261201-dir32-name-ownership-recipes.md` (the two dir32 families).

`next_work.py --tier finish` now answers **"No near-landed body candidates
remain"**, and `list_naked_candidates.py game` answers **"POOL EXHAUSTED: every
candidate here has been attempted before"** for 42 candidates. Both cheap lanes
are empty: everything left is a named wall below, a multi-hour reconstruction,
or a ledger change that the guards refuse. Do not re-derive these.

## 1. Landed: an empty derived layer carries a recorded base name (7 dir32 rows)

Committed c42948d1f8. `BoxEmissionVolumeModuleCtor.cpp`,
`CylinderEmissionVolumeModuleCtor.cpp` and `EmissionVelocityModuleCtors.cpp`
spelled their module secondary tables `??_7<module>@@6BBfmeHolderCU@@@` while
`dir32_addresses.csv` records `??_7<module>@@6BT1A1_005DD290@@@`. Renaming
`BfmeHolderCU` is impossible (the matched `??0BfmeHolderCU` body at 0x005DD290
must keep that spelling, and a second identity on one address is refused), so
the layer is inserted *under* it:

```cpp
class T1A1_005DD290 : public BfmeHolderCU
{
public:
    T1A1_005DD290( BfmeListCU **list, void *module_template )
        : BfmeHolderCU( list, module_template ) {}
};
template <int Category> class DefaultParticleModule
    : public T1A1_005DD290, ...   // was: public BfmeHolderCU
```

Bytes do not move (the base ctor call is still `??0BfmeHolderCU`), the emitted
base-subobject vftable is renamed to the recorded name, and the seven baseline
rows are deleted. Verification that took two minutes:

```
python3 tools/build.py <TU>            # Functions OK, DIR32 OK, body guard 0 findings
strings build/match/<mangled TU>.obj | grep T1A1_005DD290   # the name really is emitted
```

**Prerequisite, measured:** the row can only be deleted if *every* TU that
emits that base name has the layer. `grep -rn "class BfmeHolderCU" game/` gives
the whole set; for the FXParticleSystem modules only Box, Cylinder and
EmissionVelocity had `BfmeHolderCU` as the `DefaultParticleModule<N>` base -
every other module TU (Line, Sphere, Point, Lightning) already spells its base
`T1A1_005DD290` directly, so they emit the recorded name and need no change.
The same trick was tried and **reverted** for `TerrainCollisionModuleCtor.cpp`,
`DefaultModule2CtorThunk.cpp` and `LifeEventModuleCtor005FC920.cpp`: their dir32
records hold `...6BBfmeHolderCU@@@` themselves, so the layer there is churn.
`LightningDrawModuleCtor005F4E90.cpp` has a `novtable` class, emits no vftable,
and gains nothing.

Left in the baseline, deliberately: `0x0111182C ??_7U1Ctor_005E3300@@6BBfmeHolderCU@@@`
and `0x01111994 ??_7T1Derived_005E38E0@@6BBfmeHolderCU@@@`. Those are Common-TU
stand-in classes carved onto the *same* addresses as the particle-module
tables; no rename can satisfy two class identities at one address (family 2).

## 2. Closed: the GdElemSlot ctor half - the oracle contradicts it

`20261201-dir32-name-ownership-recipes.md` family 2 proposed unblocking
`0x00436E7B` by landing a matched body there. Done (commit 24a5a2ccd0:
`?j_00036E7B@@YAXXZ`, 5 B, `e9 c0 c5 04 00` -> `?get@Rva00083440Self@@QAEPAXXZ`,
authored in `RvaShard2TailThunks.cpp`, gen_small row retired). It does **not**
unblock the rename, for two independent reasons:

* `dir32_identities()` (tools/build.py) builds its address map from
  `dir32_addresses.csv` and `data_rows.csv` only. An authored *function* row
  does not enter it, so the refusal message for
  `??0GdElemSlot@@QAE@XZ @ 0x00436E7B` is unchanged ("nothing in the ledger
  owns ..."). Pinning the ctor name is the only route, and
* `ilt_oracle.py check '??0GdElemSlot@@QAE@XZ' 0x00036E7B` answers
  **CONTRADICTED p_false=3.26e-04** (the slot's jmp reaches 0x00083440, the
  ctor's own slots are 26486-26490). `ilt_guard` blocks new contradicted pins.

So renaming `BfmeGdElem36` -> `GdElemSlot` in `GlobalDataConstructor.cpp` fixes
the destructor row (0x004128FA) and *creates* a refusal for the constructor row
(0x00436E7B). A class has one name; the pair cannot be closed this way. Same
verdict for every "already recorded as NAME (+N more)" row whose unit emits a
folded pair: only real ledger ownership of the unowned half closes them.

## 3. Recipe: gen_small thunk -> authored row (and its one trap)

`RvaShard2TailThunks.cpp` is the home for incremental-link tail thunks:
`extern void rva<rva>Target(void);` + `/alternatename` to the matched
destination + `void j_<rva>(void) { rva<rva>Target(); }` (the call becomes the
same 5-byte `jmp`). Two things the notes do not say:

* the forwarder needs its own `symbols.csv` pin **at the destination rva**,
  exactly like the other 47 rows, or the byte gate reports
  `unresolved call(s): ?rva<rva>Target@@YAXXZ`;
* `add_match.py ... --replace-rva <rva>` is the way to retire the
  `game/gen_small/gthunks_*.cpp` row: the address, not the name, is the key,
  and the scaffold placeholder is recorded in `deleted_rows.csv`.

Marginal value, though: all 42841 gen_small rows are already *matched* (the
dump is the retail bytes and the `?b_`/`target=` note proves the route), so the
gain is authorship, not coverage.

## 4. Still walled, with the fresh numbers

| bank | status after this pass |
|---|---|
| `0x003492a0` `??1ScriptEngine@@UAE@XZ` 928 B | EXACT 928/928 **only** with the 0x012F0754 node pointer file-static. Landing = one TU holding both users (this dtor and the matched `0x00339A80` sink), the `data_rows.csv` row at 0x012F0754 deleted, and ~12 opaque member-dtor/holder names pinned. The member-dtor routes are `?j_` gen thunks only (ILTs 0x35D5 0x3A44 0x5A56 0xCE50 0xD152 0x191AF 0x1CD7D 0x2240D 0x4772B 0x1900B), and the holder is `?TheBfmeObject_00C6FE50@@3VGen_00C6FE50Target@@A` (0x012F0770, +8 = sink). Logged as `blocker=callee`. |
| `0x001fb5d0` `??0FireWeaponWhenDamagedBehavior@@...` 652 B | EXACT, but five secondary vtables resolve onto `??_7MobMemberSlavedUpdate@@6B<base>@@@` - a carve-identity conflict, untouched by the recipe above. |
| `0x006adae0` 458 B | needs 0x0069D620 in-TU (13 B off) plus 0x0069DBE0 re-homed. |
| `0x0035dd40` / `0x0035df10` | private helper `?rvaUniqueName0035a060/0035a2a0` - a pin cannot fix it (see the 20261130 note). |
| `0x00077a90` 373 B | needs two inline-asm marker blocks; `/Od /Ob0` bank. |
| 6 named market walls | unchanged; no dependency moved this pass. |
