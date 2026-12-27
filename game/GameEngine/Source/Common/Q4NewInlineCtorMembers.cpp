// cl: /EHsc
//
// Nine 99-byte __thiscall members that allocate an object, run ONE out-of-line
// constructor on it, and then store THREE .rdata addresses at +0, +0x14, +0x18:
//
//     push <SIZE> / mov edi,ecx / call operator new / mov esi,eax
//     test / je null
//     push edi / mov ecx,esi / call <BASE CTOR>
//     mov [esi],<V0> / mov [esi+0x14],<V1> / mov [esi+0x18],<V2>
//     return esi              (null path returns 0)
//
// WHAT THE BYTES SHOW.  Same `return new T(this)` as Q4NewOwnerFactories.cpp
// with T's constructor INLINED instead of called: one out-of-line base
// constructor taking the receiver, then three constant stores.  The three
// constants are vftables -- 0x00D11D9C, 0x00D11DB0 and 0x00D11DB4 for the
// first member are a contiguous .rdata run of 4, 1 and 8 code pointers, and
// every member's trio is contiguous the same way.
//
// THE STORE ORDER DECIDES MEMBER AGAINST BASE, AND IT COST A REFUTATION.
// Three vptrs at 0, 0x14 and 0x18 look like a class with three polymorphic
// BASES, but that spelling emits the two SECONDARY vptrs first and the primary
// last -- the exact reverse of retail.  MSVC's constructor order is: base
// constructors, then this class's own vptrs, then MEMBER constructors.  Retail
// stores +0 first and +0x14, +0x18 after, so +0x14 and +0x18 belong to member
// subobjects whose (inlined, trivial) constructors run after the derived vptr
// is planted.  Multiple inheritance is REFUTED here by instruction order alone.
//
// So each class is: one polymorphic base at 0 whose constructor is out of line
// and takes the receiver, occupying 0x14 bytes; a polymorphic member at 0x14;
// a polymorphic member at 0x18; and, where SIZE exceeds 0x1c, trailing bytes.
// The trailing bytes are attributed to the constructed class because the vptr
// offsets fix everything below 0x1c -- which class actually owns them is NOT
// decided by the bytes.  The derived class must override something, or MSVC
// would reuse the base's vftable and emit no store at +0 at all; that is why
// one override is declared.  The virtual COUNTS here are minimal placeholders:
// the real slot counts are visible in .rdata but nothing in these 99 bytes
// depends on them, so they are not claimed.
//
// THE VARYING AXIS IS TWO FIELDS: the allocation size and the base
// constructor's REL32.  Nine members, nine distinct constructors, sizes
// 0x1c (x4), 0x5c, 0x40, 0x28, 0x34 (x2) -- the repeats pair with different
// callees, so the fields are independent.  The three vftable addresses are
// DIR32 operands copied from retail and are NOT evidence; they do force the
// model, though: nine distinct address trios at the same three sites means
// nine distinct classes, and one class reused would gate green while failing
// verify_dir32_consistency.
//
// IDENTITY IS NOT RECOVERED.  Every name is address-derived.
//
extern "C" void __identifier("??_G?$DefaultModule@$05@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E24F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005EB6B0@@QAEPAVGenX005EB6B0@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva005F31A0@@QAEHAAVRenderInfoClass@@PBVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBb@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F30D0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E5880@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005f3050@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2500@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2510@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GStreakDrawModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2570Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005EB830@@QAEPAVGenX005EB830@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z")() throw(...);
extern "C" void __identifier("?render@Rva005F8010@@QAEHAAVRenderInfoClass@@PBUBounds005F8010@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBe@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F7F30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E58E0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F7ED0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2580Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2590@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GQuadDrawModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E25F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005EB930@@QAEPAVGenX005EB930@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBd@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F5490@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E5940@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F5430@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2600@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2620@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GButterflyDrawModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2670Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005EBA30@@QAEPAVGenX005EBA30@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z")() throw(...);
extern "C" void __identifier("?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBa@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F0CA0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E59A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005f0910@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2680Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2690@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_G?$DefaultParticleModule@$05@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E26F0Ret@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005EBB30@@QAEPAVGenX005EBB30@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F67A0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?slot4@Rva005F6ED0@@QAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?selectModelNameAt005F6B60@Rva005F6B60Owner@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva005E2700@@QBEHXZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E5A00@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?d_005F67E0@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2710@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2720@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e65e0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E39C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005ED230@@QAEPAVGenX005ED230@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E65C0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E39D0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e66d0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3AB0@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005ED360@@QAEPAVGenX005ED360@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005FA670Velocity@SphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E66B0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3AC0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e68b0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3C30Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005ED510@@QAEPAVGenX005ED510@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getVelocity@CylindricalEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6890@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3C40@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e69a0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3D30Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?create@HostX005ED630@@QAEPAVGenX005ED630@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeMake1285@BfmeA1285@@QAEPAXPAXHPAVBfmeSink1285@@@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6980@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3D40@@WBI@AEXXZ")() throw(...);

