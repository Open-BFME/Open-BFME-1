// cl: /EHsc
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva005E5E20Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeAccept@BfmeSubAccept_00007289@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva005E5E30Named@@QBEPBDXZ")() throw(...);
// Retail leaves these slots pure: they hold __purecall (0x0088C500).
extern "C" int __cdecl _purecall(void);

//
// Seven 102-byte __thiscall members identical in shape to
// Q4NewInlineCtorMembers.cpp except that the receiver is ADJUSTED BY -0x14
// before it is handed to the constructor, plus one 105-byte sibling at
// 0x005E5D90 whose only size delta is `push 0x90` (5B) versus `push imm8`
// (2B) for the smaller allocations:
//
//     push <SIZE> / mov edi,ecx / call operator new / mov esi,eax
//     test / je null
//     add edi,-0x14 / push edi / mov ecx,esi / call <BASE CTOR>
//     mov [esi],<V0> / mov [esi+4],<V1> / mov [esi+<8 or 0xc>],<V2>
//     return esi
//
// WHAT THE BYTES SHOW.  `add edi,-0x14` is UNGUARDED: no null test precedes
// it, which is what a pointer adjustment on `this` looks like -- `this` cannot
// be null, so the compiler emits the subtraction bare.  A guarded adjust would
// mean a possibly-null pointer being converted; there is none here.  The
// adjustment is spelled as an explicit cast of `this - 0x14` rather than as a
// base-to-derived static_cast, because a cast asserts only the arithmetic the
// bytes show, while an inheritance spelling would additionally claim that this
// function's class is a base sitting at +0x14 of something.  What is certain
// is only that the constructor receives the receiver minus 0x14.
//
// The three constant stores are vftables again, and the store order is again
// +0 first -- so, exactly as in the sibling family, the two later ones are
// MEMBER subobjects and not secondary bases.  Here the base occupies only 4
// bytes (vptr, no data), so the members land at +4 and then at +8 or +0xc:
// five members put the third vptr at +8 (a 4-byte middle subobject) and two
// put it at +0xc (an 8-byte middle subobject).  That split is read straight
// off the displacement and is the only layout difference among the seven.
//
// THE VARYING AXIS IS THREE FIELDS: allocation size, third-vptr offset, and
// the base constructor's REL32.  Seven members, seven distinct constructors,
// sizes 0x10 (x2), 0x18, 0x1c, 0x28, 0x40, 0x4c; the two 0x10 members differ
// in their constructors, and the +0xc offset appears under two different sizes
// and two different constructors, so no field stands in for another.  As in
// the sibling family the vftable addresses are DIR32 operands copied from
// retail -- not evidence, but they force seven distinct classes.
//
// IDENTITY IS NOT RECOVERED.  Every name is address-derived; nothing here
// names the adjusted-to type, which is why it appears only as an incomplete
// `OwnerY<RVA>`.
//
extern "C" void __identifier("??_GGen_dtor_005e54b0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005EA190@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?createModule@Rva005E5590Template@@QAEPAXPAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E4CB0@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?rva005E4C90@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e4ca0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FD140@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005E7E30Deleting, "??1Rva005E7E60@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7E30Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005E9750@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?create@V3HostRva005E8150@@QAEPAVRva005E8150Object@@PAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E60D0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?b_005e60b0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E60C0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005FDB60Caller@@QAEXPAVRva005FDB60Target@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7FD0Deleting, "??1Rva005E8000@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7FD0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005E9BC0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?create@V3HostRva005E82A0@@QAEPAVRva005E82A0Object@@PAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6200@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E61E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E61F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FE8E0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e80a0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005E9DE0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?createModule@Rva005E6350Template@@QAEPAXPAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6330@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E6310@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e6320@@QAEIXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005FC5E0Caller@@QAEXPAVRva005FC5E0Target@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7C90Deleting, "??1Rva005E7CC0@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7C90Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005E92E0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?create@V3HostRva005E7420@@QAEPAVRva005E7420Object@@PAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7400@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E73E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E73F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeAccept@BfmeSubAccept_000061B3@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7F00Deleting, "??1Rva005E7F30@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7F00Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005E9970@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?create@V3HostRva005E76E0@@QAEPAVRva005E76E0Object@@PAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E76C0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E76A0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E76B0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FF940@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7A00Deleting, "??1Rva005E7A30@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7A00Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005EA020@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?create@V3HostRva005E7AD0@@QAEPAVRva005E7AD0Object@@PAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E79E0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E79C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e79d0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_006007A0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);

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

