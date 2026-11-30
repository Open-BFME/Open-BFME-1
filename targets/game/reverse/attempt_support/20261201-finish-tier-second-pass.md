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

## 5. 0x003492A0 update: the byte gate now PASSES; 11 DIR32 identities remain

`targets/game/reverse/attempts/0x003492a0.cpp` is the working source.
Measured 2026-12-01: `add_match.py '??1ScriptEngine@@UAE@XZ' 0x003492A0 928 ...`
prints **Functions: OK 1/1** (928/928 bytes, zero non-relocation differences)
with the node at 0x012F0754 file-static and eleven `symbols.csv` pins. Two things
that were not obvious from the bank:

* `/alternatename` does NOT resolve a call for the byte gate. `build.py` resolves
  a REL32 only through `symbol_map`, i.e. `symbols.csv` pins; an alias is
  link-time only (`tools/alias_guard.py` judges it, `build.py` never reads it).
* the twelve call sites land on retail's incremental-link **thunks**, not bodies.
  Read them out of the retail bytes at the row (call offset + 5 + rel32):
  +0x6a 0x0002842F, +0xc5 0x0000CE50, +0x10e 0x0004772B, +0x120 0x0002240D,
  +0x20b and +0x22e 0x000191AF, +0x28c 0x000035D5, +0x2c9 0x00014047,
  +0x2d9 0x0000D152, +0x2e9 0x0001CD7D, +0x2f9 0x00005A56, +0x309 0x00003A44.
  Thunk destinations, for identity work: 0x7367E0 ??1BfmeDualVtableReleaseDtor,
  0x748430 ?d_00348430, 0x743CD0 ??1?$vector@UNamedReveal@@,
  0x73D100 ?clear@?$_List_base@UGen_t_0033d100_p16cd@@, 0x73D0B0 ...p8cd,
  0x743BB0 ??1?$vector@UGen_t_00343bb0_p8cd@@, 0x477FC0 and 0x7417A0/0x7416C0/
  0x7415E0/0x741500 _Rb_tree destructors.

The eleven pins (name, address) that make the byte gate green are exactly the
`??1Rva003492A0*`, `??1ScienceVec`, `??1ObjectTypeCount`,
`??1?$list@UAsciiStringObjectID...`, `?clear@?$_List_base@UAsciiString*...` and
`?reset@ScriptEngine` spellings pinned at those thunk addresses.

What still refuses the row (11 DIR32 findings, all identity, none byte):

| finding | recorded identity at that address | route |
|---|---|---|
| `?g_rva012F0770Holder@@3VRva003492A0Holder@@A` at 0x012F0770 (x4) | `?TheBfmeObject_00C6FE50@@3VGen_00C6FE50Target@@A` | spell the holder **global** that name |
| `??_7Rva003492A0Holder@@6B@` at 0x010E7530 | `??_7BfmeDualVtableReleaseDtor@@6B@` | the installed vtable must be that class's |
| `??1ScienceVec@@QAE@XZ` at 0x00405277 | nothing owns it | multi-pin the destination beside the thunk pin |
| `??1ObjectTypeCount@@QAE@XZ` at 0x0041AF00 | nothing owns it | same |
| `??1?$list@UAsciiStringObjectID...@@QAE@XZ` at 0x004183BD (x4) | nothing owns it | same |

The global and vtable rows point in opposite directions (the recorded global's
type is `Gen_00C6FE50Target`, the recorded vtable's class is
`BfmeDualVtableReleaseDtor`), so the last mile is a two-name model like
`Rva00339A80ParticleSystemSinkStart.cpp`: a POD `Gen_00C6FE50Target` for the
storage name plus an `__identifier("??_7BfmeDualVtableReleaseDtor@@6B@")`
vtable store. Do NOT re-measure the body; it is done.

## 6. 0x003492A0 LANDED: ??1ScriptEngine@@UAE@XZ, 928/928, 2026-12-01

Section 5's last mile is done. `add_match.py '??1ScriptEngine@@UAE@XZ' 0x003492A0
928 game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngineDtor.cpp
--replace-rva 0x003492A0` prints Functions OK 1/1, DIR32 addresses OK (23
references), Body guard OK and the row is live; the gen-dump row
`?d_003492a0@@YAXXZ` retires into `deleted_rows.csv` and the banked stash
`attempts/0x003492a0.cpp` becomes this source. What section 5 did not have:

* **the holder is the ledger's two names, and the call is not a destructor.**
  The storage stays `extern Gen_00C6FE50Target TheBfmeObject_00C6FE50;` (matched
  data row, 0x012F0770) and its first dword is installed from
  `extern "C" unsigned char __identifier("??_7BfmeDualVtableReleaseDtor@@6B@")[]`
  so +0x51 stores the recorded vtable name, not a vtable this TU invents. The
  call at +0x69 is `?bfmeForward@Gen_00C6FE50Target@@QAEXXZ`, which the ledger
  already pins at 0x0002842F (the singleton forwarder at 0x00C6FE50 tail-jumps to
  it), so `released.bfmeForward()` reproduces the bytes with NO new pin. Reading
  it as a destructor forces a new name onto a body that already carries one.
* **four member types are the retail STL instantiations, not stand-ins.**
  `??1?$vector@W4ScienceType@@...`, `??1?$vector@UNamedReveal@@...`,
  the `_Rb_tree<AsciiString, pair<const AsciiString,bool>,...>` dtor and
  `??1?$list@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@...` are all CONFIRMED by
  `tools/ilt_oracle.py check` at their slots and already matched in the ledger,
  so `_STL::vector<ScienceType>`, `_STL::vector<NamedReveal>`,
  `_STL::map<AsciiString, bool>` and `_STL::list<_STL::pair<AsciiString, ObjectID> >`
  emit the right calls and need no pins at all. All are 12-byte containers, so
  every member offset after +0x16070 is unchanged.
* **symbols.csv pins are RVAs, not VAs**, and only nine remain (the six opaque
  member dtors at 0x000035D5/0x0000D152/0x0001CD7D/0x00005A56/0x00003A44, the
  object-count vector push at 0x0001AF00, `?reset@ScriptEngine@@UAEXXZ` at
  0x0000CE50 and the two unidentified pair-list clears at 0x0002240D/0x000191AF).
  A pin written as a VA (0x00405277) resolves to 0x805277 and the DIR32 check
  answers "a function the ledger places elsewhere"; `callee_twin` follows the
  pin's thunk, so a body pin also covers a `push` of the thunk address.
* three ZH type names stay retired rather than adopted
  (`Rva003492A0NameValue`, `Rva003492A0NameCoord`, `Rva003492A0Member170E0`);
  evidence and the three name_corrections entries are in
  `identity_evidence/003492a0-scriptengine-dtor-member-types.md`.
* a `_STL::` TU needs the `// stlport` marker on line 2 of the source (the
  build's include set) and `#define _STLP_NO_EXCEPTIONS 1` before `<list>`.
