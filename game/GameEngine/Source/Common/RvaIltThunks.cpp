// cl: /O2 /MD
//
// Seven five-byte incremental-link (ILT) jump thunks (`E9 rel32`) targeting
// already-matched C++ bodies in `targets/game/reverse/functions.csv`.
//
// Each retail thunk is an unconditional 5-byte `jmp rel32` in the ILT block
// (`0x0001F7F3`..`0x000376CD`).  Under `/O2`, a zero-argument tail call to the
// target's exact mangled symbol via `__identifier(...)` compiles to the exact
// 5-byte `E9 rel32` instruction with its REL32 relocation resolving directly
// to the matched target body — no `__asm`, no `_emit`, and no extra pins.
//
// Each thunk uses the repo's `j_<rva>` ILT naming convention so `abi_view.py`
// and `pin_consistency.py` follow the stub through to the target body.
//
// Evidence: targets/game/reverse/identity_evidence/ilt-thunks-cpp.md

extern "C" void __cdecl __identifier("??0BridgeBehaviorModuleData@@QAE@XZ")();
extern "C" void __cdecl __identifier("?getAttributeModifierBonus@AttributeModifierPoolUpdate@@QAE_NHPAM@Z")();
extern "C" void __cdecl __identifier("??0CostModifierUpgradeModuleData@@QAE@XZ")();
extern "C" void __cdecl __identifier("?query@Gen006C6EC0Terrain@@QAE_NMM@Z")();
extern "C" void __cdecl __identifier("?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z")();
extern "C" void __cdecl __identifier("?Rva0060D5D0Noop@@YGXPAX@Z")();
extern "C" void __cdecl __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")();
extern "C" void __cdecl __identifier("?broadcast@Rva004141C0@@QAEXXZ")();

void j_0001f7f3() { __identifier("??0BridgeBehaviorModuleData@@QAE@XZ")(); }
void j_000282d6() { __identifier("?getAttributeModifierBonus@AttributeModifierPoolUpdate@@QAE_NHPAM@Z")(); }
void j_0002b062() { __identifier("??0CostModifierUpgradeModuleData@@QAE@XZ")(); }
void j_0002f6fd() { __identifier("?query@Gen006C6EC0Terrain@@QAE_NMM@Z")(); }
void j_0002ff6d() { __identifier("?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z")(); }
void j_00035c42() { __identifier("?Rva0060D5D0Noop@@YGXPAX@Z")(); }
void j_00036f11() { __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")(); }
void j_000376cd() { __identifier("?broadcast@Rva004141C0@@QAEXXZ")(); }
