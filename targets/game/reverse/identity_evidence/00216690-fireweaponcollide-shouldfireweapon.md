# 0x00216690 FireWeaponCollide::shouldFireWeapon

Row: `?d_00216690@@YAXXZ` (gen dump, 139 B) ->
`?shouldFireWeapon@FireWeaponCollide@@MAE_NXZ` in
`game/GameEngine/Source/GameLogic/Object/Collide/FireWeaponCollideShouldFireWeapon.cpp`.

## BFME 1 target evidence (retail 1.03 image)

- Vtable VA 0x010A9BF4 is the primary FireWeaponCollide table: the matched
  constructor 0x00216430 and destructor 0x00216220 are the only `.text`
  functions that install it (`tools/vtable_lookup.py 0x010A9BF4`). It has
  11 slots; slot 10 (+0x28, the last) is ILT VA 0x00434BC6, a `jmp` to
  0x00216690. The last primary slot is where a virtual the class itself
  introduces goes, and Zero Hour's FireWeaponCollide introduces exactly one,
  `shouldFireWeapon`; its other virtuals override base or interface methods
  (reference-source structure, not a BFME 1 fact on its own).
- ILT order oracle (BFME 1's own thunk order, `tools/ilt_oracle.py`): slot
  42381 (VA 0x00434BC6) gives `?shouldFireWeapon@FireWeaponCollide@@MAE_NXZ`
  CONFIRMED (p_false 0.00098) and the public spelling `...@@UAE_NXZ` used by
  the earlier banks CONTRADICTED. The method is a protected virtual, as in
  Zero Hour's header.
- Extent: `ret` at +0x8A, then `int3` padding up to the next row at
  0x00216740, so 139 B as in the ledger (Ghidra FUN_00616690).
- Fields read: this+4 (module data) and this+8 (object), the BFME offsets the
  matched constructor writes; this+0x18 (`m_everFired`, which the
  constructor clears); module data +0x18 and +0x0C (three-word masks) and
  +0x24 (byte), the forbidden status, required status and FireOnce fields
  that the matched module-data constructor (FireWeaponCollideFriendNewModuleDataThunk.cpp)
  lays out after the weapon template at +0x08; object +0x90, the status
  bits read the same way by the matched StealthUpdate::hintDetectableWhileUnstealthed.
- Callee: ILT 0x000316FB -> 0x00216600, the matched three-word overlap test
  `BfmeFlagsZX::bfmeAnyZX(const BfmeFlagsZX *) const`, called twice with
  `this` = one 12-byte stack temporary and the module-data mask as argument.
  Between the calls the status words are complemented and the high word is
  masked with 0x3FFFFF: an 86-bit flag set (64 + 22 bits).
- 0x00216660 (31 B, matched as `?bfmeInvert@Gen_00216660@@QAEXXZ` in
  Bfme5TinyTwentyThree.cpp) lies between the overlap test 0x00216600 and this
  body. Its bytes (`8b018b5104f7d089018b4108f7d0894108f7d225ffff3f00895104894108c3`)
  are identical to the unreferenced out-of-line `flip()` COMDAT that the new
  unit emits: the retail unit carried the same inline three-word flip with
  the 0x3FFFFF mask. This supports the source shape; it does not name
  0x00216660.

## Donor and reference evidence

- BFME2-Rebuild @ 2d1a75fbbfef,
  `src/Code/GameEngine/Source/GameLogic/Object/Collide/FireWeaponCollide.cpp`
  (`FireWeaponCollide::shouldFireWeapon`, BFME 2 0x004BB8BA, 94 B, `/O1`,
  101-bit masks): forbidden status first, then the required status through
  an in-place complement of the status copy (a word loop). BFME 1 has the
  same order; Zero Hour tests the required status first (`testForAll`).
  The donor calls the test on the module-data mask; BFME 1 calls it on the
  status temporary, so the BFME 1 orientation follows retail, not the donor.
- Names are not taken from the donor: the class and method name rest on the
  vtable slot and the ILT oracle above.

## Compiler note

The earlier banks (best 139 B / 20 bytes, 2026-10-16 to 2026-12-03) built
the complemented copy with `tmp.set(~w0, ~w1, ~w2 & 0x3FFFFF)` and needed a
`volatile` copy of `this`; their status words took EDI/EBX/ESI where retail
has ESI/EDI/EBX. Complementing the status itself through one inline
`flip()` with STLport's `bitset::flip` shape (a three-word `~` loop, then
the high-word mask) before copying it into the temporary gives retail's
allocation, and `this` spills on its own, with no `volatile`. The same loop
and mask written in the body, or the mask outside `flip()`, give 149 B / 70
bytes (docs/shape_levers.md). probe.py in the unit's own flags: 139/139
exact modulo relocations.

## Linking

`FireWeaponCollide.cpp` (Zero Hour headers, 45-bit mask, Zero Hour test
order) kept a present-unmatched copy of the method under the same decorated
name; `link_check.py` reported the new unit as `duplicate
?shouldFireWeapon@FireWeaponCollide@@MAE_NXZ`. That copy is removed and
replaced by a pointer comment, as that file already does for the
constructor.
