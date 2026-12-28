// cl: /DNDEBUG /MD /EHsc
// Six incremental-link thunks that were still byte dumps: each is one `jmp` to an
// independently matched body. Claimed by address, as the ILT convention says. Under
// /O2 a tail call with no arguments is exactly `E9 rel32`; the receiver and the
// arguments stay where the caller put them. The targets are called by their ledger
// names, so no address pin is needed.
//
//   0x0001F7F3 -> 0x001F53A0  BridgeBehaviorModuleData constructor
//   0x000282D6 -> 0x00369460  AttributeModifierPoolUpdate::getAttributeModifierBonus
//   0x0002B062 -> 0x002D4B30  CostModifierUpgradeModuleData constructor
//   0x0002F6FD -> 0x006C6EC0  Gen006C6EC0Terrain::query
//   0x00035C42 -> 0x0060D5D0  Rva0060D5D0Noop
//   0x000376CD -> 0x004141C0  Rva004141C0::broadcast
extern "C" void __identifier("??0BridgeBehaviorModuleData@@QAE@XZ")(void);
extern "C" void __identifier("?getAttributeModifierBonus@AttributeModifierPoolUpdate@@QAE_NHPAM@Z")(void);
extern "C" void __identifier("??0CostModifierUpgradeModuleData@@QAE@XZ")(void);
extern "C" void __identifier("?query@Gen006C6EC0Terrain@@QAE_NMM@Z")(void);
extern "C" void __identifier("?Rva0060D5D0Noop@@YGXPAX@Z")(void);
extern "C" void __identifier("?broadcast@Rva004141C0@@QAEXXZ")(void);

void j_0001f7f3() { __identifier("??0BridgeBehaviorModuleData@@QAE@XZ")(); }
void j_000282d6() { __identifier("?getAttributeModifierBonus@AttributeModifierPoolUpdate@@QAE_NHPAM@Z")(); }
void j_0002b062() { __identifier("??0CostModifierUpgradeModuleData@@QAE@XZ")(); }
void j_0002f6fd() { __identifier("?query@Gen006C6EC0Terrain@@QAE_NMM@Z")(); }
void j_00035c42() { __identifier("?Rva0060D5D0Noop@@YGXPAX@Z")(); }
void j_000376cd() { __identifier("?broadcast@Rva004141C0@@QAEXXZ")(); }
