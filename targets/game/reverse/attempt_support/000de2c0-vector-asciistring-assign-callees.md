# 0x000DE2C0 vector<AsciiString>::operator= — no codegen work left, only callee identity

Lift row: `??4?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z`,
0x000DE2C0, 212 bytes, source `game/Libraries/Source/WWVegas/WWLib/AsciiStringVectorAssignmentThunk.cpp`
(212 naked `__emit` bytes).

## What this session established

The real body is **already in the tree as clean C++**. The record-assignment TU
`game/GameEngine/Source/Common/Containers/Rva000DE460RecordAssignment.cpp` instantiates
`_STL::vector<AsciiString>::operator=` and its object really does define the exact
mangled name of this row (verified by grepping the COFF symbol table of
`build/match/game_^game^engine_^source_^common_^containers_^rva000^d^e460^record^assignment.obj`).

Repointing the row to that TU with

```
python3 tools/add_match.py '??4?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z' \
    0x000DE2C0 212 game/GameEngine/Source/Common/Containers/Rva000DE460RecordAssignment.cpp \
    --replace-existing --model MODEL --notes 'Lift: naked __emit dump deleted'
```

compiles **212/212 instruction bytes identical to retail** and then fails only on
call relocations. `add_match` reverted the ledger, so the row is unchanged.

## The five calls, and exactly why they fail

| retail site | retail target | our emitted target | why |
| --- | --- | --- | --- |
| +0x31 `_M_allocate_and_copy<PBVAsciiString>` | ILT 0x0002C1F1 -> 0x000DE0E0 | *unresolved* | 0x000DE0E0 is rowed as `?bfmeMake_000DE0E0@@YGPAUBfmeCopy_000DE0E0@@IPBU1@0@Z` (94B, `game/GameEngine/Source/Common/Bfme5CopyRangeOutOfLine.cpp`); the STLport name has no pin at all |
| +0x3B `_M_clear` | ILT 0x0003588C -> 0x000630B0 | 0x0001C9B8 | `symbols.csv` pins `?_M_clear@?$vector@VAsciiString...` to 0x0001C9B8 ("ILT thunk to the retail AsciiString vector clear body at 0x007578F0"); retail's own operator= reaches **0x000630B0**, which the ledger names `?_M_clear@?$vector@UGen_t_000630b0_p4cd...` (gen-tgrid `vec_p4cd`). One of the two identities is wrong: an AsciiString vector cannot call a 4-byte-element clear |
| +0x79 `_Destroy` | ILT 0x0001AAF5 -> 0x00063080 | 0x006FA4C0 | same shape: 0x00063080 is rowed as `??$_Destroy@PAUGen_t_00063080_p4cd@@@_STL@@YAXPAU1@0@Z` (gen-tgrid) plus `?b_00063080@@YAXXZ`; our COMDAT goes to 0x006FA4C0 |
| (2 more) | | *unresolved* | `??$_M_allocate_and_copy@PBVAsciiString...` and `??$__copy@PBVAsciiString...PAH@_STL@@` have no `symbols.csv` candidates |

## The repair, for whoever owns identity

