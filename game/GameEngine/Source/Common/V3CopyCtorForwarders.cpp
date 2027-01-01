// cl: /EHs-c-
// Eighteen 46-byte __thiscall copy constructors that do nothing but forward to
// a base copy constructor and then re-stamp their own vptrs.  Retail:
//
//     mov eax,[esp+4] ; push esi ; push eax ; mov esi,ecx
//     call <BASE COPY CTOR>                   ; the one and only call
//   [ mov [esi+0x18],<EXTRA VFTABLE> ]        ; shape A only
//     mov [esi],      <DERIVED VFTABLE 0>
//     mov [esi+0x14], <DERIVED VFTABLE 0x14>
//     mov [esi+0x18], <DERIVED VFTABLE 0x18>
//   [ mov [esi+0x1C or 0x20], <DERIVED VFTABLE> ]    ; shape B only
//     mov eax,esi ; pop esi ; ret 4
//
// WHAT THE BYTES SHOW.  `ret 4` plus `mov eax,esi` is a __thiscall taking one
// argument and returning this -- a constructor.  The single argument is passed
// straight through to the callee unmodified, so the base subobject sits at
// offset 0 and the argument is a pointer to the same kind of thing the base
// takes: a COPY constructor forwarding to the base copy constructor.  (Each
// callee, disassembled, is itself a copy constructor: 0x005EB7B0 copies a dword
// from other+0x10 to this+0x10 and copy-constructs a subobject at +4.)
//
// The trailing vptr stores are ASCENDING, which is constructor order, and there
// are three or four of them, so each of these classes has three or four
// polymorphic subobjects -- at 0, 0x14, 0x18 and, in shape B, 0x1C or 0x20.
//
// SHAPE A vs SHAPE B IS READ OFF THE LEADING STORE.  Shape A has one extra
// store, to offset 0x18, BEFORE the derived stores and with a different vftable
// address; that is a base at 0x18 whose own constructor is inlined and whose
// dead store MSVC keeps (the same asymmetry Q2MultipleBaseVtableSetters.cpp
// documents).  So in shape A the base being forwarded to covers slots 0 and
// 0x14 only and the derived class adds the third base itself.  Shape B has no
// such store, so every slot the body stamps already belongs to the forwarded-to
// base and the derived class adds no base of its own.  That distinction comes
// entirely from these 46 bytes; the callees are not needed to make it.
//
// FIFTEEN DISTINCT CALLEES FOR EIGHTEEN ROWS: 0x005EB7B0 is the base of four of
// them.  Those four store four different sets of derived vftables, so they are
// four classes over one base, not one class.  Every base is declared here with
// its copy constructor DECLARED AND NOT DEFINED -- defining it in this file
// would inline it and destroy the call.  The callee addresses are pinned in
// targets/game/reverse/symbols.csv; each is the incremental-link thunk's target, and each is
// itself still an unclaimed row of game/gen_asm/d_005e6700.asm.
//
// SHAPE A'S FIVE EXTRA VFTABLES ARE FIVE DIFFERENT ADDRESSES, so the third base
// is a different class in each of the five shape-A rows and gets its own
// declaration.  The pieces that make up a base's layout emit no bytes here at
// all (their stores are inside the callee), so they are shared: 0x14 + 4 + 4 +
// 4 for the 0x1C variant, 0x14 + 4 + 8 + 4 for the 0x20 variant.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.  All
// vftable dwords are DIR32 relocation sites the gate takes from the target; 26
// of each body's 46 bytes are concrete.

// Layout pieces.  None of these emits a single byte of any body below -- their
// vptr stores all happen inside the out-of-line base copy constructors -- so
// they carry no evidence beyond the offsets they produce.
class V3Slot0	{ public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; ~V3Slot0() {} int m_a, m_b, m_c, m_d;  };
class V3Slot0N	{ public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; ~V3Slot0N() {} int m_a;  };
class V3Slot1	{ public: __forceinline void *tableSelf() { return this; } virtual void b0() = 0; ~V3Slot1() {}  };
class V3Slot1W	{ public: __forceinline void *tableSelf() { return this; } virtual void b0() = 0; ~V3Slot1W() {} int m_e;  };
class V3Slot2	{ public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; virtual void c1() = 0; virtual void c2() = 0; virtual void c3() = 0; ~V3Slot2() {}  };
class V3Slot2W	{ public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; ~V3Slot2W() {} int m_e;  };
class V3Slot3	{ public: __forceinline void *tableSelf() { return this; } virtual void d0() = 0; virtual void d1() = 0; virtual void d2() = 0; virtual void d3() = 0; ~V3Slot3() {}  };

// ------------------------------------------------------------------- shape A

