# 0x002882B0 and 0x002882E0 are the m_OCL / m_particleSystem element ctors

Date: 2026-12-07. Lane E, dispatch 100 wave 2 (gate-deduct data rows).

Continues `00288280-bonefxlistinfo-ctor.md`, which identified the first member of
the family and named 0x002882B0 / 0x002882E0 as the matching element
constructors.

## BFME 1 evidence

1. **Caller evidence (the strongest kind).** The sole referencer is the matched
   `??0BoneFXUpdateModuleData@@QAE@XZ` at 0x00288340. Its `??_H` array
   construction takes the element ctor of `m_OCL` through ILT 0x004402EB ->
   0x002882B0 and of `m_particleSystem` through ILT 0x004316B0 -> 0x002882E0.
   The same unit's own header comment records both pairs before this attempt
   (m_OCL 0x002882B0/0x002882D0, m_particleSystem 0x002882E0/0x00288300), and
   the partner dtors are already matched rows of theirs
   (`??1BoneOCLInfo@@QAE@XZ` 0x002882D0, `??1BoneParticleSystemInfo@@QAE@XZ`
   0x00288300): a ctor/dtor pair per array element.
2. **The bytes.** Both bodies are 16 bytes, `mov eax,ecx; xor ecx,ecx`, four
   zero dwords at +0x00/+0x04/+0x08/+0x0C, `ret` -- an `AsciiString` slot
   followed by the 12-byte `{int; float; float}` block, i.e.
   `BoneOCLInfo::{boneName, gameClientDelay}` and
   `BoneParticleSystemInfo::{boneName, gameClientDelay}` in the flat 0x24-byte
   element view. Identical to the already-landed sibling 0x00288280.
3. **What the retired rows were.** 0x002882B0/0x002882E0 were held by
   `?dup_002882b0@@YAXXZ` / `?dup_002882e0@@YAXXZ` with
   `object-symbol=??0DFX@DamageFX@@QAE@XZ` -- the same skeleton heuristic
   `00288280-…md` retired for the sibling, with no caller support: nothing in
   `DamageFX.cpp` is reached from the BoneFX `??_H` construction.
4. Consistency (not identity proof): `ilt_oracle.py check` reports CONFIRMED
   (exact) for both decorations at their slots.

## Decision

Repoint both rows to the element constructors the consumer unit emits
(`BoneFXUpdateModuleDataCtorThunk.cpp`), keeping the verified 16 bytes. The two
DIR32 findings at `??0BoneFXUpdateModuleData@@QAE@XZ` +0x48 and +0x68 then name
ledger-owned identities and their baseline lines are deleted.
