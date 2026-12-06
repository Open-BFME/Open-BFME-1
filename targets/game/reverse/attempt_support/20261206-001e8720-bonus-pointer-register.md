# 0x001E8720 reloadWithBonus bonus-pointer register (2026-12-06)

Bank `targets/game/reverse/attempts/0x001e8720.cpp` probed fresh: 371/371, 14 relocs, 15 non-reloc bytes, first at +0xF8. The prefix through `mov al,[esp+0x1c]; test al,al; je` matches. Retail's slow path is `mov eax,[esp+0x18]; mov ecx,[esi+4]; push eax; call` then `mov ecx,[TheGameLogic]`. The bank puts the bonus pointer in ECX, pushes it, then reloads the template into ECX, and loads TheGameLogic into EDX.

Retail's call displacement targets ILT `j_0002d6af` (thunk to `getClipReloadTime` at 0x001E1680), not the function itself. A member-pointer union aimed at `j_0002d6af` keeps that reloc and the same 15-byte residue. Probe masks the displacement, so a direct call to `WeaponTemplate::getClipReloadTime` is not a landing.

A computed receiver (comma assignment of the template, or the same pointer under an inner ternary) keeps the retail instruction order and the short `je`, with the bonus pointer in EDX instead of EAX. TheGameLogic then uses the 5-byte `A1` EAX form instead of the 6-byte `8B 0D` ECX form, so the body is 370 bytes and every later displacement shifts by one. Shape once registers are normalised is 0.992; the remaining structural gap is the shared-reload loop, which stores `m_whenWeCanFireAgain` before the status compare. Retail does `cmp [weapon+0x10], ebp` then the store, with the `je` after the store. Status-then-store makes the `je` immediate.

`rotation_sweep.py` on the ILT spelling: 5 toggles, best still 15 (2 did not compile). Named template hoisted before the branch, `Real` if/else, and unsigned casts of `&bonus` did not put the pointer in EAX while ECX stayed reserved for the template. Do not replace the 371-byte bank with the 370-byte form.
