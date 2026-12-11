# Lane A, wave 10 round 2 -- the dir32 "already recorded as" rows: 12 closed, four measured traps, and the families left

Lane A of dispatch wave 10 round 2, model `deepseek-v4-1-flash-1017`. Queue:
`build/dispatch100/wave10/laneA-dir32-recorded.txt`, 93 `body_guard_baseline.csv`
lines that all read "retail 0xRVA is already recorded as `<name>`; reference that
name, not a new one". Round 1 closed 13, another lane closed 1 in parallel, so 80
were open when this round started and 67 are still open.

Read first: `20261211-laneF-wave9r5-dir32-adopt-owner.md` (the adopt-the-owner
recipe and the encoded-address traps) and `20261211-laneE-wave10-dir32-unowned.md`
(the `?dup_` wall and the `??_7<Class>@@6BSnapshot@@@` trap).

## 1. What closes a row, measured

Every close this round is one recipe: the emitter has a *private class view* whose
implicit vtable is the debt, and the ledger already owns that address. So

```cpp
// retired debt: ??_7Mine@@6B@ replaced with ??_7Theirs@@6B@
extern "C" void *__identifier("??_7Theirs@@6B@")[];
class __declspec(novtable) Mine : public Base
{
public:
    Mine(...) { *(volatile void **)this = (void *)__identifier("??_7Theirs@@6B@"); ... }
};
```

`novtable` suppresses the private table, the store names the recorded one, and a
DIR32 operand is masked -- so the bodies keep their bytes. When the recorded
owner is a *scalar* (`?g_target_XXXX@@3HA`, `?g_010956C4@@3PAPBXA`) the datum is
declared with its own decoration and its address taken; a `void *[]` spelling of
a scalar owner decorates as `@@3PAHA` and is refused.

## 2. Twelve rows closed (8 commits)

| row | how |
| --- | --- |
| 0x010C94C8 `??_7SupplyTruckBusyState@@6B@` | stamp `??_7Rva002C62D0State@@6B@` |
| 0x010C9538 `??_7SupplyTruckIdleState@@6B@` | stamp `??_7Rva002C63A0State@@6B@` |
| 0x010956C4 `??_7PartitionFilter010956C4@@6B@` | stamp the scalar `?g_010956C4@@3PAPBXA` |
| 0x01095734 `??_7PartitionFilter01095734@@6B@` | stamp `??_7Rva0014A580FunctorValueWrapper@@6B@` |
| 0x011060C0 `??_7FunctorWrapper011060C0@@6B@` | stamp `??_7Rva0051BDE0FunctorSingleWrapper@@6B@`, from the *base* ctor |
| 0x010C995C `??_7RootFilter0041E9E0@@6B@` | stamp the scalar `?g_target_002C74F0@@3HA` |
| 0x012D5298 x3 | dead lines: the three spellings survive only as `#define` aliases |
| 0x01095FBC `??_7PartitionFilterIsFlying@@6B@` | stamp the scalar `?g_target_0015B910@@3HA` |
| 0x010860B0 `??_7Rva000FBDC0Filter@@6B@` | stamp `?g_target_000FBDC0@@3HA` in both views |
| 0x01097144 `??_7PartitionFilterSamePlayer@@6B@` | stamp `??_7Rva0016A9F0FunctorValueWrapper@@6B@` in both views |

## 3. Four traps the recipe hits, all measured this round

### 3a. The store position is part of the match -- a mem-initializer list is wrong

`AIRva0014DAB0AreaEnemy.cpp`: with the members in the mem-initializer list the
stamp lands *after* `m_obj`, and the 1122-byte body fails at 1/1. Retail stores
the vptr after the base ctor's `m_next = 0` and *before* the member stores.
Moving the member assignments into the body after the stamp is byte-identical.
Same finding in `DozerPrimaryIdleState_update.cpp` / `SpecialAbilityUpdate_finishAbility.cpp`.

### 3b. When the member has no default ctor, stamp from the base constructor

`AptLoadScreen.cpp`'s wrapper stores `m_binding(binding)` in the initializer list
and `FunctorBindingSingle` has no default ctor, so 3a's fix does not compile.
There the head class grew a second constructor taking the vtable
(`FunctorWrapperHead(void *vtable) : m_refCount(0) { *(volatile void**)this = vtable; }`)
and the wrapper passes the recorded table through its initializer list. That
reproduces retail's `refcount = 0 / vptr / binding copy` order exactly.

### 3c. `novtable` can delete a *matched* row

