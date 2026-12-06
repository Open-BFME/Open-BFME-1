# Two link blockers that need an identity decision, not a respell

Census 0a8783cc46, `link_check.py --census-only`. Both units below are
byte-matched and unlinked; each blocker is a standing question, so neither was
changed in `game/`.

## ??0Matrix3D@@QAE@XZ — 0x002D18F0 SpawnPoint initializeBonePositions

    game/.../ProductionExitUpdate/SpawnPointProductionExitUpdateInitializeBonePositions.cpp
    comdat  ??0Matrix3D@@QAE@XZ  (retail: not retail's body)

Measured facts:

- Retail's body at the row's address 0x000C8DD0 is `8b c1 c3`
  (`mov eax,ecx; ret`), 3 bytes, rowed `icf-closed`. An empty, *user-provided*
  default constructor: it constructs no members.
- This TU's copy is 35 bytes: a three-iteration loop calling
  `??0Vector4@@QAE@XZ`, produced by `class Vector4 { public: Vector4(); ... }`
  making `Matrix3D`'s implicit default constructor non-trivial.
- The matched 1457-byte body itself is fine and must stay: its `??_H`
  (`__vector_constructor_iterator_helper`) call passes `??0Vector4@@QAE@XZ` as
  the element callback, so `Vector4`'s constructor is genuinely non-trivial at
  the call site. Making `Vector4` trivially constructible to get a 3-byte
  `??0Matrix3D` therefore changes the row's bytes.

So the two constraints conflict under the current local class model: the array
element constructor must be non-trivial for the body, yet `Matrix3D`'s own
default constructor must construct nothing. The likely shape is that retail's
element constructor *is* `??0Matrix3D` (3 bytes, empty) and the `??_H` operand
we read as `??0Vector4` is relocation-masked, i.e. the byte check cannot tell
the two apart. Next step: dump the *retail* body's `??_H` operand (the REL32 at
0x2D18F0+0x31) and compare with `??0Matrix3D`'s address; if it points at
0x000C8DD0, declare `Matrix3D() {}` and keep `Vector4`'s constructor declared.

## Coord3D class-key split — 0x002C7250 TransportAIUpdate privateAttackObject

    game/.../AIUpdate/TransportAIUpdatePrivateAttackObject.cpp
    unresolved  ?slot36@Rva0027DB50@@QAEXPBUCoord3D@@HW4CommandSourceType@@@Z

The packet target is
`?privateAttackPosition@AIUpdateInterface@@MAEXPBVCoord3D@@HW4CommandSourceType@@@Z`
— `PBV` (class-key), while the same TU's matched
`?aiAttackPosition@AICommandInterface@@QAEXPBUCoord3D@@...` row is `PBU`
(struct-key). One translation unit cannot carry both keys for one name, so the
base slot's row has to be settled first. The file's own header comment already
records the related over-claim: the base slot 30 body at 0x00278D50 is spelled
at 0x002737B0 (slot 35), so `tools/one_identity.py` on 0x00278D50/0x002737B0 is
the prerequisite.
