# ??0Matrix3D@@QAE@XZ at 0x000C8DD0: the ICF-style winner is a trivial ctor

Wave 9, lane C (linking). Blocked, with the last tested hypothesis and the
evidence that rules the obvious repairs out.

## The blocker as the queue reports it

`python3 tools/link_check.py next` served queue row 10
(`??0Matrix3D@@QAE@XZ`, losers, 1,455 B in 1 file) for

    game/GameEngine/Source/GameLogic/Object/Update/ProductionExitUpdate/
    SpawnPointProductionExitUpdateInitializeBonePositions.cpp

`link_check.py --census-only <that file>`:

    does not link  LINKED 0 -> 0 bytes (file's own bytes 1,455)
      unresolved  ?convertBonePosToWorldPos@Object@@QBEXPBUCoord3D@@PBVMatrix3D@@PAU2@PAV3@@Z
      comdat      ??0Matrix3D@@QAE@XZ  (retail: not retail's body)

## What is established

- Retail 0x000C8DD0 is 3 bytes: `8b c1 / c3` (`mov eax,ecx; ret`), the usual
  MSVC 7.1 ctor shape for a `this`-returning constructor with an empty body.
  The ledger rows it in `game/GameEngine/Source/Common/Thing/Thing.cpp`
  (`matched`, `icf-closed`).
- The judged unit compiles its own `??0Matrix3D@@QAE@XZ` because its local
  `Matrix3D` has a non-trivial implicit ctor: `Vector4 Row[3]` where `Vector4`
  declares a ctor. The emitted body is 35 bytes (a 3-iteration loop calling
  `??0Vector4@@QAE@XZ` via ILT 0x00045561, then `mov eax,ebx; ret`).
- That non-trivial ctor is *required* by the unit's already byte-matched body:
  retail 0x002D18F0 constructs the ten-element array with
  `eh vector constructor iterator(?j_00045561 /*Vector4 ctor*/, 3, 0x10, esi)`,
  stride 0x30 — i.e. Matrix3D's ctor inlined as three Vector4 row
  constructions per element. Making the class trivially constructible removes
  that block and breaks the 1,455-byte byte match.
- The 35-byte body is absent from the retail image: a search of
  `inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe` for
  `53 56 8b d9 57 8b f3 bf 03 00 00 00` (the body's first twelve bytes, all of
  them before the only relocation at +0x13) finds nothing. So retail's link
  discarded the SpawnPoint copy in favour of the 3-byte trivial copy emitted by
  a TU whose `Matrix3D` rows are POD — an ODR conflict inside retail itself,
  which is why `keep_rule` reports this unit's copy as a loser.

## Why the obvious repairs do not close it

1. Make the local `Vector4` trivially constructible so the implicit
   `Matrix3D` ctor becomes `mov eax,ecx; ret`: the array construction and the
   unrolled `Make_Identity` stores no longer reproduce retail 0x002D18F0.
2. Give `Matrix3D` a user-provided empty ctor: same loss, plus the array
   construction would then call `??0Matrix3D` ten times instead of the
   Vector4 iterator.
3. Rename the local class (e.g. `BoneMatrix`) to stop emitting the disputed
   name: only moves the problem — the renamed implicit ctor is emitted with the
   same 35-byte body under a name that has no retail home at all.
4. `/alternatename` binding to the 3-byte body cannot be used: the name *is*
   defined by this unit, so there is nothing to alias.

## Remaining lead for the next agent

The unit's unresolved
`?convertBonePosToWorldPos@Object@@QBEXPBUCoord3D@@PBVMatrix3D@@PAU2@PAV3@@Z`
is not a blocker in its own right: symbols.csv pins it at 0x00002243, the
five-byte ILT that `game/gen_small/thunks_000.cpp` defines as
`?j_00002243@@YAXXZ` (target 0x00532530), and the in-repo repair is the
`/alternatename` binding that
`game/GameEngine/Source/GameLogic/Object/Update/DockUpdate/RailedTransportDockUpdate_doPushOutDocking_Bfme.cpp:174`
already carries. Landing it clears that fault, but the file still does not link
while the `??0Matrix3D` loser stands.

Closing row 10 needs either (a) an identity decision that the 3-byte body at
0x000C8DD0 is not `??0Matrix3D@@QAE@XZ` (a `one_identity.py` question in
Thing.cpp's lane, not this one), or (b) a `keep_rule` treatment of a copy that
retail's own link discarded. Neither is a source edit in the judged unit.