`Rva0078CFB0SentenceHolder.cpp`: after novtabling both classes the
`??_GRva0078CFB0SentenceHolder@@UAEPAXI@Z` row at 0x0078D240 is no longer
emitted ("symbol not found in object"). A scalar-deleting destructor needs the
vtable to reseat. Check the TU for a `??_G`/`??_E` row before suppressing a
table.

### 3d. A plain data store is not a vptr store: the scheduler moves it

`PlayerConstructor.cpp` (rows 0x01083CFC / 0x01083D34): retail's members are
`?R2Data01083CFC@@3HA` / `?Gen01083D34@@3HA` *data pointers*, not vptrs -- the
out-of-line twins in `R2ZeroingConstructors.cpp` / `R3ScalarFieldConstructors.cpp`
already store them that way, and both `Rva000CBA50` / `Rva000CBAF0` are modelled
here with a fabricated `BfmeBaseVUQ` virtual base. Rewriting them as data stores
keeps the immediate but the compiler sinks the store past the next subobject's
prologue: the 898-byte `Player::Player` then differs in 61 bytes from +172 on
(measured, twice; a `volatile` store does not help). The vptr form is emitted as
part of the subobject prologue, a data store is not. Banked, not forced.

### 3e. `?dup_` ties (wall A) re-measured on a new unit

`Rva001812B0AIHordeMachineCtor.cpp` (row 0x01097238): stamping the constructor
renumbers the unit's functlet tie and the scoped build fails 4/9 --
`?dup_00C06000`, `?dup_00C0600B`, `?dup_00C06016`, `?dup_00C06042`. Count `?dup_`
rows in the emitter before starting; this one has four.

## 4. What is left, by family (67 rows)

**Identity contradictions -- need a `one_identity.py` ruling, not a spelling.**
Each of these has two *matched* ledger rows for one address, so "reference the
recorded name" would over-claim whichever side is wrong:

- 0x010860C4 `??_7Rva000FC2E0Filter@@6B@` vs `??_7DecalMeshClass@@6B@`: the
  32-byte body at 0x000FC2E0 is rowed by `DecalMeshClass_ctor.cpp` *and*
  reconstructed as this filter's ctor here; `vtable_lookup.py 0x010860C4` shows a
  three-slot `[dtor, allow, getPlayerMask]` table, which is a filter shape, while
  the ctor's name is DecalMeshClass.
- 0x01095704 `??_7PartitionFilterRepulsor@@6B@` vs
  `??_7ParticleEmitterPrototypeClass@@6B@`: the matched 25-byte ctor at
  0x00149F90 (`part_ldr.cpp`) installs the same three-slot table, and slot 0
  routes to `??_GParticleEmitterPrototypeClass`.
- 0x01121AE8 `??_7GDIFileStream@@6B@` vs `??_7Gen_00749740@@6B@`: the latter's
  sole slot is its own matched body 0x00749760.
- 0x01115588 `??_7ASCB_Iface@@6B@` (secondary table) vs
  `??_7Rva00604B30@@6B@` (a *primary* table of another class).
- 0x01126D84 / 0x01126DA0 `??_7Rva0078CFB0SentenceHolder[Base]@@6B@` vs
  `??_7Gen0078D1C0[Base]@@6B@`. `Gen0078D1C0` is a real ledgered class with a
  matched ctor at 0x0078D1C0 and two matched hosts that embed it. The honest
  repair is to *adopt that class name here* and repoint
  `??1Rva0078CFB0SentenceHolder@@UAE@XZ` (0x0078CFB0) and its `??_G`
  (0x0078D240) with `add_match.py --replace-existing`; the alternative measured
  this round (novtable + two stamps) deletes the `??_G` row (3c).
- 0x0134B0E8 `?TheDX8MeshRenderer` -- unchanged from wave 9 round 5 (two owners,
  needs a maintainer ruling).

**Header / shim walls -- a source edit is a full gate.**
0x0133F49C, 0x01340100, 0x01340534, 0x01340564, 0x01340578, 0x01340600,
0x01340EC0, 0x01341150 are one class contract in `dx8wrapper.h`
(`?render_state_changed@DX8Wrapper@@2IA` is also the wave-9 §4a funclet-tie
dead end: rewriting `vertmaterial.cpp` fails 1/105). 0x0107F984
`??_7NameKeyGenerator@@6B@` is defined in
`inputs/reference/shims/namekeygenerator/Common/NameKeyGenerator.h`; 0x0107388B
`?TheNullChr@?1??str@?$StringBase@D@@...` lives in
`WWLib/string_base.h` and is a function-local static; 0x0112EB34
`??_7_Locale_impl@_STL@@6B@` comes from the STLport headers.