// base covering slots 0 and 0x14; total width 0x18
extern "C" void __identifier("??_EDefaultDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@DefaultDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@DefaultDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@DefaultDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005EB770@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005f3050@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2500@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2510@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E2250@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E24F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva005F31A0@@QAEHAAVRenderInfoClass@@PBVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBb@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F30D0@@QAEHXZ")() throw(...);
extern "C" void __identifier("??_EStreakDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@StreakDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@StreakDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@StreakDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005EB8F0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F7ED0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2580Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2590@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E22B0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2570Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z")() throw(...);
extern "C" void __identifier("?render@Rva005F8010@@QAEHAAVRenderInfoClass@@PBUBounds005F8010@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBe@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F7F30@@QAEHXZ")() throw(...);
extern "C" void __identifier("??_EQuadDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@QuadDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@QuadDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@QuadDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005EB9F0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F5430@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2600@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2620@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E2310@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E25F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBd@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F5490@@QAEHXZ")() throw(...);
extern "C" void __identifier("??_EButterflyDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@ButterflyDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005EBAF0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005f0910@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2680Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2690@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E2370@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2670Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z")() throw(...);
extern "C" void __identifier("?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBa@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F0CA0@@QAEHXZ")() throw(...);
extern "C" void __identifier("??_G?$DefaultParticleModule@$04@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3350Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$00@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?dup_005e7310@@YAXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EC160@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ee5a0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E7360@@QAEPAVGenY005E7360@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005EB4F0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E7320Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E7330Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7340@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$02@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?d_005E2FF0@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@Host005EC580@@QAEPAVGen005EC600@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FDAC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3000FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E3010Offset20@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?create@HostY005E6030@@QAEPAVGenY005E6030@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6140@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E3020Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e3030@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3040@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$01@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E75D0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@Host005EC7F0@@QAEPAVGen005EC870@@XZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E7620@@QAEPAVGenY005E7620@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005EB560@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E75E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E75F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7600@@WBM@AEXXZ")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005E4EA0Deleting, "?bfmeGoDJA@@YIXPAUBfmeThingDJA@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005E4EA0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@Rva005FE480Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E6160@@QAEPAVGenY005E6160@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E30D0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E30B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E30C0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E30E0@@WBM@AEXXZ")() throw(...);
BFME_DELETING_BODY( Rva005EB670Deleting, "?bfmeGoDJF@@YIXPAUBfmeThingDJF@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005EB670Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E78F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005ECF60@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_00600710@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E7940@@QAEPAVGenY005E7940@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005EB5D0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E7900Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E7910Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7920@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6AD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3420Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@Host005ED750@@QAEPAVGen005ED7D0@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E6A80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3440@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6BD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3540Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@Host005ED900@@QAEPAVGen005ED980@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3550Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E6B80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3570@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6CD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3660Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@Host005EDA90@@QAEPAVGen005EDB10@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E6C80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3680@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6DD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3760Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@Host005EDC00@@QAEPAVGen005EDC80@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z")() throw(...);
extern "C" void __identifier("?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E6D80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3780@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6ED0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3880Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@Host005EDD60@@QAEPAVGen005EDDE0@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeDraw1253@BfmeA1253@@QAEXUBfmeVec1253@@@Z")() throw(...);
extern "C" void __identifier("?getPosition@CylinderEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@MMMM@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?Rva005F93F0CylinderCallback@Rva005F93F0CylinderCallbackView@FXParticleSystem@@UAE?AURva005F93F0Coord3D@2@PBURva005F93F0Input@2@MI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E6E80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E38A0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GLifeEventModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slot01@Rva005FC450LifeEventFamily@@UAEXXZ")() throw(...);
extern "C" void __identifier("?create@Host005ECC40@@QAEPAVGen005ECCC0@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FC540@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E6290@@QAEPAVGenY005E6290@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E64F0@@WCA@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E3140Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E3150Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3160@@WCA@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e70a0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slot1@Rva005FCF70TerrainCollisionFamily@@UAEXXZ")() throw(...);
extern "C" void __identifier("?create@Host005ED050@@QAEPAVGen005ED0D0@@XZ")() throw(...);
extern "C" void __identifier("?DoXfer@TerrainCollisionModule@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E4C10@@QAEPAVGenY005E4C10@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6560@@WCA@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E31D0NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E31E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E31F0@@WCA@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005ea4d0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005ea790@@UAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005EA950Deleting, "?setup@Rva005EA980@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva005EA950Deleting@$0A@@@QAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005EAC50Deleting, "?setup@Rva005EAC80@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva005EAC50Deleting@$0A@@@QAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005EAE10Deleting, "?setup@Rva005EAE40@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva005EAE10Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E7540@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@Rva005EE6D0Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EA2B0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005EE7B0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?test@Rva005EE460Owner@@QBE_NH@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E74B0FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E74F0@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?run@Rva005E74C0Noop@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E74D0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E74E0@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e5f50@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?updateEF4@Rva005EF2F0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?make@U4Maker005EA530@@QAEPAVU4Made005EA530@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005EFA40@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?predicate@Rva005EF4B0PredicateClass@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E5EF0FieldAddress@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E5F20@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E5F00Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E5F10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E5F30@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E8260@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?method@Rva005FDC70Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EA7F0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FDBC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E8210@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E81E0Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E81F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E8200@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E7860@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@T4Host005FF710@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EAA50@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FFA00@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E7770FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E7780FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E7790FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E77A0FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E77B0FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?Set_Y_Translation@Matrix3D@@QAEXM@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E77D0DwordField@@QBEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7800@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E77E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E77F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7810@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E83B0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?method@Rva005FED60Wind@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EACB0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FE940@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E8360@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005e8330@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E8340Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E8350@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E7C50@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@T4Host00600400@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EB190@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7BF0@@UAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E7B60FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E7B70FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E7B80FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?getBoundingCircleRadius@GeometryInfo@@QBEMXZ")() throw(...);
extern "C" void __identifier("?Get_Point_Size@PointGroupClass@@QAEMXZ")() throw(...);
extern "C" void __identifier("?setFrameToEvaluate@Script@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E7BC0DwordField@@QBEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7C00@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E7BD0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E7BE0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7BF0@@WM@AEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e6430@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slot01@ParticleModuleState005FC800@@UAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EAF10@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FC640@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E6400@@WBA@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005e63e0@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e63f0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6410@@WBA@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e5670@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@ParticleTerrainCollisionModule@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EB2C0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FD190@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E5650@@WBA@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E5620Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E5630Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E5640@@WBA@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E67F0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3AB0@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@Host005ED460@@QAEPAVGen005ED4E0@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F9810Velocity@HemisphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E67A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3AC0@@WBI@AEXXZ")() throw(...);

// A table slot is a plain jump to the body the retail table holds.  The body is
// reached through the base whose table the slot belongs to, so "this" keeps the
// offset the caller passed; tableSelf() does that without a cast's null check.
#define BFME_TABLE_SLOT( METHOD, BASE, SYMBOL )                               \
	virtual void METHOD()                                                     \
	{                                                                         \
		struct Body {};                                                       \
		union { void (*symbol)(); void (Body::*member)(); } call;             \
		call.symbol = (void (*)())&__identifier( SYMBOL );                    \
		(reinterpret_cast<Body *>(BASE::tableSelf())->*call.member)();         \
	}

#define V3Third01110920_SLOTS \
	BFME_TABLE_SLOT( e0, V3Third01110920, "??_EDefaultDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( e1, V3Third01110920, "?LoadPostProcess@DefaultDrawModuleInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Third01110920, "?GetSnapshotName@DefaultDrawModuleInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( e3, V3Third01110920, "?DoXfer@DefaultDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define Rva005EB730_SLOTS \
	BFME_TABLE_SLOT( e0, V3Third01110920, "?handle@Rva005EB770@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( e1, V3Third01110920, "?b_005f3050@@YAXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Third01110920, "?m@Gen_005e2500@@QAEIXZ" ) \
	BFME_TABLE_SLOT( e3, V3Third01110920, "?handle@Rva005E2510@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E2250@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E24F0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?method@Rva005F31A0@@QAEHAAVRenderInfoClass@@PBVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?bfmeGoEIBb@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?get@Rva005F30D0@@QAEHXZ" )

#define V3Third01110C78_SLOTS \
	BFME_TABLE_SLOT( e0, V3Third01110C78, "??_EStreakDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( e1, V3Third01110C78, "?LoadPostProcess@StreakDrawModuleInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Third01110C78, "?GetSnapshotName@StreakDrawModuleInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( e3, V3Third01110C78, "?DoXfer@StreakDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define Rva005EB8B0_SLOTS \
	BFME_TABLE_SLOT( e0, V3Third01110C78, "?handle@Rva005EB8F0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( e1, V3Third01110C78, "?Rva005F7ED0@@YAXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Third01110C78, "?name@Rva005E2580Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( e3, V3Third01110C78, "?handle@Rva005E2590@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E22B0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E2570Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?render@Rva005F8010@@QAEHAAVRenderInfoClass@@PBUBounds005F8010@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?bfmeGoEIBe@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?get@Rva005F7F30@@QAEHXZ" )

#define V3Third01110CB8_SLOTS \
	BFME_TABLE_SLOT( e0, V3Third01110CB8, "??_EQuadDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( e1, V3Third01110CB8, "?LoadPostProcess@QuadDrawModuleInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Third01110CB8, "?GetSnapshotName@QuadDrawModuleInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( e3, V3Third01110CB8, "?DoXfer@QuadDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define Rva005EB9B0_SLOTS \
	BFME_TABLE_SLOT( e0, V3Third01110CB8, "?handle@Rva005EB9F0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( e1, V3Third01110CB8, "?Rva005F5430@@YAXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Third01110CB8, "?m@Gen_005e2600@@QAEIXZ" ) \
	BFME_TABLE_SLOT( e3, V3Third01110CB8, "?handle@Rva005E2620@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E2310@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E25F0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?bfmeGoEIBd@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?get@Rva005F5490@@QAEHXZ" )

#define V3Third01110CF8_SLOTS \
	BFME_TABLE_SLOT( e0, V3Third01110CF8, "??_EButterflyDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( e1, V3Third01110CF8, "?LoadPostProcess@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Third01110CF8, "?GetSnapshotName@ButterflyDrawModuleInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( e3, V3Third01110CF8, "?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define Rva005EBAB0_SLOTS \
	BFME_TABLE_SLOT( e0, V3Third01110CF8, "?handle@Rva005EBAF0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( e1, V3Third01110CF8, "?b_005f0910@@YAXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Third01110CF8, "?name@Rva005E2680Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( e3, V3Third01110CF8, "?handle@Rva005E2690@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E2370@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E2670Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?bfmeGoEIBa@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?get@Rva005F0CA0@@QAEHXZ" )

#define V3Third011106F4_SLOTS \
	virtual void e0() = 0; \
	virtual void e1() = 0; \
	virtual void e2() = 0; \
	virtual void e3() = 0;

#define Rva005ED870_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_G?$DefaultParticleModule@$04@FXParticleSystem@@UAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0; \
	virtual void a4() = 0; \
	BFME_TABLE_SLOT( a5, V3Slot0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	virtual void a6() = 0;

#define Rva005EC160_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_G?$DefaultModule@$00@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?dup_005e7310@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?clone@Rva005EC160@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeRefresh@Gen_005ee5a0@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?create@HostY005E7360@@QAEPAVGenY005E7360@@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005EB4F0@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?Rva005E7320Empty@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?name@Rva005E7330Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E7340@@WBM@AEXXZ" )

#define Rva005EC600_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_G?$DefaultModule@$02@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?d_005E2FF0@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005EC580@@QAEPAVGen005EC600@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005FDAC0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?get@Rva005E3000FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?get@Rva005E3010Offset20@@QBEPAXXZ" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?create@HostY005E6030@@QAEPAVGenY005E6030@@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E6140@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?Rva005E3020Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?m@Gen_005e3030@@QAEIXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E3040@@WBM@AEXXZ" )

#define Rva005EC870_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_G?$DefaultModule@$01@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E75D0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005EC7F0@@QAEPAVGen005EC870@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?create@HostY005E7620@@QAEPAVGenY005E7620@@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005EB560@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?Rva005E75E0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?name@Rva005E75F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E7600@@WBM@AEXXZ" )

#define Rva005ECAB0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "?destroy@?$Rva005E4EA0Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?update@Rva005FE480Owner@@QAEXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?create@HostY005E6160@@QAEPAVGenY005E6160@@XZ" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E30D0@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?Rva005E30B0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?name@Rva005E30C0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E30E0@@WBM@AEXXZ" )

#define Rva005ECF60_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "?destroy@?$Rva005EB670Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E78F0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?clone@Rva005ECF60@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeRefresh@Gen_00600710@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?create@HostY005E7940@@QAEPAVGenY005E7940@@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005EB5D0@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?Rva005E7900Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?name@Rva005E7910Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E7920@@WBM@AEXXZ" )

#define Rva005ED7D0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E6AD0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E3420Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005ED750@@QAEPAVGen005ED7D0@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E6A80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E3440@@WBM@AEXXZ" )

#define Rva005ED980_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E6BD0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E3540Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005ED900@@QAEPAVGen005ED980@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?get@Rva005E3550Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E6B80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E3570@@WBM@AEXXZ" )

#define Rva005EDB10_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E6CD0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E3660Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005EDA90@@QAEPAVGen005EDB10@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E6C80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E3680@@WBM@AEXXZ" )

#define Rva005EDC80_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E6DD0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E3760Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005EDC00@@QAEPAVGen005EDC80@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E6D80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E3780@@WBM@AEXXZ" )

#define Rva005EDDE0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E6ED0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E3880Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005EDD60@@QAEPAVGen005EDDE0@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?bfmeDraw1253@BfmeA1253@@QAEXUBfmeVec1253@@@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?getPosition@CylinderEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@MMMM@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?Rva005F93F0CylinderCallback@Rva005F93F0CylinderCallbackView@FXParticleSystem@@UAE?AURva005F93F0Coord3D@2@PBURva005F93F0Input@2@MI@Z" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E6E80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E38A0@@WBM@AEXXZ" )

#define Rva005ECCC0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GLifeEventModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?slot01@Rva005FC450LifeEventFamily@@UAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005ECC40@@QAEPAVGen005ECCC0@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005FC540@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?create@HostY005E6290@@QAEPAVGenY005E6290@@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2W, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E64F0@@WCA@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?Rva005E3140Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?name@Rva005E3150Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E3160@@WCA@AEXXZ" )

#define Rva005ED0D0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GGen_dtor_005e70a0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?slot1@Rva005FCF70TerrainCollisionFamily@@UAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005ED050@@QAEPAVGen005ED0D0@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?DoXfer@TerrainCollisionModule@FXParticleSystem@@UAEXAAVXfer@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?create@HostY005E4C10@@QAEPAVGenY005E4C10@@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2W, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E6560@@WCA@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?Rva005E31D0NoOp@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?name@Rva005E31E0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E31F0@@WCA@AEXXZ" )

#define Rva005EA400_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GGen_dtor_005ea4d0@@UAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0; \
	virtual void a4() = 0; \
	virtual void a5() = 0;

#define Rva005EA6C0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GGen_dtor_005ea790@@UAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0; \
	virtual void a4() = 0; \
	virtual void a5() = 0;

#define Rva005EA920_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "?destroy@?$Rva005EA950Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0;

#define Rva005EAB80_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "?destroy@?$Rva005EAC50Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0; \
	virtual void a4() = 0; \
	virtual void a5() = 0; \
	virtual void a6() = 0; \
	virtual void a7() = 0; \
	virtual void a8() = 0; \
	virtual void a9() = 0; \
	virtual void a10() = 0;

#define Rva005EADE0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "?destroy@?$Rva005EAE10Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0;

#define Rva005EA2E0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GRva005E7540@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?update@Rva005EE6D0Owner@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EA2B0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005EE7B0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0N, "?test@Rva005EE460Owner@@QBE_NH@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0N, "?get@Rva005E74B0FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E74F0@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?run@Rva005E74C0Noop@@QAEXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E74D0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E74E0@@WM@AEXXZ" )

#define Rva005EA560_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GGen_dtor_005e5f50@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?updateEF4@Rva005EF2F0@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?make@U4Maker005EA530@@QAEPAVU4Made005EA530@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005EFA40@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0N, "?predicate@Rva005EF4B0PredicateClass@@QAE_NH@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0N, "?get@Rva005E5EF0FieldAddress@@QAEPADXZ" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E5F20@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?Rva005E5F00Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E5F10Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E5F30@@WM@AEXXZ" )

#define Rva005EA820_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GRva005E8260@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?method@Rva005FDC70Owner@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EA7F0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005FDBC0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E8210@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?Rva005E81E0Empty@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E81F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E8200@@WM@AEXXZ" )

#define Rva005EAA80_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GRva005E7860@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?update@T4Host005FF710@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EAA50@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005FFA00@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0N, "?get@Rva005E7770FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a5, V3Slot0N, "?get@Rva005E7780FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a6, V3Slot0N, "?get@Rva005E7790FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a7, V3Slot0N, "?get@Rva005E77A0FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a8, V3Slot0N, "?get@Rva005E77B0FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a9, V3Slot0N, "?Set_Y_Translation@Matrix3D@@QAEXM@Z" ) \
	BFME_TABLE_SLOT( a10, V3Slot0N, "?get@Rva005E77D0DwordField@@QBEIXZ" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E7800@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?Rva005E77E0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E77F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E7810@@WM@AEXXZ" )

#define Rva005EACE0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GRva005E83B0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?method@Rva005FED60Wind@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EACB0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005FE940@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E8360@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?b_005e8330@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E8340Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E8350@@WM@AEXXZ" )

#define Rva005EB1C0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GRva005E7C50@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?update@T4Host00600400@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EB190@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?handle@Rva005E7BF0@@UAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0N, "?get@Rva005E7B60FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a5, V3Slot0N, "?get@Rva005E7B70FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a6, V3Slot0N, "?get@Rva005E7B80FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a7, V3Slot0N, "?getBoundingCircleRadius@GeometryInfo@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a8, V3Slot0N, "?Get_Point_Size@PointGroupClass@@QAEMXZ" ) \
	BFME_TABLE_SLOT( a9, V3Slot0N, "?setFrameToEvaluate@Script@@QAEXI@Z" ) \
	BFME_TABLE_SLOT( a10, V3Slot0N, "?get@Rva005E7BC0DwordField@@QBEIXZ" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E7C00@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?Rva005E7BD0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E7BE0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E7BF0@@WM@AEXPAVBfmeSeedTarget@@@Z" )

#define Rva005EAF40_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GGen_dtor_005e6430@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?slot01@ParticleModuleState005FC800@@UAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EAF10@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005FC640@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1W, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E6400@@WBA@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?b_005e63e0@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?m@Gen_005e63f0@@QAEIXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E6410@@WBA@AEXXZ" )

#define Rva005EB2F0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GGen_dtor_005e5670@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?update@ParticleTerrainCollisionModule@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EB2C0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005FD190@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1W, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E5650@@WBA@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?Rva005E5620Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E5630Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E5640@@WBA@AEXXZ" )

#define Rva005ED4E0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E67F0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E3AB0@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?create@Host005ED460@@QAEPAVGen005ED4E0@@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?Rva005F9810Velocity@HemisphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E67A0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E3AC0@@WBI@AEXXZ" )

#define V3_BASE_TWO_SLOT( NAME )                                          \
	class NAME : public V3Slot0, public V3Slot1                           \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
	};

// third base, added by the derived class, at 0x18
#define V3_DERIVED_ADDS_THIRD( NAME, BASE, THIRD )                        \
	class THIRD                                                           \
	{                                                                     \
	public:                                                               \
		__forceinline void *tableSelf() { return this; }                  \
		THIRD##_SLOTS                                                     \
		~THIRD() {}                                                       \
	};                                                                    \
	class NAME : public BASE, public THIRD                                \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
		NAME##_SLOTS                                                      \
	};                                                                    \
	NAME::NAME( const NAME &o ) : BASE( o ) {}

V3_BASE_TWO_SLOT( Rva005EB7B0 )
V3_BASE_TWO_SLOT( Rva005ED8B0 )

V3_DERIVED_ADDS_THIRD( Rva005EB730, Rva005EB7B0, V3Third01110920 )
V3_DERIVED_ADDS_THIRD( Rva005EB8B0, Rva005EB7B0, V3Third01110C78 )
V3_DERIVED_ADDS_THIRD( Rva005EB9B0, Rva005EB7B0, V3Third01110CB8 )
V3_DERIVED_ADDS_THIRD( Rva005EBAB0, Rva005EB7B0, V3Third01110CF8 )
V3_DERIVED_ADDS_THIRD( Rva005ED870, Rva005ED8B0, V3Third011106F4 )

// ------------------------------------------------------------------- shape B

// base covering slots 0, 0x14, 0x18, 0x1C
#define V3_BASE_FOUR_SLOT( NAME )                                         \
	class NAME : public V3Slot0, public V3Slot1,                          \
	             public V3Slot2, public V3Slot3                           \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
	};

// base covering slots 0, 0x14, 0x18, 0x20
#define V3_BASE_FOUR_SLOT_WIDE( NAME )                                    \
	class NAME : public V3Slot0, public V3Slot1,                          \
	             public V3Slot2W, public V3Slot3                          \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
	};

#define V3_DERIVED_PLAIN( NAME, BASE )                                    \
	class NAME : public BASE                                              \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
		NAME##_SLOTS                                                      \
	};                                                                    \
	NAME::NAME( const NAME &o ) : BASE( o ) {}

V3_BASE_FOUR_SLOT( Rva005EC1A0 )
V3_BASE_FOUR_SLOT( Rva005EC640 )
V3_BASE_FOUR_SLOT( Rva005EC8B0 )
V3_BASE_FOUR_SLOT( Rva005ECAF0 )
V3_BASE_FOUR_SLOT( Rva005ECFA0 )
V3_BASE_FOUR_SLOT( Rva005ED810 )
V3_BASE_FOUR_SLOT( Rva005ED9C0 )
V3_BASE_FOUR_SLOT( Rva005EDB50 )
V3_BASE_FOUR_SLOT( Rva005EDCC0 )
V3_BASE_FOUR_SLOT( Rva005EDE20 )
V3_BASE_FOUR_SLOT_WIDE( Rva005ECD00 )
V3_BASE_FOUR_SLOT_WIDE( Rva005ED110 )

V3_DERIVED_PLAIN( Rva005EC160, Rva005EC1A0 )
V3_DERIVED_PLAIN( Rva005EC600, Rva005EC640 )
V3_DERIVED_PLAIN( Rva005EC870, Rva005EC8B0 )
V3_DERIVED_PLAIN( Rva005ECAB0, Rva005ECAF0 )
V3_DERIVED_PLAIN( Rva005ECF60, Rva005ECFA0 )
V3_DERIVED_PLAIN( Rva005ED7D0, Rva005ED810 )
V3_DERIVED_PLAIN( Rva005ED980, Rva005ED9C0 )
V3_DERIVED_PLAIN( Rva005EDB10, Rva005EDB50 )
V3_DERIVED_PLAIN( Rva005EDC80, Rva005EDCC0 )
V3_DERIVED_PLAIN( Rva005EDDE0, Rva005EDE20 )
V3_DERIVED_PLAIN( Rva005ECCC0, Rva005ECD00 )
V3_DERIVED_PLAIN( Rva005ED0D0, Rva005ED110 )

// Vftables the copy constructors below stamp; g_ names stand for addresses without a declarable name.
extern "C" void *__identifier("??_7V3NodeHead@@6B@")[];
#define bfmeVftCUAb __identifier("??_7V3NodeHead@@6B@")
// retired debt: ?g_0110F9AC@@3QBDB replaced with ??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@
extern "C" const char __identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@")[];
// retired debt: ?g_011106F4@@3QBDB replaced with ??_7ParticleModuleSnapshotSlice@FXParticleSystem@@6B@
extern "C" const char __identifier("??_7ParticleModuleSnapshotSlice@FXParticleSystem@@6B@")[];
// retired debt: ?g_01111828@@3QBDB replaced with ??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BParticleModuleCategorySlice@1@@
extern "C" const char __identifier("??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BParticleModuleCategorySlice@1@@")[];
// retired debt: ?g_0111182C@@3QBDB replaced with ??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BT1A1_005DD290@@@
extern "C" const char __identifier("??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BT1A1_005DD290@@@")[];
#define g_0111182C __identifier("??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BT1A1_005DD290@@@")
// retired debt: ?g_01111824@@3QBDB replaced with
// ??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BParticleModuleSnapshotSlice@1@@
// (dir32_addresses.csv records that table at 0x01111824)
extern "C" const char __identifier("??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BParticleModuleSnapshotSlice@1@@")[];
#define g_01111824 __identifier("??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BParticleModuleSnapshotSlice@1@@")
// Gate debt ?g_011132E8@@3QBDB: reference ??_7LightningEmissionModule@FXParticleSystem@@6BParticleModuleSnapshotSlice@1@@.
extern "C" void *__identifier("??_7LightningEmissionModule@FXParticleSystem@@6BParticleModuleSnapshotSlice@1@@")[];
// retired debt: ?g_011132EC@@3QBDB replaced with ??_7LightningEmissionModule@FXParticleSystem@@6BParticleModuleCategorySlice@1@@
extern "C" const char __identifier("??_7LightningEmissionModule@FXParticleSystem@@6BParticleModuleCategorySlice@1@@")[];
// Retire ?g_011132D4@@3QBDB: use ??_7LightningEmissionModule@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7LightningEmissionModule@FXParticleSystem@@6B@")[];
// retired debt: ?g_011132F0@@3QBDB replaced with ??_7LightningEmissionModule@FXParticleSystem@@6BT1A1_005DD290@@@
extern "C" const char __identifier("??_7LightningEmissionModule@FXParticleSystem@@6BT1A1_005DD290@@@")[];
extern const char g_Va01112420[], g_Va0111241C[], g_Va01112418[], g_Va01112404[];

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls these functions here instead of expanding them.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::TrackingPtr( const TrackingPtr<FXParticleSystem::ParticleSystem> & );
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

struct Rva005EDFA0FirstBase
{
	Rva005EDFA0FirstBase( const Rva005EDFA0FirstBase & );

	void *m_vftable;
	TrackingPtr<FXParticleSystem::ParticleSystem> m_node;
	int m_value;
};

class Rva005EDFA0SecondBase
{
public:
	Rva005EDFA0SecondBase( const Rva005EDFA0SecondBase & )
		: m_vftable( (void *)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@") )
	{
	}

	void *m_vftable;
};

class Rva005EDFA0ThirdBase
{
public:
	Rva005EDFA0ThirdBase( const Rva005EDFA0ThirdBase & )
		: m_vftable( (void *)__identifier("??_7ParticleModuleSnapshotSlice@FXParticleSystem@@6B@") )
	{
	}

	void *m_vftable;
};

class Rva005EDFA0Middle
	: public Rva005EDFA0FirstBase,
	  public Rva005EDFA0SecondBase,
	  public Rva005EDFA0ThirdBase
{
public:
	Rva005EDFA0Middle( const Rva005EDFA0Middle & );
};

namespace FXParticleSystem
{

class LightningEmissionInfo
{
public:
	LightningEmissionInfo( const LightningEmissionInfo & );

	void *m_vftable;
};

}

class Rva005EDFA0
	: public Rva005EDFA0Middle,
	  public FXParticleSystem::LightningEmissionInfo
{
public:
	Rva005EDFA0( const Rva005EDFA0 & );
};

// ??0Rva005EDFA0Middle@@QAE@ABV0@@Z absent-from-retail (inlined into the matched copy constructor)
Rva005EDFA0Middle::Rva005EDFA0Middle(
	const Rva005EDFA0Middle &other)
	: Rva005EDFA0FirstBase( other ),
	  Rva005EDFA0SecondBase( other ),
	  Rva005EDFA0ThirdBase( other )
{
	Rva005EDFA0FirstBase::m_vftable = (void *)g_0111182C;
	Rva005EDFA0SecondBase::m_vftable = (void *)__identifier("??_7?$DefaultParticleModule@$04@FXParticleSystem@@6BParticleModuleCategorySlice@1@@");
	Rva005EDFA0ThirdBase::m_vftable = (void *)g_01111824;
}

// ??0Rva005EDFA0FirstBase@@QAE@ABV0@@Z absent-from-retail (inlined into the matched copy constructor)
Rva005EDFA0FirstBase::Rva005EDFA0FirstBase(
	const Rva005EDFA0FirstBase &other)
	: m_vftable( bfmeVftCUAb ),
	  m_node( other.m_node ),
	  m_value( other.m_value )
{
}

Rva005EDFA0::Rva005EDFA0( const Rva005EDFA0 &other )
	: Rva005EDFA0Middle( other ), FXParticleSystem::LightningEmissionInfo( other )
{
	Rva005EDFA0FirstBase::m_vftable = (void *)__identifier("??_7LightningEmissionModule@FXParticleSystem@@6BT1A1_005DD290@@@");
	Rva005EDFA0SecondBase::m_vftable = (void *)__identifier("??_7LightningEmissionModule@FXParticleSystem@@6BParticleModuleCategorySlice@1@@");
	Rva005EDFA0ThirdBase::m_vftable = (void *)__identifier("??_7LightningEmissionModule@FXParticleSystem@@6BParticleModuleSnapshotSlice@1@@");
	FXParticleSystem::LightningEmissionInfo::m_vftable = (void *)__identifier("??_7LightningEmissionModule@FXParticleSystem@@6B@");
}

class Rva005EDF60 : public Rva005EDFA0
{
public:
	Rva005EDF60( const Rva005EDF60 & );
};

Rva005EDF60::Rva005EDF60( const Rva005EDF60 &other )
	: Rva005EDFA0( other )
{
	Rva005EDFA0FirstBase::m_vftable = (void *)g_Va01112420;
	Rva005EDFA0SecondBase::m_vftable = (void *)g_Va0111241C;
	Rva005EDFA0ThirdBase::m_vftable = (void *)g_Va01112418;
	FXParticleSystem::LightningEmissionInfo::m_vftable = (void *)g_Va01112404;
}

// ------------------------------------- shape B over narrower base layouts
//
// Same source shape, same 46-byte skeleton minus the stores it does not make:
// the forwarded-to base has two or three polymorphic subobjects instead of
// four, so the body is 32 or 39 bytes.  The slot offsets say how wide each
// piece is -- {0, 8} needs a first base of eight bytes, {0, 8, 0xC} adds a
// four-byte second, {0, 8, 0x10} an eight-byte one, {0, 0x14, 0x18} is the
// wide first base again.  Every one of these callees is a neighbouring row of
// the same gen_asm file, and each has been disassembled far enough to confirm
// it stamps exactly the slots its caller re-stamps.

#define V3_BASE_TWO_SLOT_N( NAME )                                        \
	class NAME : public V3Slot0N, public V3Slot1                          \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
	};

#define V3_BASE_THREE_SLOT_N( NAME )                                      \
	class NAME : public V3Slot0N, public V3Slot1, public V3Slot2          \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
	};

#define V3_BASE_THREE_SLOT_NW( NAME )                                     \
	class NAME : public V3Slot0N, public V3Slot1W, public V3Slot2         \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
	};

#define V3_BASE_THREE_SLOT_W( NAME )                                      \
	class NAME : public V3Slot0, public V3Slot1, public V3Slot2           \
	{                                                                     \
	public:                                                               \
		NAME( const NAME & );                                             \
	};

V3_BASE_TWO_SLOT_N( Rva005EA430 )
V3_BASE_TWO_SLOT_N( Rva005EA6F0 )
V3_BASE_TWO_SLOT_N( Rva005EA9B0 )
V3_BASE_TWO_SLOT_N( Rva005EABB0 )
V3_BASE_TWO_SLOT_N( Rva005EAE70 )

// This one is matched under another name and takes its source by pointer.
class BfmeDerivedZL : public V3Slot0N, public V3Slot1, public V3Slot2
{
public:
	BfmeDerivedZL( BfmeDerivedZL * );
};
V3_BASE_THREE_SLOT_N( Rva005EA590 )
V3_BASE_THREE_SLOT_N( Rva005EA850 )
V3_BASE_THREE_SLOT_N( Rva005EAAB0 )
V3_BASE_THREE_SLOT_N( Rva005EAD10 )
V3_BASE_THREE_SLOT_N( Rva005EB1F0 )

V3_BASE_THREE_SLOT_NW( Rva005EAF70 )
V3_BASE_THREE_SLOT_NW( Rva005EB320 )

V3_BASE_THREE_SLOT_W( Rva005ED3E0 )

V3_DERIVED_PLAIN( Rva005EA400, Rva005EA430 )
V3_DERIVED_PLAIN( Rva005EA6C0, Rva005EA6F0 )
V3_DERIVED_PLAIN( Rva005EA920, Rva005EA9B0 )
V3_DERIVED_PLAIN( Rva005EAB80, Rva005EABB0 )
V3_DERIVED_PLAIN( Rva005EADE0, Rva005EAE70 )

class Rva005EA2E0 : public BfmeDerivedZL
{
public:
	Rva005EA2E0( const Rva005EA2E0 & );
	Rva005EA2E0_SLOTS
};
Rva005EA2E0::Rva005EA2E0( const Rva005EA2E0 &o ) : BfmeDerivedZL( ( BfmeDerivedZL * )&o ) {}
V3_DERIVED_PLAIN( Rva005EA560, Rva005EA590 )
V3_DERIVED_PLAIN( Rva005EA820, Rva005EA850 )
V3_DERIVED_PLAIN( Rva005EAA80, Rva005EAAB0 )
V3_DERIVED_PLAIN( Rva005EACE0, Rva005EAD10 )
V3_DERIVED_PLAIN( Rva005EB1C0, Rva005EB1F0 )

V3_DERIVED_PLAIN( Rva005EAF40, Rva005EAF70 )
V3_DERIVED_PLAIN( Rva005EB2F0, Rva005EB320 )

V3_DERIVED_PLAIN( Rva005ED4E0, Rva005ED3E0 )
