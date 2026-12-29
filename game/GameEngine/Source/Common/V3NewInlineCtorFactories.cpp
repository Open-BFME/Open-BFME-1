// cl: /EHsc
//
// Seven members that allocate one object with `new` and construct it with a
// constructor the compiler INLINED, so the vptr stamping that constructor does
// is visible in the caller.  Retail, for the two-argument form:
//
//     push <SIZE> / call operator new / add esp,4 / mov esi,eax
//     test esi,esi / je null
//     push this / push <ARG> / mov ecx,esi / call <BASE CTOR>
//     mov [esi],   <VFTABLE 0>
//     mov [esi+8], <VFTABLE 8>
//     mov [esi+0xC],<VFTABLE 0xC>
//     mov eax,esi
//   null: return eax
//
// WHY THE CONSTRUCTOR IS INLINE HERE AND OUT OF LINE IN Q4NewOwnerFactories.cpp
// and V3CloneFactories.cpp: those bodies end at the `call` because the class
// they construct has its constructor in another translation unit, so nothing of
// it is visible.  These bodies continue with vptr stores, and a caller cannot
// stamp a callee's vptrs -- only the constructor itself can.  So the constructed
// class's constructor is defined where the factory is, it forwards to a base
// constructor that is NOT (that is the surviving `call`), and the stores after
// the call are the derived class's own vptr initialisation.
//
// THE CONSTRUCTED CLASSES ARE ALREADY IN THE TREE, by their vftables.  The five
// two-argument rows stamp {0, 8, 0xC}; 0x005E7420's triple 0x011124FC /
// 0x011124F8 / 0x011124E4 is the same triple 0x005EA2E0 stamps, and the other
// four match 0x005EAA80, 0x005EB1C0, 0x005EA820 and 0x005EACE0 the same way --
// all landed in V3CopyCtorForwarders.cpp.  So each of those classes has TWO
// constructors: a copy constructor that stayed out of line, and this
// two-argument one that did not.  The 0x005ECA20 row is the same story for
// 0x005ECAB0's four-slot triple-plus-one, with the copy constructor at
// 0x005ECAB0 itself as the callee.
//
// THE SIZE IS `sizeof`, exactly, because a plain `new` takes it as its operand.
// The slot offsets account for the first 0x10, 0x1C or 0x20 bytes of each
// class; the rest is carried as a size-only member, as Q4NewOwnerFactories.cpp
// does.
//
// The fs:[0] frame comes from `-EHsc`.  The pushed handler address and funcinfo
// are DIR32 operands copied from retail and claim nothing.
//
// IDENTITY IS NOT RECOVERED.  Every name is an address.

// ---- layout pieces; none of them emits a byte of any body here -------------

class V3Slot0	{ public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; ~V3Slot0() {} int m_a, m_b, m_c, m_d;  };
class V3Slot0N	{ public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; ~V3Slot0N() {} int m_a;  };
class V3Slot1	{ public: __forceinline void *tableSelf() { return this; } virtual void b0() = 0; ~V3Slot1() {}  };
class V3Slot2	{ public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; virtual void c1() = 0; virtual void c2() = 0; virtual void c3() = 0; ~V3Slot2() {}  };
class V3Slot3	{ public: __forceinline void *tableSelf() { return this; } virtual void d0() = 0; virtual void d1() = 0; virtual void d2() = 0; virtual void d3() = 0; ~V3Slot3() {}  };

// ---- the two-argument form -------------------------------------------------
//
// NAME is the factory's own address; BASE is the out-of-line constructor's.

extern "C" void __identifier("??_GRva005E7540@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@Rva005EE6D0Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EA2B0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005EE7B0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?test@Rva005EE460Owner@@QBE_NH@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E74B0FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E74F0@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?run@Rva005E74C0Noop@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E74D0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E74E0@@WM@AEXXZ")() throw(...);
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
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7800@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E77E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E77F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7810@@WM@AEXXZ")() throw(...);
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
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7C00@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E7BD0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E7BE0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7BF0@@WM@AEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E8260@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?method@Rva005FDC70Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EA7F0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FDBC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E8210@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E81E0Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E81F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E8200@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E83B0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?method@Rva005FED60Wind@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EACB0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FE940@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E8360@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005e8330@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E8340Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E8350@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GLightningDrawModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2780Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005EBCC0Object@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F4300@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?draw@LightningDraw005F43B0@@QAEHPAX0PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBc@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F42E0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E5A60@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F4160Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2790@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E27A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$06@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@Rva005FE480Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?clone@Rva005ECA20Object@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E6160@@QAEPAVGenY005E6160@@XZ")() throw(...);
extern "C" int __cdecl _purecall( void );
extern "C" void __identifier("?handle@Rva005E6270@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E30B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E30C0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E30E0@@WBM@AEXXZ")() throw(...);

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

#define Rva005E7420Object_SLOTS \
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

#define Rva005E76E0Object_SLOTS \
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

#define Rva005E7AD0Object_SLOTS \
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

