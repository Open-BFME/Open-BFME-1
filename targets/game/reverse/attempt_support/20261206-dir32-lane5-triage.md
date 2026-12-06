# dir32 gate debt, lane 5: what each unowned address needs (2026-12-06)

Lane 5 of dispatch100: 24 `dir32` lines in `body_guard_baseline.csv` where a
source reads an address no ledger row owns. Every one of them is the same
shape: our source takes the address of a C++ function, retail's operand is that
function's incremental-link thunk (`jmp rel32`, 5 bytes) in the low part of
`.text`, and `unrecorded_dir32_problem` needs a ledger identity for the
*decorated name* that reaches the body the thunk jumps to (`callee_twin`
follows thunks, so a name placed on the body or on a further thunk counts).

The thunk's slot number also fixes the bucket of the symbol's decorated name in
the linker's hash table, so `tools/ilt_oracle.py check NAME 0xRVA` decides
whether a candidate name is possible at all. Triage of all 24, measured with
that oracle (body RVA = where the thunk lands):

| item | thunk VA | body RVA | name our source uses | oracle |
|------|----------|----------|----------------------|--------|
| 1  | 0x0040768A | 0x0034C5E0 | ??0AttackPriorityInfo@@QAE@XZ | CONFIRMED (exact) |
| 2  | 0x0040C5E0 | 0x002C5CA0 | ?ownerNotDockingOrIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z | CONTRADICTED |
| 3  | 0x00418949 | 0x000D0020 | ??1List00442C90@@QAE@XZ | CONTRADICTED |
| 4  | 0x0041AF00 | 0x00342E30 | ??1?$map@VAsciiString@@H...@@QAE@XZ | CONFIRMED (exact) |
| 5  | 0x0041C445 | 0x002C5B70 | ?isForcedIntoBusyState@SupplyTruckStateMachine@@... | CONFIRMED (exact) |
| 6  | 0x0042254D | 0x0044B780 | ??0Map0044B780@@QAE@XZ | CONTRADICTED |
| 7  | 0x00423B41 | 0x001D6450 | ??1RadiusDecalTemplate@@QAE@XZ | CONFIRMED (exact) |
| 8  | 0x00425C7A | 0x002C5C10 | ?ownerIdle@SupplyTruckStateMachine@@... | CONFIRMED (exact) |
| 9  | 0x004268F5 | 0x0034E2E0 | ??1AttackPriorityInfo@@UAE@XZ | CONFIRMED (exact) |
| 10 | 0x00426A8A | 0x00442C90 | ??0List00442C90@@QAE@XZ | CONTRADICTED |
| 11 | 0x0042A392 | 0x006A1770 | ??_F?$vector@UGen00026F35@@... | CONTRADICTED |
| 12 | 0x0042AA81 | 0x0043DBA0 | ??0Message0043DBA0@@QAE@XZ | CONTRADICTED |
| 13 | 0x0042BC01 | 0x00344050 | ??0?$map@VAsciiString@@H...@@QAE@XZ | CONFIRMED (exact) |
| 14 | 0x004316B0 | 0x002882E0 | ??0BoneParticleSystemInfo@@QAE@XZ | CONFIRMED (exact) |
| 15 | 0x00431C87 | 0x002C5B30 | ?isForcedIntoWantingState@SupplyTruckStateMachine@@... | CONFIRMED (exact) |
| 16 | 0x00436E7B | 0x00083440 | ??0BfmeGdElem36@@QAE@XZ | CONTRADICTED |
| 17 | 0x004376AA | 0x0043DBB0 | ??1Message0043DBA0@@QAE@XZ | CONTRADICTED |
| 18 | 0x004376D7 | 0x001075E0 | ??0RadarEvent@@QAE@XZ | CONTRADICTED |
| 19 | 0x00438BBD | 0x0044AE60 | ??1Map0044B780@@QAE@XZ | CONTRADICTED |
| 20 | 0x00438DE3 | 0x0014E6B0 | ?ableToAdvance@AIDockMachine@@SA_NPAVState@@PAX@Z | CONFIRMED -- landed 50bffbbe45 |
| 21 | 0x0043C961 | 0x00667F20 | ??1?$map@GHU?$FileIDLess@$0GGFBHA@@@@... | CONTRADICTED |
| 22 | 0x0043D42E | 0x002C5C40 | ?ownerAvailableForSupplying@SupplyTruckStateMachine@@... | CONFIRMED (exact) |
| 23 | 0x0043ECF7 | 0x00339580 | ??0ConditionTemplate@@QAE@XZ | CONFIRMED (exact) |
| 24 | 0x0043EE50 | 0x0033D8A0 | ??_F?$vector@W4ScienceType@@... | CONFIRMED (exact) |