1. Prove which name owns 0x000630B0 / 0x00063080. The `Gen_t_000630b0_p4cd` /
   `Gen_t_00063080_p4cd` names are generator placeholders; the callers are
   `vector<AsciiString>` members, so the AsciiString spellings look right, and
   `0x007578F0` is a *second* AsciiString clear body that the current pin at
   0x0001C9B8 describes. Retail was linked without ICF, so only one of them can be
   the AsciiString vector's clear; check the 0x000630B0 body's element size (the
   clear loop's byte stride pins the element width) before renaming anything.
2. Add the pins/candidates with `route=` notes (both targets are ILT entries, not
   bodies): `?_M_clear@...` -> 0x0003588C route=0x000630B0, `??$_Destroy@PAVAsciiString@@...`
   -> 0x0001AAF5 route=0x00063080, plus new candidates for
   `??$_M_allocate_and_copy@PBVAsciiString...` (ILT 0x0002C1F1 route 0x000DE0E0) and
   `??$__copy@PBVAsciiString...`.
3. `python3 tools/pin_consistency.py --check`, then rerun the `add_match.py` line
   above; delete `AsciiStringVectorAssignmentThunk.cpp` (it holds this one row and
   212 `__emit` bytes) and tighten `tools/hatch_counters.py --update`.

No source-shape experiments are needed: shape is 1.000 and the extent (212, ret +0xD1)
is plain.

Prior verdicts on this row attributed the failure to "three unpinned helper calls and
wrong `_M_clear`/`_Destroy`"; the new information here is that the *body already
exists* in `Rva000DE460RecordAssignment.cpp`, so landing this lift is a pin/identity
repair, not a reconstruction.

## Correction after trying it (same session)

Adding those four candidates to `symbols.csv` **does** make the row verify — `add_match`
reported `Functions: OK 3/3 matched` and recorded `landed` — but the commit cannot ship:
`pin_consistency.py --check` refuses the second `_M_clear` candidate with

```
?_M_clear@?$vector@VAsciiString...: divergent-bodies: size=81; first divergence at +0x13;
class0=0x000630B0 | class1=0x007578F0
0x000630B0<-0x0003588C owned-by:?_M_clear@?$vector@UGen_t_000630b0_p4cd...
0x007578F0<-0x0001C9B8 owned-by:?_M_clear@?$vector@UGen_t_007578f0_p4cd...
```

So retail really has two distinct clear bodies that both call
`??1BFMERetailAsciiString@@QAE@XZ` with a 4-byte stride (0x000630B0 is 40 bytes and
continues into the deallocate; 0x007578F0 is 30), and the ledger currently spells both
with `Gen_t_*_p4cd` placeholders. One name cannot own both, and the existing
0x0001C9B8 pin is load-bearing for the many matched TUs that use
`vector<AsciiString>`, so it cannot simply be moved.

The identity decision the next agent needs: which AsciiString-like element type owns
0x000630B0 and which owns 0x007578F0. Caller evidence is the way in — the 33-byte
record assignment at 0x000DE460 and the other `_M_clear` callers reach 0x0001C9B8,
while retail's `vector<AsciiString>::operator=` (0x000DE2C0) reaches 0x0003588C ->
0x000630B0. Two element types with the same destructor (for example a
`vector<AsciiString>` in a TU compiled under a different allocator macro) would
explain it. Once the two names are separated, add the four candidates above (no
`route=` note: `pin_consistency` rejects a route= whose target the ledger names
differently, and it wants the 0x000630B0 row to carry the AsciiString name itself),
rerun `add_match.py --replace-existing`, delete
`AsciiStringVectorAssignmentThunk.cpp`, and `tools/hatch_counters.py --update`.

## Evidence that decides the 0x000630B0 / 0x007578F0 question

The two clear bodies are instruction-identical except for their element-destructor call:

- 0x000630B0 +0x12: `call 0x40D828  ??1BFMERetailAsciiString@@QAE@XZ` — AsciiString elements.
- 0x007578F0 +0x12: `call 0x430652  ?j_00030652@@YAXXZ`, and 0x00030652 is `jmp 0x45CC00`,
  whose ledger row is `??1BfmeHandleCX@@QAE@XZ` — a **different** 4-byte element class.

So 0x007578F0 is not `vector<AsciiString>::_M_clear`; the `symbols.csv` candidate
`?_M_clear@?$vector@VAsciiString... , 0x0001C9B8` ("ILT thunk to the retail AsciiString
vector clear body at 0x007578F0") is misattributed. `callers_of.py` finds no named
caller for either 0x0001C9B8 or 0x0003588C, so nothing in the matched ledger reaches
these ILTs by address.

Cheapest complete repair, if a lane owns the identity change:
1. `symbols.csv`: move `?_M_clear@?$vector@VAsciiString...` from 0x0001C9B8 to
   0x0003588C, and add the three other candidates listed above.
2. Rename the gen-tgrid row at 0x000630B0 to the AsciiString `_M_clear` spelling and
   the one at 0x007578F0 to a `Rva007578F0...`-style address-derived clear (its element
   dtor is `??1BfmeHandleCX@@QAE@XZ`), so one name owns one body.
3. Rerun the `add_match.py --replace-existing` line, delete
   `AsciiStringVectorAssignmentThunk.cpp`, `tools/hatch_counters.py --update`.

Step 2 touches rows another lane may own, which is why this session stopped at the
byte-verified, reverted state.