#define Rva005E8150Object_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GRva005E8260@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?method@Rva005FDC70Owner@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EA7F0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005FDBC0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E8210@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?Rva005E81E0Empty@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E81F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E8200@@WM@AEXXZ" )

#define Rva005E82A0Object_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0N, "??_GRva005E83B0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0N, "?method@Rva005FED60Wind@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0N, "?clone@Rva005EACB0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0N, "?bfmeSeed@Gen_005FE940@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E8360@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?b_005e8330@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?name@Rva005E8340Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E8350@@WM@AEXXZ" )

#define Rva005EBCC0Object_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GLightningDrawModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E2780Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?clone@Rva005EBCC0Object@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005F4300@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?draw@LightningDraw005F43B0@@QAEHPAX0PAH@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?bfmeGoEIBc@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?get@Rva005F42E0@@QAEHXZ" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?handle@Rva005E5A60@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "?Rva005F4160Empty@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "?m@Gen_005e2790@@QAEIXZ" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "?handle@Rva005E27A0@@WBI@AEXXZ" )

#define Rva005ECA20Object_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_G?$DefaultModule@$06@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?update@Rva005FE480Owner@@QAEXXZ" ) \
	BFME_TABLE_SLOT( a2, V3Slot0, "?clone@Rva005ECA20Object@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, V3Slot1, "?create@HostY005E6160@@QAEPAVGenY005E6160@@XZ" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c1, V3Slot2, "_purecall" ) \
	BFME_TABLE_SLOT( c2, V3Slot2, "_purecall" ) \
	BFME_TABLE_SLOT( c3, V3Slot2, "_purecall" ) \
	BFME_TABLE_SLOT( d0, V3Slot3, "?handle@Rva005E6270@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, V3Slot3, "?Rva005E30B0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, V3Slot3, "?name@Rva005E30C0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, V3Slot3, "?handle@Rva005E30E0@@WBM@AEXXZ" )

#define V3_NEW_TWO_ARG_FACTORY( NAME, BASE, SIZE ) V3_NEW_TWO_ARG_FACTORY_OF( NAME, BASE, class V3Host##NAME, SIZE )
#define V3_NEW_TWO_ARG_FACTORY_OF( NAME, BASE, OWNER, SIZE )                         \
	class V3Host##NAME;                                                    \
	class BASE : public V3Slot0N, public V3Slot1, public V3Slot2           \
	{                                                                      \
	public:                                                                \
		BASE( void *arg, OWNER *owner );                                   \
	};                                                                     \
	class NAME##Object : public BASE                                       \
	{                                                                      \
	public:                                                                \
		NAME##Object( void *arg, V3Host##NAME *owner )                     \
			: BASE( arg, ( OWNER * )( void * )owner ) {}                   \
		NAME##Object_SLOTS                                                 \
		char m_storage[ SIZE - 0x10 ];                                     \
	};                                                                     \
	class V3Host##NAME                                                     \
	{                                                                      \
	public:                                                                \
		NAME##Object *create( void *arg );                                 \
	};                                                                     \
	NAME##Object *V3Host##NAME::create( void *arg )                        \
	{                                                                      \
		return new NAME##Object( arg, this );                              \
	}

V3_NEW_TWO_ARG_FACTORY( Rva005E7420, Rva005EE8A0, 0x5c )
V3_NEW_TWO_ARG_FACTORY( Rva005E76E0, Rva005FFAC0, 0x2c )
V3_NEW_TWO_ARG_FACTORY( Rva005E7AD0, Rva005EB1F0, 0x44 )
V3_NEW_TWO_ARG_FACTORY_OF( Rva005E8150, BfmeThing947A, struct BfmeSrc947, 0x14 )
V3_NEW_TWO_ARG_FACTORY_OF( Rva005E82A0, BfmeThing947B, struct BfmeSrc947, 0x14 )

// ---- the clone form: one argument, and it is the receiver ------------------

class Rva005EBD40 : public V3Slot0, public V3Slot1, public V3Slot2
{
public:
	Rva005EBD40( const Rva005EBD40 & );
};

class Rva005EBCC0Object : public Rva005EBD40
{
public:
	Rva005EBCC0Object( const Rva005EBCC0Object &o ) : Rva005EBD40( o ) {}
	Rva005EBCC0Object *clone() const;
	Rva005EBCC0Object_SLOTS
	char m_storage[ 0x8e4 - 0x1c ];
};

Rva005EBCC0Object *Rva005EBCC0Object::clone() const
{
	return new Rva005EBCC0Object( *this );
}

class Rva005ECAB0 : public V3Slot0, public V3Slot1, public V3Slot2, public V3Slot3
{
public:
	Rva005ECAB0( const Rva005ECAB0 & );
};

class Rva005ECA20Object : public Rva005ECAB0
{
public:
	Rva005ECA20Object( const Rva005ECA20Object &o ) : Rva005ECAB0( o ) {}
	Rva005ECA20Object *clone() const;
	Rva005ECA20Object_SLOTS
	char m_storage[ 0x64 - 0x20 ];
};

Rva005ECA20Object *Rva005ECA20Object::clone() const
{
	return new Rva005ECA20Object( *this );
}