**Cannot be touched from this lane at all.** 0x013436B8
`?_QuadVertexLocationOrientationTable@PointGroupClass@@0PAY03VVector3@@A`: the
recorded owner is the `@@2` (static-member) spelling and the `@@0` spelling
belongs to a C++ unit that does not exist yet; the locator resolves to
`game/gen_asm/d_009148c0.asm`, which may not be edited. Round 1 already declined
this one for the same reason. 0x012F0054 `?$S198@?1??getClassMemoryPool@...` is
a compiler-numbered static-init flag whose recorded twin is `?$S281@...` -- the
number tracks global-init order, so no source spelling can rename it.
0x012F0898 was measured dead in wave 9 §4b (a pointer-to-member view cannot be
cast like a pointer).

**Function-local statics (wave-10 lane E wall D, re-checked).** 0x0109D860
`?TheFieldParse@?1??getFieldParse@LocomotorTemplate@@...`, 0x012F7020
`?nk@?1??getModuleNameKey@BeaconClientUpdate@@...`, 0x012F7024 (its `??_B`
guard). `add_data_match` cannot row a `@1??` function-local form and the
recorded owners are different locals of another unit.

**Primary-vs-secondary families -- every private view must move together.**
These are `??_7<Class>@@6B@` references whose recorded owner is a secondary table
of a *bigger* class (or vice versa), so one view's stamp is not enough and a
single-unit `pass-test` is a false green. Unit counts are `class X` definitions
under `game/`:

| row | recorded owner | views |
| --- | --- | --- |
| 0x010A7718 / 0x010A77E8 / 0x010A78B0 `??_7ActiveBody@@6B{BodyModule,BehaviorModule,ObjectModule}@@@` | `??_7Rva0020F8E0Owner@@6B...` | 24 |
| 0x010A7348 `??_7BodyModuleInterface@@6B@` | `??_7BfmeDamageModuleInterface@@6B@` (+2) | 94 |
| 0x010A8E18 `??_7PorcupineFormationBodyModule@@6B@` | `??_7PorcupineFormationBodyModule@@6BBodyModuleInterface@@@` | 5 |
| 0x010B7C6C `??_7SpecialPowerUpdateInterface@@6B@` | `??_7Rva0026A700@@6B@` (+1) | 4 |
| 0x010BAD08 `??_7AttributeModifierAuraUpdate@@6B@` | `...@@6BAttributeModifierAuraUpdateInterface...` | 9 |
| 0x010BBE90 `??_7BattlePlanUpdate@@6BSpecialPowerUpdateInterface@@@` | `...@@6BBattlePlanUpdateSecondaryBase@@@` | 8 |
| 0x010C722C `??_7FoundationAIUpdateIface3@@6B@` | `??_7Rva002B9D50@@6B@` | 6 |
| 0x010C8E90 `??_7SupplyTruckAIUpdate@@6BRva010C8E90Base@@@` | `??_7SupplyTruckAIUpdate@@6B@` | 7 |
| 0x010C8E30 `??_7Rva010C8E90Base@@6B@` | `??_7BfmeWorkerInterfaceTail1@@6B@` (+1) | 1 (base of 6 in one class) |
| 0x010C9280 `??_7SupplyTruckStateMachine@@6B@` | `??_7Rva002C59E0TailDtor@@6B@` | 4 |
| 0x010EA21C / 0x010EA230 `??_7Gen_00378650@@6B{Snapshot,SubsystemInterface}@@@` | `...@@6BBfmeBaseQ@@@` / `...@@6BBfmeBaseP@@@` | 1, but the recorded names disagree about the base *names* |
| 0x010F7118 `??_7_bfme_AptGameWindow@@6BS4Owner@@@` | `...@@6BGen_dtor_004654c0Base@@@` | 35 |
| 0x010FB888 `??_7ControlBar@@6B@` | `??_7Rva0049DA40Object@@6B@` | 142 |
| 0x01111F04 / F18 / F1C `??_7GenY005E5D90@@6B...` | `??_7T1Derived_005E9540@@6BT1P2_005E9570@@@`, `??_7MidY005E5D90@@6B@`, `??_7GenY005E5D90@@6B@` | 1, but the model's base list disagrees with retail's table slots |
| 0x011229A0 `??_7LaserDrawInterface@@6B@` | `??_7Rva00756C70@@6B@` | 4 |
| 0x01126CCC `??_7Rva00789900Init@@6B@` | `?g_Rva00789900Table@@3PAPAXA` | 4; the table is *already* emitted as that data array by `Rva00789900Init.cpp`, so `Rva00789900Destructor.cpp`'s six-virtual view is the duplicate |
| 0x01127A48 `??_7AptPalantir@@6BSubsystemInterface@@@` | `??_7Rva0079D1D0AptPalantir@@6BSubsystemInterface@@@` | 60 |
| 0x011283AC `??_7ProjectedShadowManager@@6B@` | `??_7Rva007AE380Deleting@@6B@` (+1) | 9 |
| 0x011217A0 `??_7Rva00745B10Owner@@6BView@@@` | `...@@6BRva0045C1B0Base@@@` | 3; `Rva00745B10OwnerDestructor.cpp` already uses the recorded base name, and `View` is a real ledgered class (vtable 0x010F6940, slots matched), so the Constructor unit's `View` base is the odd view -- renaming it there means its ctor/dtor call symbols follow, which is a link question, not a byte question |
| 0x0109B828 `??_7TurretStateMachine@@6B@` | `??_7Rva0018C2D0TailDtor@@6B@` | 10 |
| 0x0109DEF0 `??_7Locomotor@@6B@` | `_bfmeVftTH` | 52 |
| 0x010A2580 `??_7BridgeBehaviorInterface@@6B@` | `??_7Rva001F1F20@@6B@` | 15 |
| 0x010A4210 `??_7GateOpenAndCloseBehaviorModuleData@@6B@` | `??_7GateProxyBehaviorModuleData@@6B@` | 4 |
| 0x010A1DE4 / 0x010A1E00 `??_7?$BezierProjectileBehaviorSecondaryBase@$01/$00@@6B@` | `??_7?$BfmeBasePB@$00@@6B@` (+7), `??_7Rva001EF4F0@@6B@` | template instantiations; the class name is a template argument, not a unit spelling |
| 0x0107F984 `??_7NameKeyGenerator@@6B@` | `??_7Rva0008FE00Owner@@6B@` | 193 declarations, definition in a shim header |
| 0x01083CFC / 0x01083D34 | `?R2Data01083CFC@@3HA` / `?Gen01083D34@@3HA` | see 3d |
| 0x01089644 `??_7Rva001129B0@@6BSubsystemInterface@@@` | `??_7BfmeOwnCE@@6BSubsystemInterface@@@` (+1) | class not defined in any unit (`??_7` only) |
| 0x01096650 `_bfmeVftAIHarvestMachine` | `??_7Rva0015F730TailDtor@@6B@` | the spelling is a hand-made `_bfmeVft` alias, not C++ |
| 0x010F0AE0 `??_9@$BBI@AE` | `??_7BfmeA1134@@6B@` (+1) | this is a *vcall thunk*, not a vtable |

