# ?bfmeFirstLive@Gen_003D6440@@QAEHXZ: one member, two strong definitions

Link queue row 77 (duplicates, 243 B, census bae96e9c26) for
`game/GameEngine/Source/Common/Bfme5EightyThree.cpp` and
`game/GameEngine/Source/GameLogic/Pathfinder/PathfinderFindSafePathBfme.cpp`.
t=25min, model=deepseek-v4-1-flash, lane=link-queue. Status: blocked, not
partial. Nothing in `game/` was left changed.

## Measured facts

* Retail 0x003D6440, 60 B: a 512-slot open-list walk returning
  `[entry + 0x28]`; ILT 0x00028844 (`?j_00028844`) jumps to it.
* `Bfme5EightyThree.cpp` owns the ledger row (29618, matched) and returns
  `m_bfmeValue` at +0x28.
* `PathfinderFindSafePathBfme.cpp` also defines the member out-of-line and
  returns `PathfindCellInfo::m_cell`, which its own view places at +0x28 too,
  so both copies build the *same* 60 retail bytes. The defect is only the
  linkage: two out-of-line definitions of one member are LNK2005 in a real
  link, which is what the `duplicates` row records.
* The second definition is load-bearing for a *different* row: retail
  0x003EC8C0 `?findSafePath@Pathfinder@@...` (750 B, matched) inlines nothing
  but keeps the x87 distance live across the call, and it reaches retail's
  codegen only while the callee body is visible in the TU.

## Variants measured against ./build.sh (each reverted; HEAD is byte-green)

1. Delete the Pathfinder definition, keep the in-class declaration, add the
   evidence-backed pin `?bfmeFirstLive...,0x00028844,route=0x003D6440`
   (pin_consistency: consistent, route admissible): the call resolves, but
   `?findSafePath@Pathfinder@@` FAILS -- the frame is laid out differently
   (`8d 44 24 14 50 8d 4c 24 10 51` retail vs `8d 44 24 3c 50 8d 4c 24 14 51`)
   because the callee body is no longer visible.
2. Rename the local definition to a TU-unique helper
   (`bfmeFirstLiveLocal`, the `clearModelConditionStatePanicking` convention):
   the caller body is then identical to retail except the call target, which
   the verifier reports as `unresolved call(s)`; pinning a second name to
   retail's address would be an over-claim, so this route is closed.
3. `inline` on the Pathfinder out-of-line definition (same body, COMDAT):
   `?findSafePath@Pathfinder@@` FAILS with the same frame divergence.
4. In-class `__declspec(noinline)` definition (same body, COMDAT, call kept):
   `?findSafePath@Pathfinder@@` FAILS identically.
5. `inline` on `Bfme5EightyThree.cpp`'s definition (making the row owner the
   COMDAT side): row 29618 FAILS `symbol not found in object` -- that TU has
   no other odr-use, so no copy is emitted at all.

## What would close it

A link-order or `selectany`-style mechanism that lets one TU hold the strong
definition while the other keeps a byte-identical COMDAT body visible to its
caller, without MSVC 7.1 changing the caller's frame. Neither `/alternatename`
(an alias does not change which definition a caller binds to) nor `inline`
(measured above) provides it. Anyone retrying should start from the
observation that the two bodies are already byte-identical: this is purely a
linkage question, so no identity work is outstanding.