#define Q4_GENY_SLOTS_005E4C10 \
	BFME_TABLE_SLOT( b0, BaseY005E4C10, "??_GGen_dtor_005e54b0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseY005E4C10, "?clone@Rva005EA190@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( b2, BaseY005E4C10, "?createModule@Rva005E5590Template@@QAEPAXPAX@Z" )

#define Q4_MIDY_SLOTS_005E4C10 \
	BFME_TABLE_SLOT( m0, MidY005E4C10, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILY_SLOTS_005E4C10 \
	BFME_TABLE_SLOT( t0, TailY005E4C10, "?handle@Rva005E4CB0@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailY005E4C10, "?rva005E4C90@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailY005E4C10, "?m@Gen_005e4ca0@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, TailY005E4C10, "?bfmeSeed@Gen_005FD140@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Q4_GENY_SLOTS_005E6030 \
	BFME_TABLE_SLOT( b0, BaseY005E6030, "?destroy@?$Rva005E7E30Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseY005E6030, "?clone@Rva005E9750@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( b2, BaseY005E6030, "?create@V3HostRva005E8150@@QAEPAVRva005E8150Object@@PAX@Z" )

#define Q4_MIDY_SLOTS_005E6030 \
	BFME_TABLE_SLOT( m0, MidY005E6030, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILY_SLOTS_005E6030 \
	BFME_TABLE_SLOT( t0, TailY005E6030, "?handle@Rva005E60D0@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailY005E6030, "?b_005e60b0@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailY005E6030, "?name@Rva005E60C0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailY005E6030, "?invoke@Rva005FDB60Caller@@QAEXPAVRva005FDB60Target@@@Z" )

#define Q4_GENY_SLOTS_005E6160 \
	BFME_TABLE_SLOT( b0, BaseY005E6160, "?destroy@?$Rva005E7FD0Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseY005E6160, "?clone@Rva005E9BC0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( b2, BaseY005E6160, "?create@V3HostRva005E82A0@@QAEPAVRva005E82A0Object@@PAX@Z" )

#define Q4_MIDY_SLOTS_005E6160 \
	BFME_TABLE_SLOT( m0, MidY005E6160, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILY_SLOTS_005E6160 \
	BFME_TABLE_SLOT( t0, TailY005E6160, "?handle@Rva005E6200@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailY005E6160, "?Rva005E61E0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailY005E6160, "?name@Rva005E61F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailY005E6160, "?bfmeSeed@Gen_005FE8E0@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Q4_GENY_SLOTS_005E6290 \
	BFME_TABLE_SLOT( b0, BaseY005E6290, "??_GGen_dtor_005e80a0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseY005E6290, "?clone@Rva005E9DE0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( b2, BaseY005E6290, "?createModule@Rva005E6350Template@@QAEPAXPAX@Z" )

#define Q4_MIDY_SLOTS_005E6290 \
	BFME_TABLE_SLOT( m0, MidY005E6290, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILY_SLOTS_005E6290 \
	BFME_TABLE_SLOT( t0, TailY005E6290, "?handle@Rva005E6330@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailY005E6290, "?Rva005E6310@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailY005E6290, "?m@Gen_005e6320@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, TailY005E6290, "?invoke@Rva005FC5E0Caller@@QAEXPAVRva005FC5E0Target@@@Z" )

#define Q4_GENY_SLOTS_005E7360 \
	BFME_TABLE_SLOT( b0, BaseY005E7360, "?destroy@?$Rva005E7C90Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseY005E7360, "?clone@Rva005E92E0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( b2, BaseY005E7360, "?create@V3HostRva005E7420@@QAEPAVRva005E7420Object@@PAX@Z" )

#define Q4_MIDY_SLOTS_005E7360 \
	BFME_TABLE_SLOT( m0, MidY005E7360, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILY_SLOTS_005E7360 \
	BFME_TABLE_SLOT( t0, TailY005E7360, "?handle@Rva005E7400@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailY005E7360, "?Rva005E73E0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailY005E7360, "?name@Rva005E73F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailY005E7360, "?bfmeAccept@BfmeSubAccept_000061B3@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Q4_GENY_SLOTS_005E7620 \
	BFME_TABLE_SLOT( b0, BaseY005E7620, "?destroy@?$Rva005E7F00Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, BaseY005E7620, "?clone@Rva005E9970@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( b2, BaseY005E7620, "?create@V3HostRva005E76E0@@QAEPAVRva005E76E0Object@@PAX@Z" )

#define Q4_MIDY_SLOTS_005E7620 \
	BFME_TABLE_SLOT( m0, MidY005E7620, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILY_SLOTS_005E7620 \
	BFME_TABLE_SLOT( t0, TailY005E7620, "?handle@Rva005E76C0@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailY005E7620, "?Rva005E76A0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailY005E7620, "?name@Rva005E76B0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, TailY005E7620, "?bfmeSeed@Gen_005FF940@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Q4_GENY_SLOTS_005E7940 \
	BFME_TABLE_SLOT( b0, Rva005EA080, "?destroy@?$Rva005E7A00Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( b1, Rva005EA080, "?clone@Rva005EA020@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( b2, Rva005EA080, "?create@V3HostRva005E7AD0@@QAEPAVRva005E7AD0Object@@PAX@Z" )

#define Q4_MIDY_SLOTS_005E7940 \
	BFME_TABLE_SLOT( m0, MidY005E7940, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Q4_TAILY_SLOTS_005E7940 \
	BFME_TABLE_SLOT( t0, TailY005E7940, "?handle@Rva005E79E0@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, TailY005E7940, "?Rva005E79C0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, TailY005E7940, "?m@Gen_005e79d0@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, TailY005E7940, "?bfmeSeed@Gen_006007A0@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Q4_MID_DECL( T, MIDEXTRA )                                        	class OwnerY##T;                                                      	class BaseY##T                                                        	{                                                                     	public:                                                               		BaseY##T( OwnerY##T *owner );                                     		virtual void b0() = 0;                                                	};                                                                    	class MidY##T { public: Q4_MIDY_SLOTS_##T MIDEXTRA };                	class TailY##T { public: Q4_TAILY_SLOTS_##T };

#define Q4_MID_BODY( T, PAD )                                             	class GenY##T : public BaseY##T                                       	{                                                                     	public:                                                               		GenY##T( OwnerY##T *owner ) : BaseY##T( owner ) { }               		Q4_GENY_SLOTS_##T                                                		MidY##T m_mid;                                                    		TailY##T m_tail;                                                  		PAD                                                               	};                                                                    	class HostY##T { public: GenY##T *create(); };                        	GenY##T *HostY##T::create()                                           	{                                                                     		return new GenY##T( (OwnerY##T *)( (char *)this - 0x14 ) );       	}

Q4_MID_DECL( 005E4C10, char m_data[ 4 ]; )
Q4_MID_BODY( 005E4C10, char m_pad[ 0xc ]; )

Q4_MID_DECL( 005E6030,  )
Q4_MID_BODY( 005E6030, char m_pad[ 0x4 ]; )

Q4_MID_DECL( 005E6160,  )
Q4_MID_BODY( 005E6160, char m_pad[ 0x4 ]; )

Q4_MID_DECL( 005E6290, char m_data[ 4 ]; )
Q4_MID_BODY( 005E6290, char m_pad[ 0x8 ]; )

Q4_MID_DECL( 005E7360,  )
Q4_MID_BODY( 005E7360, char m_pad[ 0x40 ]; )

Q4_MID_DECL( 005E7620,  )
Q4_MID_BODY( 005E7620, char m_pad[ 0x1c ]; )

// 0x005E7940's base constructor is 0x006009B0, which stamps the vftables
// dir32_addresses.csv records for class Rva005EA080 (identity_evidence/
// 006009b0-rva005ea080-owner-ctor.md).  Only the 4-byte view is modelled here.
class OwnerY005E7940;
class Rva005EA080
{
public:
	Rva005EA080( OwnerY005E7940 *owner );
	virtual void b0();
};
class MidY005E7940 { public: Q4_MIDY_SLOTS_005E7940 };
class TailY005E7940 { public: Q4_TAILY_SLOTS_005E7940 };
#define BaseY005E7940 Rva005EA080
Q4_MID_BODY( 005E7940, char m_pad[ 0x34 ]; )
#undef BaseY005E7940

class GameClientRandomVariable
{
public:
	enum DistributionType { CONSTANT = 0, UNIFORM, GAUSSIAN };
	float getValue(void) const;
	DistributionType m_distribution;
	float m_minimum;
	float m_maximum;
};

struct BfmeQuad1189
{
	BfmeQuad1189(void)
	{
		m_bfme08 = 0;
		m_bfme04 = 0;
		m_bfme00 = 0;
		m_bfme0c = 0;
	}
	int m_bfme00;
	int m_bfme04;
	int m_bfme08;
	int m_bfme0c;
};

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ(void) { }
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

// The matched 133-byte BfmeA1189 body is also defined here.
// VC7.1 uses it to emit the base-constructor call with retail's ECX setup.
class BfmeA1189 : public BfmeBaseVUQ
{
public:
	BfmeA1189(void);
	BfmeQuad1189 m_bfme04[8];
	float m_bfme84;
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?Rva005E5E20Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?name@Rva005E5E30Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?bfmeAccept@BfmeSubAccept_00007289@@QAEXPAVBfmeSeedTarget@@@Z" )
};

BfmeA1189::BfmeA1189(void)
{
	m_bfme84 = 0.0f;
}

class OwnerY005E5D90
{
public:
	char m_pad00[0x20];
	BfmeQuad1189 m_bfme04[8];
	GameClientRandomVariable m_value;
};

class __declspec(novtable) BaseY005E5D90Primary
{
public:
	virtual void b0(void);
};

class PolymorphicVptrBase01073760
{
public:
	virtual void unusedVirtual(void) { _purecall(); }
	virtual ~PolymorphicVptrBase01073760(void) { }
};

// The symbols.csv pin at 0x005EFF60 names this constructor. The matched
// factory at 0x005E5D90 passes its owner after subtracting 0x14 from the receiver.
class BaseY005E5D90
	: public BaseY005E5D90Primary,
	  public PolymorphicVptrBase01073760,
	  public BfmeA1189
{
public:
	BaseY005E5D90(OwnerY005E5D90 *owner);
};

BaseY005E5D90::BaseY005E5D90(OwnerY005E5D90 *owner)
	: BaseY005E5D90Primary(),
	  PolymorphicVptrBase01073760(),
	  BfmeA1189()
{
	*(volatile unsigned int *)((unsigned char *)this + 0x08) = 0x0111279c;
	*(volatile unsigned int *)this = 0x0111290c;
	*(volatile unsigned int *)((unsigned char *)this + 0x04) = 0x011127b0;
	OwnerY005E5D90 *source = *(OwnerY005E5D90 *volatile *)&owner;
	m_bfme04[0] = source->m_bfme04[0];
	m_bfme04[1] = source->m_bfme04[1];
	m_bfme04[2] = source->m_bfme04[2];
	m_bfme04[3] = source->m_bfme04[3];
	m_bfme04[4] = source->m_bfme04[4];
	m_bfme04[5] = source->m_bfme04[5];
	m_bfme04[6] = source->m_bfme04[6];
	m_bfme04[7] = source->m_bfme04[7];
	m_bfme84 = source->m_value.getValue();
}

// The three vftables, under the names dir32_addresses.csv records.
extern "C" void *__identifier("??_7T1Derived_005E9540@@6BT1P0_005E9570@@@")[];
extern "C" void *__identifier("??_7T1Derived_005E9540@@6BT1P1_005E9570@@@")[];
extern "C" void *__identifier("??_7T1Derived_005E9540@@6BT1P2_005E9570@@@")[];

class __declspec(novtable) GenY005E5D90 : public BaseY005E5D90
{
public:
	GenY005E5D90(OwnerY005E5D90 *owner) : BaseY005E5D90(owner)
	{
		void **self = reinterpret_cast<void **>(this);
		self[0] = __identifier("??_7T1Derived_005E9540@@6BT1P0_005E9570@@@");
		self[1] = __identifier("??_7T1Derived_005E9540@@6BT1P1_005E9570@@@");
		self[2] = __identifier("??_7T1Derived_005E9540@@6BT1P2_005E9570@@@");
	}
	virtual void b0(void);
};

class HostY005E5D90
{
public:
	GenY005E5D90 *create(void);
};

GenY005E5D90 *HostY005E5D90::create(void)
{
	return new GenY005E5D90((OwnerY005E5D90 *)((char *)this - 0x14));
}