**Remaining datum rows.** 0x004128FA `??1BfmeGdElem36` (emitter
`GlobalDataConstructor.cpp` carries 2 `?dup_` rows -- wall A),
0x0042A8E2 `??1Rva00386070` (`GameLogicConstructor.cpp`; the recorded owner is
the `Rva00386080` twin of an address-derived name), 0x004392AC (no emitter),
0x012F0770 (`?g_rva012F0770@@3VShellGameLoadScreen@@A` vs the 8-byte data row
`?TheBfmeObject_00C6FE50@@3VGen_00C6FE50Target@@A` in
`BfmeObject00C6FE50Data.cpp` -- two identities, adopt the data row's or rule),
0x012F0898 (wave-9 §4b dead), 0x01337A30 (`?g_pool01337A30` vs a 30-owner
address), 0x0134FB18 (`?g_bfmeRva0134FB18Static` vs
`?TheBfmeObject_0005C450@@3VGen_0005C450Target@@A`).

## 5. Leads for the next round

1. **Do the same-shape rows first.** The five closes in `PartitionFilter*` and
   the two scalar-`int` owners show the yield: a member-less filter with an
   empty inline ctor and a recorded owner closes in one 6-second build. Grep for
   `class PartitionFilter` derivations whose recorded owner is a `?g_target_*` or
   `?g_010*` scalar.
2. **Count the emitters before starting.** `rg -c '(class|struct)\s+<Class>\b'
   game/ --glob '*.cpp'` -- anything above 2 belongs in a batch where every view
   moves at once, and the commit body must say so.
3. **`add_match.py --replace-existing` is the tool for the 0x01126D84/0x01126DA0
   pair.** Adopting `Gen0078D1C0` for this class fixes both rows at once and
   retires a second identity; the novtable route was measured to break the `??_G`
   row (3c).
4. **0x01083CFC / 0x01083D34 need a shape lever, not a spelling**: the data-store
   form is the right model (`R2ZeroingConstructors.cpp` proves it) and the only
   difference is where the compiler schedules the store. `docs/shape_levers.md`
   has no entry for "vptr prologue versus data store in an inlined subobject
   ctor"; whoever lands it should add one.
5. Re-run the predicate before quoting this file: rows churn between rounds, and
   another lane deletes from the same baseline file.
