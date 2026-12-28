// cl: /O2 /MD
//
// Five-byte incremental-link (ILT) jump thunk (`E9 rel32`) targeting an
// already-matched C++ body in `targets/game/reverse/functions.csv`:
//   - 0x00036F11 -> 0x0076EB10 (Rva0076EB50::rva0076EB10), previously unclaimed
//
// Under `/O2`, a zero-argument tail call to the target's exact mangled symbol
// via `__identifier(...)` compiles to the exact 5-byte `E9 rel32` instruction
// with its REL32 relocation resolving directly to the matched target body.
//
// Evidence: targets/game/reverse/identity_evidence/ilt-thunks-cpp.md

extern "C" void __cdecl __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")();

void j_00036f11() { __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")(); }