// A table slot is a plain jump to the body the retail table holds.  The body is
// reached through the base whose table the slot belongs to, so "this" keeps the
// offset the caller passed.
#define BFME_TABLE_SLOT( METHOD, BASE, SYMBOL )                               \
	virtual void METHOD()                                                     \
	{                                                                         \
		struct Body {};                                                       \
		union { void (*symbol)(); void (Body::*member)(); } call;             \
		call.symbol = (void (*)())&__identifier( SYMBOL );                    \
		(reinterpret_cast<Body &>(static_cast<BASE &>(*this)).*call.member)(); \
	}

#define Q4_GENX_SLOTS_005EB6B0 \
	BFME_TABLE_SLOT( b0, BaseX005EB6B0, "??_G?$DefaultModule@$05@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005EB6B0, "?Rva005E24F0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005EB6B0, "?create@HostX005EB6B0@@QAEPAVGenX005EB6B0@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005EB6B0, "?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005EB6B0, "?method@Rva005F31A0@@QAEHAAVRenderInfoClass@@PBVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( b5, BaseX005EB6B0, "?bfmeGoEIBb@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( b6, BaseX005EB6B0, "?get@Rva005F30D0@@QAEHXZ" )

#define Q4_MIDX_SLOTS_005EB6B0 \
	BFME_TABLE_SLOT( m0, MidX005EB6B0, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005EB6B0 \
	BFME_TABLE_SLOT( t0, TailX005EB6B0, "?handle@Rva005E5880@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005EB6B0, "?b_005f3050@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005EB6B0, "?m@Gen_005e2500@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005EB6B0, "?handle@Rva005E2510@@WBI@AEXXZ" )

#define Q4_GENX_SLOTS_005EB830 \
	BFME_TABLE_SLOT( b0, BaseX005EB830, "??_GStreakDrawModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005EB830, "?Rva005E2570Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005EB830, "?create@HostX005EB830@@QAEPAVGenX005EB830@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005EB830, "?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005EB830, "?render@Rva005F8010@@QAEHAAVRenderInfoClass@@PBUBounds005F8010@@PAH@Z" ) \
	BFME_TABLE_SLOT( b5, BaseX005EB830, "?bfmeGoEIBe@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( b6, BaseX005EB830, "?get@Rva005F7F30@@QAEHXZ" )

#define Q4_MIDX_SLOTS_005EB830 \
	BFME_TABLE_SLOT( m0, MidX005EB830, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005EB830 \
	BFME_TABLE_SLOT( t0, TailX005EB830, "?handle@Rva005E58E0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005EB830, "?Rva005F7ED0@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005EB830, "?name@Rva005E2580Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005EB830, "?handle@Rva005E2590@@WBI@AEXXZ" )

#define Q4_GENX_SLOTS_005EB930 \
	BFME_TABLE_SLOT( b0, BaseX005EB930, "??_GQuadDrawModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005EB930, "?Rva005E25F0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005EB930, "?create@HostX005EB930@@QAEPAVGenX005EB930@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005EB930, "?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005EB930, "?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( b5, BaseX005EB930, "?bfmeGoEIBd@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( b6, BaseX005EB930, "?get@Rva005F5490@@QAEHXZ" )

#define Q4_MIDX_SLOTS_005EB930 \
	BFME_TABLE_SLOT( m0, MidX005EB930, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005EB930 \
	BFME_TABLE_SLOT( t0, TailX005EB930, "?handle@Rva005E5940@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005EB930, "?Rva005F5430@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005EB930, "?m@Gen_005e2600@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005EB930, "?handle@Rva005E2620@@WBI@AEXXZ" )

#define Q4_GENX_SLOTS_005EBA30 \
	BFME_TABLE_SLOT( b0, BaseX005EBA30, "??_GButterflyDrawModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005EBA30, "?Rva005E2670Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005EBA30, "?create@HostX005EBA30@@QAEPAVGenX005EBA30@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005EBA30, "?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005EBA30, "?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( b5, BaseX005EBA30, "?bfmeGoEIBa@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( b6, BaseX005EBA30, "?get@Rva005F0CA0@@QAEHXZ" )

#define Q4_MIDX_SLOTS_005EBA30 \
	BFME_TABLE_SLOT( m0, MidX005EBA30, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005EBA30 \
	BFME_TABLE_SLOT( t0, TailX005EBA30, "?handle@Rva005E59A0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005EBA30, "?b_005f0910@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005EBA30, "?name@Rva005E2680Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005EBA30, "?handle@Rva005E2690@@WBI@AEXXZ" )

#define Q4_GENX_SLOTS_005EBB30 \
	BFME_TABLE_SLOT( b0, BaseX005EBB30, "??_G?$DefaultParticleModule@$05@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005EBB30, "?Rva005E26F0Ret@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005EBB30, "?create@HostX005EBB30@@QAEPAVGenX005EBB30@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005EBB30, "?bfmeSeed@Gen_005F67A0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005EBB30, "?slot4@Rva005F6ED0@@QAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( b5, BaseX005EBB30, "?selectModelNameAt005F6B60@Rva005F6B60Owner@@QAE?AVAsciiString@@XZ" ) \
	BFME_TABLE_SLOT( b6, BaseX005EBB30, "?get@Rva005E2700@@QBEHXZ" )

#define Q4_MIDX_SLOTS_005EBB30 \
	BFME_TABLE_SLOT( m0, MidX005EBB30, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005EBB30 \
	BFME_TABLE_SLOT( t0, TailX005EBB30, "?handle@Rva005E5A00@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005EBB30, "?d_005F67E0@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005EBB30, "?m@Gen_005e2710@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005EBB30, "?handle@Rva005E2720@@WBI@AEXXZ" )

#define Q4_GENX_SLOTS_005ED230 \
	BFME_TABLE_SLOT( b0, BaseX005ED230, "??_GGen_dtor_005e65e0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005ED230, "?Rva005E39C0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005ED230, "?create@HostX005ED230@@QAEPAVGenX005ED230@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005ED230, "?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005ED230, "?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" )

#define Q4_MIDX_SLOTS_005ED230 \
	BFME_TABLE_SLOT( m0, MidX005ED230, "?getInstance@?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005ED230 \
	BFME_TABLE_SLOT( t0, TailX005ED230, "?handle@Rva005E65C0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005ED230, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005ED230, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005ED230, "?handle@Rva005E39D0@@WBI@AEXXZ" )

#define Q4_GENX_SLOTS_005ED360 \
	BFME_TABLE_SLOT( b0, BaseX005ED360, "??_GGen_dtor_005e66d0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005ED360, "?Rva005E3AB0@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005ED360, "?create@HostX005ED360@@QAEPAVGenX005ED360@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005ED360, "?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005ED360, "?Rva005FA670Velocity@SphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z" )

#define Q4_MIDX_SLOTS_005ED360 \
	BFME_TABLE_SLOT( m0, MidX005ED360, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005ED360 \
	BFME_TABLE_SLOT( t0, TailX005ED360, "?handle@Rva005E66B0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005ED360, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005ED360, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005ED360, "?handle@Rva005E3AC0@@WBI@AEXXZ" )

#define Q4_GENX_SLOTS_005ED510 \
	BFME_TABLE_SLOT( b0, BaseX005ED510, "??_GGen_dtor_005e68b0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005ED510, "?Rva005E3C30Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005ED510, "?create@HostX005ED510@@QAEPAVGenX005ED510@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005ED510, "?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005ED510, "?getVelocity@CylindricalEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" )

#define Q4_MIDX_SLOTS_005ED510 \
	BFME_TABLE_SLOT( m0, MidX005ED510, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005ED510 \
	BFME_TABLE_SLOT( t0, TailX005ED510, "?handle@Rva005E6890@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005ED510, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005ED510, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005ED510, "?handle@Rva005E3C40@@WBI@AEXXZ" )

#define Q4_GENX_SLOTS_005ED630 \
	BFME_TABLE_SLOT( b0, BaseX005ED630, "??_GGen_dtor_005e69a0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseX005ED630, "?Rva005E3D30Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( b2, BaseX005ED630, "?create@HostX005ED630@@QAEPAVGenX005ED630@@XZ" ) \
	BFME_TABLE_SLOT( b3, BaseX005ED630, "?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b4, BaseX005ED630, "?bfmeMake1285@BfmeA1285@@QAEPAXPAXHPAVBfmeSink1285@@@Z" )

#define Q4_MIDX_SLOTS_005ED630 \
	BFME_TABLE_SLOT( m0, MidX005ED630, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILX_SLOTS_005ED630 \
	BFME_TABLE_SLOT( t0, TailX005ED630, "?handle@Rva005E6980@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailX005ED630, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, TailX005ED630, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailX005ED630, "?handle@Rva005E3D40@@WBI@AEXXZ" )

extern "C" void __identifier("??0Rva005EB730@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??0Rva005EB8B0@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??0Rva005EB9B0@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??0Rva005EBAB0@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??0Rva005EBBB0@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??0Rva005ED2B0@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??0Rva005ED3E0@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??0Rva005ED590@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??0Rva005ED6B0@@QAE@ABV0@@Z")() throw(...);

#define Q4_BASE_BODY_005EB6B0 "??0Rva005EB730@@QAE@ABV0@@Z"
#define Q4_BASE_BODY_005EB830 "??0Rva005EB8B0@@QAE@ABV0@@Z"
#define Q4_BASE_BODY_005EB930 "??0Rva005EB9B0@@QAE@ABV0@@Z"
#define Q4_BASE_BODY_005EBA30 "??0Rva005EBAB0@@QAE@ABV0@@Z"
#define Q4_BASE_BODY_005EBB30 "??0Rva005EBBB0@@QAE@ABV0@@Z"
#define Q4_BASE_BODY_005ED230 "??0Rva005ED2B0@@QAE@ABV0@@Z"
#define Q4_BASE_BODY_005ED360 "??0Rva005ED3E0@@QAE@ABV0@@Z"
#define Q4_BASE_BODY_005ED510 "??0Rva005ED590@@QAE@ABV0@@Z"
#define Q4_BASE_BODY_005ED630 "??0Rva005ED6B0@@QAE@ABV0@@Z"

#define Q4_MID( T )                                                       	class HostX##T;                                                       	class __declspec( novtable ) BaseX##T                                                        	{                                                                     	public:                                                               		__forceinline BaseX##T( HostX##T *owner )                          		{                                                                 			union { void (*symbol)(); void (BaseX##T::*member)( HostX##T * ); } call; 			call.symbol = &__identifier( Q4_BASE_BODY_##T );                			(this->*call.member)( owner );                                  		}                                      		virtual void b0() = 0;                                            		char m_data[ 0x10 ];                                              	};                                                                    	class MidX##T { public: Q4_MIDX_SLOTS_##T };                         	class TailX##T { public: Q4_TAILX_SLOTS_##T };

#define Q4_BODY( T, PAD )                                                 	class GenX##T : public BaseX##T                                       	{                                                                     	public:                                                               		GenX##T( HostX##T *owner ) : BaseX##T( owner ) { }                		Q4_GENX_SLOTS_##T                                                		MidX##T m_mid;                                                    		TailX##T m_tail;                                                  		PAD                                                               	};                                                                    	class HostX##T { public: GenX##T *create(); };                        	GenX##T *HostX##T::create() { return new GenX##T( this ); }

Q4_MID( 005EB6B0 )
Q4_BODY( 005EB6B0,  )

Q4_MID( 005EB830 )
Q4_BODY( 005EB830,  )

Q4_MID( 005EB930 )
Q4_BODY( 005EB930,  )

Q4_MID( 005EBA30 )
Q4_BODY( 005EBA30,  )

Q4_MID( 005EBB30 )
Q4_BODY( 005EBB30, char m_pad[ 0x40 ]; )

Q4_MID( 005ED230 )
Q4_BODY( 005ED230, char m_pad[ 0x24 ]; )

Q4_MID( 005ED360 )
Q4_BODY( 005ED360, char m_pad[ 0xc ]; )

Q4_MID( 005ED510 )
Q4_BODY( 005ED510, char m_pad[ 0x18 ]; )

Q4_MID( 005ED630 )
Q4_BODY( 005ED630, char m_pad[ 0x18 ]; )

