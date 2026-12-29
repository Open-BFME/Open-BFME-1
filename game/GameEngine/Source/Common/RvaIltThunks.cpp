// cl: /O2 /MD
//
// Five-byte incremental-link (ILT) jump thunks (`E9 rel32`) targeting
// already-matched C++ bodies in `targets/game/reverse/functions.csv`:
//   - 0x00010F1E -> 0x001429C0 (_STL::_Rb_tree<...WeaponTemplateSet...>::insert_unique), replacing __emit lifts
//   - 0x00036F11 -> 0x0076EB10 (Rva0076EB50::rva0076EB10), previously unclaimed
//   - 0x0002FF6D -> 0x00068580 (Dict::getAsciiString), replacing a MASM dump
//   - 0x0000DAFD -> 0x0063E080 (GameSpyBuddyMessageQueue constructor), replacing an __emit lift
//
// Under `/O2`, a zero-argument tail call to the target's exact mangled symbol
// via `__identifier(...)` compiles to the exact 5-byte `E9 rel32` instruction
// with its REL32 relocation resolving directly to the matched target body.
//
// Evidence: targets/game/reverse/identity_evidence/ilt-thunks-cpp.md

extern "C" void __cdecl __identifier("?insert_unique@?$_Rb_tree@$$CBV?$BitFlags@$0BB@@@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@U?$_Select1st@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@3@UMapHelper@?$SparseMatchFinder@VWeaponTemplateSet@@V?$BitFlags@$0BB@@@@@V?$allocator@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@2@@2@U32@ABU?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@2@@Z")();
extern "C" void __cdecl __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")();
extern "C" void __cdecl __identifier("??0GameSpyBuddyMessageQueue@@QAE@XZ")();

void j_0000dafd() { __identifier("??0GameSpyBuddyMessageQueue@@QAE@XZ")(); }
void j_00010f1e() { __identifier("?insert_unique@?$_Rb_tree@$$CBV?$BitFlags@$0BB@@@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@U?$_Select1st@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@3@UMapHelper@?$SparseMatchFinder@VWeaponTemplateSet@@V?$BitFlags@$0BB@@@@@V?$allocator@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@2@@2@U32@ABU?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@2@@Z")(); }
void j_00036f11() { __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")(); }

// TerrainLogic::addWaypoint calls this thunk through its address-named class, so
// it keeps that name. A member wrapper cannot emit it: returning the AsciiString
// makes the compiler call the target and return, not jump.
extern "C" void __cdecl __identifier("?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z")();
extern "C" void __cdecl __identifier("?forward@Rva0002FF6DStringPresenceThunk@@QBE?AVAsciiString@@HPA_N@Z")()
{
	__identifier("?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z")();
}
