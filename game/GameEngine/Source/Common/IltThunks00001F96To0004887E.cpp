// cl: /DNDEBUG /MD /EHsc
// Five incremental-link thunks no row claimed: each is one `jmp` to an
// independently matched body, and nothing in retail calls any of them.
// Claimed by address, as the ILT convention says; each target is named
// by its matched body. Under /O2 a tail call with no arguments is exactly `E9 rel32`.
//
//   0x00001F96 -> 0x005DC1E0  ConcreteModuleTemplate<BoxEmissionVolumeModule> destructor
//   0x00006F05 -> 0x006F63B0  GameFileClass::Set_Name
//   0x00024131 -> 0x00483310  list<GameWindow *>::erase
//   0x00040A1B -> 0x0008B600  GameMessage::getCommandTypeAsAsciiString
//   0x0004887E -> 0x000AA7B0  _Rb_tree<int, pair<const int, AsciiString>>::_M_erase

extern "C" void __identifier("??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ")() throw(...);
#define b_005dc1e0 __identifier("??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ")
extern "C" void __identifier("?Set_Name@GameFileClass@@UAEPBDPBD@Z")() throw(...);
#define b_006f63b0 __identifier("?Set_Name@GameFileClass@@UAEPBDPBD@Z")
extern "C" void __identifier("?erase@?$list@PAVGameWindow@@V?$allocator@PAVGameWindow@@@_STL@@@_STL@@QAE?AU?$_List_iterator@PAVGameWindow@@U?$_Nonconst_traits@PAVGameWindow@@@_STL@@@2@U32@0@Z")() throw(...);
#define b_00483310 __identifier("?erase@?$list@PAVGameWindow@@V?$allocator@PAVGameWindow@@@_STL@@@_STL@@QAE?AU?$_List_iterator@PAVGameWindow@@U?$_Nonconst_traits@PAVGameWindow@@@_STL@@@2@U32@0@Z")
extern "C" void __identifier("?getCommandTypeAsAsciiString@GameMessage@@SA?AVAsciiString@@W4Type@1@@Z")() throw(...);
#define b_0008b600 __identifier("?getCommandTypeAsAsciiString@GameMessage@@SA?AVAsciiString@@W4Type@1@@Z")
extern "C" void __identifier("?_M_erase@?$_Rb_tree@HU?$pair@$$CBHVAsciiString@@@_STL@@U?$_Select1st@U?$pair@$$CBHVAsciiString@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVAsciiString@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHVAsciiString@@@_STL@@@2@@Z")() throw(...);
#define b_000aa7b0 __identifier("?_M_erase@?$_Rb_tree@HU?$pair@$$CBHVAsciiString@@@_STL@@U?$_Select1st@U?$pair@$$CBHVAsciiString@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVAsciiString@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHVAsciiString@@@_STL@@@2@@Z")

void j_00001f96() { b_005dc1e0(); }
void j_00006f05() { b_006f63b0(); }
void j_00024131() { b_00483310(); }
void j_00040a1b() { b_0008b600(); }
void j_0004887e() { b_000aa7b0(); }
