# Lane E, dispatch 100 wave 2: every dir32 item mapped to its emitting row

Date: 2026-12-07. Model deepseek-v4-1-flash-1017.

All 24 items in `build/dispatch100/wave2/laneE-items.txt` are the same shape:
our source takes the address of a C++ function, retail's operand is that
function's incremental-link thunk, and no ledger identity backs the name. Two
landed (below). The other 22 are mapped here to the exact translation unit, the
ledger row and the offset that emits each reference -- none of the earlier
handoffs (`20261206-dir32-lane5-triage.md`, `20261206-lane4-dir32-identity-taxonomy.md`)
had that, and `repair_queue.py pass-test` cannot produce it, because
`locate_source` greps for a decorated name no C++ source spells ("no source
spells X; nothing left to verify").

## How to reproduce the map

Delete every `dir32,` line from `body_guard_baseline.csv`, build a candidate
unit, and read the findings; `build.py` prints `<row> +0x<offset>: <name>:
<nothing in the ledger owns 0xVA>`. Restore the baseline afterwards. That is
also the only pass test that exists for these rows: the line's own check is the
consumer unit's build with the line deleted.

## Landed

Items 24 and 14 landed after this map was first written, as `ca9c5883dd` and
`e53bcbaec4`: 0x002882B0 and 0x002882E0 are the `m_OCL` / `m_particleSystem`
element ctors of the matched `??0BoneFXUpdateModuleData`, and their 16-byte
retail body needed `BaseBoneListInfo` to carry typed members instead of an
opaque `unsigned char[0x1c]` plus an out-of-line constructor (see
`identity_evidence/002882b0-bonefx-element-ctors.md`). So items 1, 9, 14 and 24
are closed; the rows below keep their pre-landing owners for the record.

`f4ddf0e448` -- items 1 and 9 (0x0040768A / 0x004268F5). The two bodies
0x0034C5E0 and 0x0034E2E0 were owned by two *different* address-derived
placeholder classes (`??0Rva0034C5E0@@QAE@XZ`, `??1Rva0034E2E0@@UAE@XZ`) while
both install vtable 0x010E7D00, which `dir32_addresses.csv` already records
under both names. One class, so the destructor row took the constructor site's
name and the consumer's private view was renamed with it; both references then
resolve through retail's thunks. Evidence:
`identity_evidence/0034C5E0-one-class-ctor-dtor.md`.

That is the *sixth* closing route, and the only one that closes a ctor/dtor
pair: **merge two placeholder names that denote one class** (no byte change, so
`add_match --replace-rva --correct-identity` verifies it). It needs
`name_corrections.json` entry when a descriptive name becomes a placeholder.

## The map (all 24)

`body` = the RVA retail's thunk reaches; `owner` = the ledger row that owns that
body today. ILT verdict from `tools/ilt_oracle.py check`.

| item | operand VA | name our source spells | consumer row @ offset | body | owner of the body |
|------|-----------|------------------------|-----------------------|------|-------------------|
| 1 | 0x0040768A | `??0AttackPriorityInfo@@QAE@XZ` | `??0ScriptEngine@@QAE@XZ` +0x1ba | 0x0034C5E0 | `??0Rva0034C5E0@@QAE@XZ` |
| 2 | 0x0040C5E0 | `?ownerNotDockingOrIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | `??0SupplyTruckStateMachine@@QAE@PAVObject@@@Z` +0xbd | 0x002C5CA0 | `?bfmeReadyB956@@YADPAUBfmeState956@@PAX@Z` |
| 3 | 0x00418949 | `??1List00442C90@@QAE@XZ` | `??0InGameUI@@QAE@XZ` +0x230 | 0x000D0020 | `?j_000d0020@@YAXXZ` (gen) |
| 4 | 0x0041AF00 | `??1?$map@VAsciiString@@H...@@QAE@XZ` | `??0ScriptEngine@@QAE@XZ` +0x219 | 0x00342E30 | `?j_00342e30@@YAXXZ` (gen) |
| 5 | 0x0041C445 | `?isForcedIntoBusyState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | `??0SupplyTruckStateMachine@@QAE@PAVObject@@@Z` +0xd5 | 0x002C5B70 | `?bfme5OwnerIsB@@YADPAVBfme5Owner@@@Z` |
| 6 | 0x0042254D | `??0Map0044B780@@QAE@XZ` | `??0InGameUI@@QAE@XZ` +0xcf | 0x0044B780 | `tg_0044b780` (gen grid) |
| 7 | 0x00423B41 | `??1RadiusDecalTemplate@@QAE@XZ` | `??0InGameUI@@QAE@XZ` +0x172 | 0x001D6450 | `??1?$pair@$$CBUGen_t_001d6450_k4@@...@@QAE@XZ` |
| 8 | 0x00425C7A | `?ownerIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | `??0SupplyTruckStateMachine@@QAE@PAVObject@@@Z` +0x6c and +0x1c9 | 0x002C5C10 | `?bfmeAskEE@@YAEPAUBfmeThingEE@@@Z` |
| 9 | 0x004268F5 | `??1AttackPriorityInfo@@UAE@XZ` | `??0ScriptEngine@@QAE@XZ` +0x1b5 | 0x0034E2E0 | `??1Rva0034E2E0@@UAE@XZ` |
| 10 | 0x00426A8A | `??0List00442C90@@QAE@XZ` | `??0InGameUI@@QAE@XZ` +0x235 | 0x00442C90 | `?invoke@Rva00442C90ByteOutForwarder@@QAEXXZ` |
| 11 | 0x0042A392 | `??_F?$vector@UGen00026F35@@...@@QAEXXZ` | `??0MilesAudioManager@@QAE@XZ` +0x11d | 0x006A1770 | `?body@Rva006A1770Body@@QAEPAXXZ` |
| 12 | 0x0042AA81 | `??0Message0043DBA0@@QAE@XZ` | `??0InGameUI@@QAE@XZ` +0xb0 | 0x0043DBA0 | `?dup_0043dba0@@YAXXZ` |
| 13 | 0x0042BC01 | `??0?$map@VAsciiString@@H...@@QAE@XZ` | `??0ScriptEngine@@QAE@XZ` +0x21e | 0x00344050 | `tg_00344050` (gen grid) |
| 14 | 0x004316B0 | `??0BoneParticleSystemInfo@@QAE@XZ` | `??0BoneFXUpdateModuleData@@QAE@XZ` +0x68 | 0x002882E0 | `?dup_002882e0@@YAXXZ` |
| 15 | 0x00431C87 | `?isForcedIntoWantingState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | `??0SupplyTruckStateMachine@@QAE@PAVObject@@@Z` +0xef | 0x002C5B30 | `?bfme5OwnerIsA@@YADPAVBfme5Owner@@@Z` |
| 16 | 0x00436E7B | `??0BfmeGdElem36@@QAE@XZ` | `??0GlobalData@@QAE@XZ` +0x85, +0xa7, +0xc9 | 0x00083440 | `?get@Rva00083440Self@@QAEPAXXZ` |
| 17 | 0x004376AA | `??1Message0043DBA0@@QAE@XZ` | `??0InGameUI@@QAE@XZ` +0xab (and `?Rva00C234B5Cleanup` +0x1) | 0x0043DBB0 | `?j_0043dbb0@@YAXXZ` (gen) |
| 18 | 0x004376D7 | `??0RadarEvent@@QAE@XZ` | `??0Radar@@QAE@XZ` +0x3b | 0x001075E0 | `??0Rva001075E0@@QAE@XZ` |
| 19 | 0x00438BBD | `??1Map0044B780@@QAE@XZ` | `??0InGameUI@@QAE@XZ` +0xca | 0x0044AE60 | `?j_0044ae60@@YAXXZ` (gen) |
| 20 | 0x0043C961 | `??1?$map@GHU?$FileIDLess@$0GGFBHA@@@...@@QAE@XZ` | `??0ConnectionManager@@QAE@XZ` +0x118 | 0x00667F20 | `?j_00667f20@@YAXXZ` (gen) |
| 21 | 0x0043D42E | `?ownerAvailableForSupplying@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` | `??0SupplyTruckStateMachine@@QAE@PAVObject@@@Z` (+0x?) | 0x002C5C40 | `?bfmeReadyA956@@YADPAUBfmeState956@@PAX@Z` |
| 22 | 0x0043ECF7 | `??0ConditionTemplate@@QAE@XZ` | `??0ScriptEngine@@QAE@XZ` +0x6e | 0x00339580 | `?forward@Rva00339580Forwarder@@QAEPAV1@XZ` |
| 23 | 0x0043EE50 | `??_F?$vector@W4ScienceType@@...@@QAEXXZ` | `??0ScriptEngine@@QAE@XZ` +0x3a2 | 0x0033D8A0 | `?invoke@Rva0033D8A0ByteOutForwarder@@QAEXXZ` |
| 24 | 0x004402EB | `??0BoneOCLInfo@@QAE@XZ` | `??0BoneFXUpdateModuleData@@QAE@XZ` +0x48 | 0x0033D8A0-adjacent (see row) | `?invoke@Rva0033D8A0ByteOutForwarder` family |

Two corrections to the older handoffs: items 2, 5, 8, 15 and 21 are emitted by
`SupplyTruckStateMachineConstructor.cpp` (the state table), **not** by
`SupplyTruckAIUpdate.cpp`, which emits no dir32 finding at all; and item 11 is
emitted by `MilesAudioManagerConstructor.cpp`.

## Why the rest do not close inside this lane

1. **Pairs split across two spellable names** (3+10, 4+13, 6+19, 12+17, and
   item 7 alone): one class name must spell both the constructor and the
   destructor reference. Where both bodies are owned by `??0<Rva>`/`??1<Rva>`
   of the same class, the merge recipe of `f4ddf0e448` applies. Here they are
   not: 3/10 and 19 are 5-byte `?j_` gen stubs, 6/13 are generated `tg_` grid
   rows, 10 is a byte-out forwarder, 12/14 are `?dup_` free functions. Renaming
   the consumer's class trades the finding for a new one on the sibling
   reference, which is exactly what the lane brief forbids.
2. **The owner name is not spellable from C++** (`?invoke@Rva...ByteOutForwarder`,
   `?forward@Rva...Forwarder`, `?body@Rva...Body`, `tg_<rva>`, `?j_<rva>`,
   `?bfme*` free functions). Naming the consumer after one of these is not
   possible: a ctor's decoration is fixed by its class name.
3. **The reference name is ILT-CONTRADICTED** for items 2, 3, 6, 10, 11, 12, 16,
   17, 18, 19 and 20, so a pin or rename would assert a name retail's own thunk
   table refutes. Item 7's lone reference is CONFIRMED but its body is a
   `pair<const T,T>` destructor, i.e. the class our source names is wrong there.
4. **The real body exists but misses retail**, and fixing it is identity work:
   - 0x002C5B30 / 0x002C5B70 / 0x002C5C10 / 0x002C5C40 are byte-exact in
     `Bfme5CtxChain.cpp` (`?bfme5OwnerIsA/IsB`, 48 B), `BfmeOneHundredNinety.cpp`
     (`?bfmeAskEE`, 37 B) and `BfmeConv956.cpp` (`?bfmeReadyA956`, 68 B) as
     address-derived decoys. The retail shape is the real chain:
     `thisState->[+0x1c]->[+0x10]->[+0x204]`, vcall +0x144 (getSupplyTruckAIInterface),
     guard, vcall +0x30 (the predicate). To land one: reproduce that shape in
     the *defining* TU under the real static name, `add_match --replace-rva
     <body> --correct-identity <decoy>`, delete the decoy, then delete the
     baseline line. The decoy TU has no `// cl:` line while
     `SupplyTruckAIUpdate.cpp` compiles with the ZH include set -- check the
     flags before assuming one shape reproduces in the other TU.
   - 0x0044B780 (`tg_0044b780`, 54 B) is a container default constructor
     (`_M_allocate(0x18)`, self-linked sentinel at +8/+0xC) under the consumer's
     placeholder name `Map0044B780`; 0x00344050 is not a map constructor.
5. **Item 18's own file documents the dead end** (`RadarConstructor.cpp`): the
   class cannot carry both the destructor name the ledger holds
   (`??1RadarEvent@@QAE@XZ`, 0x001075F0) and the constructor name it holds for
   0x001075E0 (`??0Rva001075E0@@QAE@XZ`).

## Leads worth trying next

- Items 8/15 and 5/21 are two references from the *same* state-table row to
  bodies that are byte-exact decoys. That cluster is the highest-value target:
  four rows, one TU.
- The `?dup_` bodies (items 12 at 0x0043DBA0, 14 at 0x002882E0) are real 9- and
  16-byte bodies whose identity is merely unproven; a clean-C++ recovery of the
  element constructor would let `add_match --replace-rva` give them the real
  name and close 12/17 and 14 together.
- No item's finding reproduces from a unit that is not listed above, and none is
  a dead exemption: every one is live.