A CONTRADICTED row cannot be closed by naming the body: the name our own
source invented does not fit retail's thunk table, so the finding is real
evidence that the invented name (or the class it hangs on) is wrong. Do not
rename those rows -- fix the caller's naming instead, or leave the line.

## Recipe that landed (item 20)

The body existed twice: the real TU compiled it a few bytes off retail and so
had no row, and an address-tagged "twin" file held a byte-exact copy. Repair
the real TU to retail's offsets, `add_match.py --replace-rva BODY
--correct-identity TWINNAME --identity-evidence <md>`, delete the twin file,
then `repair_queue.py pass-test` the line. Two hooks then need attention:

- the retired twin's file pair makes `name_regression.py` align the twin's
  descriptive identifiers against unrelated placeholder identifiers in the big
  receiving file; record the exact finding (path pair, names, both sha256) in
  `targets/game/reverse/name_corrections.json` with an evidence path;
- a commit that stages `body_guard_baseline.csv` needs a `Verifier-Change:`
  trailer in the message.

## Items 1 and 9 (AttackPriorityInfo ctor and dtor) -- blocked, but identified

Both names are ILT-CONFIRMED at 0x0034C5E0 (84 B) and 0x0034E2E0 (110 B), and
retail's `??0ScriptEngine@@QAE@XZ` +0x1ba pushes the 0x0040768A thunk
(target 0x0034C5E0) to `__ehvec_ctor` for the 0x100-element, 0x10-byte array at
+0x1607C, while `??1RadarEvent`-style neighbours fix the class. `add_match.py
--replace-rva` accepts the ctor row, but the row's own build then fails:

```
DIR32 addresses: FAIL 1 reference(s) to a name dir32_addresses.csv does not
record and no ledger identity backs
    ??0AttackPriorityInfo@@QAE@XZ +0x24: ??_7AttackPriorityInfo@@6B@:
    retail 0x010E7D00 is already recorded as ??_7Rva0034C5E0@@6B@ (+1 more)
```

The class vtable at 0x010E7D00 is recorded under its old names in
`dir32_addresses.csv`, whose only writer is `dir32_record.py` (a full-gate
producer). Closing items 1 and 9 needs either a data row for
`??_7AttackPriorityInfo@@6B@` at 0x010E7D00 (VA) plus the rename, or a
`dir32_record.py` refresh after both rows carry the new class name. Both class
views also live in different TUs (`Rva0034C5E0.cpp`, `Rva0034E2E0Destructor.cpp`)
and would have to be reconciled without a shared header, which a scoped worker
cannot stage.

## Items 5, 8, 15, 22 (SupplyTruckStateMachine predicates) -- open, needs a body repair

`SupplyTruckAIUpdate.cpp` already *defines* all of these statics from the Zero
Hour source, and they miss retail by a few bytes; the byte-exact copies are
decoy free functions in `Bfme5CtxChain.cpp` (bfme5OwnerIsA/IsB) and
`BfmeConv956.cpp` (bfmeReadyA956). Renaming a decoy would collide with the
definition the consumer TU already emits, so the fix is the item-20 recipe:
port the decoy's retail-offset shape into `SupplyTruckAIUpdate.cpp`, repoint the
row with `--correct-identity`, delete the decoy body. Item 2's name is
CONTRADICTED and stays baselined.

## Items 4, 7, 13, 24 -- open, needs an STL member body

The bodies live under `?j_` thunks, `tg_`/`?dup_` aliases and one
`?invoke@Rva...ByteOutForwarder` row, i.e. no real STL member body exists to
name (`map<AsciiString,int>` ctor/dtor, `pair` dtor, `vector<ScienceType>`
`??_F`). They need the member recovered as real C++ first; naming alone cannot
reach them.

## Items 3, 6, 10-12, 16-19, 21 -- contradicted names

Same shape, but the oracle refutes the name our source uses, so the caller's
class name (or its decoration) is the open question, not the ledger.
