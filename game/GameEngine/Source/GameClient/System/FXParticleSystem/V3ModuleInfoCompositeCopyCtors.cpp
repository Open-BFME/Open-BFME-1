// cl: /EHs-c- /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
//
// Five copy constructors from game/gen_asm/d_005e6700.asm, 69 to 89 bytes, and
// the reason they live in FXParticleSystem instead of Common: THEIR SECOND BASE
// IS A NAMED FXParticleSystem MODULE-INFO CLASS.  Each body's second `call` is a
// REL32 that follows its incremental-link thunk to a matched ledger row:
//
//     0x005EC8B0 -> 0x005D81C0  FXParticleSystem::DefaultUpdateModuleInfo
//     0x005ECFA0 -> 0x005D92C0  FXParticleSystem::RenderObjectUpdateModuleInfo
//     0x005ECAF0 -> 0x005BD970  FXParticleSystem::WindModuleInfo
//     0x005ED2B0 -> 0x005D6DA0  FXParticleSystem::OrthoEmissionVelocityInfo
//
// all four of them that class's COPY constructor, all four already declared in
// fx_particle_system.h, which is why this file includes that header and uses the
// real types rather than inventing four more address-derived ones.  That fixes
// the family: these are composites that inherit one of the ParticleSystem info
// aggregates AND one module-info class, and copy both.
//
// THE FIRST BASE IS ALWAYS A ROW OF THIS SAME gen_asm FILE, already landed:
// 0x005EC930 and 0x005ECB80 (V3HeadNodeCopyCtors.cpp), 0x005ED310 (same), and
// 0x005ED870 (V3CopyCtorForwarders.cpp).  They are re-declared here only as far
// as these bodies observe them -- the offsets of their vptr slots and their
// total width -- because that is all the call needs; the members those files
// recovered are not restated.
//
// TWO OF THE FIVE HAVE AN EXTRA VPTR BLOCK between the first call and the
// second, at the same offsets, with different vftable addresses.  A caller
// cannot stamp another class's vptrs, so those stores belong to a class BETWEEN
// the landed first base and the row's own class, whose copy constructor was
// inlined while the one below it was not.  0x005EC8B0 and 0x005ECFA0 stamp the
// SAME intermediate triple (0x01113190 / 0x0111318C / 0x01113188) over the same
// first base, so they share that intermediate; 0x005ED2B0's is its own.
// 0x005ECAF0 and 0x005ED810 have no such block and derive directly.
//
// 0x005ED810's SECOND BASE IS INLINE, not called: it stamps that base's own
// vftable at +0x1C and copies ONE BYTE from the source's +4 to this+0x20.  A
// vptr plus a bool, with the compiler's implicit copy constructor -- an unnamed
// module-info-shaped class this file cannot identify, since no call gives it
// away.
//
// THE EXCEPTION FLAG IS EVIDENCE AND IT DISAGREES WITH THE HEADER.  Under the
// `/EHsc` that fx_particle_system_bulk.cpp uses, three of these five grow a
// three-push fs:[0] frame and run 131 and 111 bytes instead of 89 and 69: the
// second base's copy constructor becomes an unwind point, because the first base
// would have to be destroyed if it threw.  0x005ED2B0 does NOT grow one, and the
// reason is already in fx_particle_system.h -- OrthoEmissionVelocityInfo's copy
// constructor is declared `__declspec(nothrow)` there and the other three are
// not.  So either this translation unit was built with exceptions off, which is
// what the `// cl:` line above says and what makes all five land, or
// DefaultUpdateModuleInfo, RenderObjectUpdateModuleInfo and WindModuleInfo carry
// the same `nothrow` Ortho does and the header is one attribute short on each.
// The bytes cannot separate those two readings from here, and the second one
// would change a header eight other matched sources compile against, so it is
// reported rather than applied.
//
// IDENTITY IS RECOVERED FOR THE SECOND BASES AND NOT FOR ANYTHING ELSE.  The
// composite classes and the intermediates are named after the body address.
// Every vftable dword is a DIR32 site the gate takes from the target.

#include "fx_particle_system.h"

// ---- the landed first bases, as far as these bodies observe them ------------

class V3Slot0	{ public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; ~V3Slot0() {} int m_a, m_b, m_c, m_d;  };
class V3Slot1	{ public: __forceinline void *tableSelf() { return this; } virtual void b0() = 0; ~V3Slot1() {}  };
class V3Slot2	{ public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; virtual void c1() = 0; virtual void c2() = 0; virtual void c3() = 0; ~V3Slot2() {}  };

// slots at 0, 0x14, 0x18; width 0x1C
extern "C" void __identifier("??_GRva005E4E40@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultParticleModule@$03@FXParticleSystem@@UAEPAXI@Z")() throw(...);
#include "../../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005EC9F0Deleting, "?bfmeGoDJE@@YIXPAUBfmeThingDJE@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005EC9F0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E75D0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005ED020Deleting, "?bfmeGoDJF@@YIXPAUBfmeThingDJF@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005ED020Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E78F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_00600710@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005ECC10Deleting, "?bfmeGoDJA@@YIXPAUBfmeThingDJA@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005ECC10Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva005ECB50@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GOrthoEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E39C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z")() throw(...);
extern "C" void __identifier("??_GPointEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3420Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3350Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z")() throw(...);
extern "C" void __identifier("?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3430@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3440@@WBM@AEXXZ")() throw(...);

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

#define V3Mid01113190_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GRva005E4E40@@UAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0;

#define V3Mid01111994_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_G?$DefaultParticleModule@$03@FXParticleSystem@@UAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0; \
	virtual void a4() = 0;

#define Rva005EC8B0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "?destroy@?$Rva005EC9F0Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E75D0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z" )

#define Rva005ECFA0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "?destroy@?$Rva005ED020Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E78F0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeRefresh@Gen_00600710@@QAEXPAVBfmeFlagTarget@@@Z" )

#define Rva005ECAF0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "?destroy@?$Rva005ECC10Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?invoke@Rva005ECB50@@QAEXXZ" )

#define Rva005ED2B0_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GOrthoEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E39C0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" )

#define Rva005ED810_SLOTS \
	BFME_TABLE_SLOT( a0, V3Slot0, "??_GPointEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, V3Slot0, "?Rva005E3420Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, V3Slot0, "?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, V3Slot0, "?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z" ) \
	BFME_TABLE_SLOT( a5, V3Slot0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, V3Slot0, "?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z" ) \
	BFME_TABLE_SLOT( c0, V3Slot2, "?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z" ) \
	BFME_TABLE_SLOT( e0, V3Vt0110F980, "?handle@Rva005E3430@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( e1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( e2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( e3, V3Vt0110F980, "?handle@Rva005E3440@@WBM@AEXXZ" )

#define V3_FIRST_BASE_THREE_SLOT( NAME )                                   \
	class NAME : public V3Slot0, public V3Slot1, public V3Slot2            \
	{                                                                      \
	public:                                                                \
		NAME( const NAME & );                                              \
	};

V3_FIRST_BASE_THREE_SLOT( Rva005EC930 )
V3_FIRST_BASE_THREE_SLOT( Rva005ECB80 )
V3_FIRST_BASE_THREE_SLOT( Rva005ED870 )

// slots at 0 and 0x14; width 0x18
class Rva005ED310 : public V3Slot0, public V3Slot1
{
public:
	Rva005ED310( const Rva005ED310 & );
};

// ---- the intermediates whose copy constructors were inlined ----------------

class V3Mid01113190 : public Rva005EC930
{
public:
	V3Mid01113190_SLOTS
	V3Mid01113190( const V3Mid01113190 &o ) : Rva005EC930( o ) {}
};

class V3Mid01111994 : public Rva005ED310
{
public:
	V3Mid01111994_SLOTS
	V3Mid01111994( const V3Mid01111994 &o ) : Rva005ED310( o ) {}
};

// ---- 0x005ED810's inline second base: a vptr and a bool --------------------

class V3Vt0110F980
{
public:
	__forceinline void *tableSelf() { return this; }
	virtual void e0() = 0;
	virtual void e1() = 0;
	virtual void e2() = 0;
	virtual void e3() = 0;
	~V3Vt0110F980() {}
	char m_unreconstructed_04;
};

// ---- the five rows ---------------------------------------------------------

#define V3_COMPOSITE_COPY_CTOR( NAME, FIRST, SECOND )                      \
	class NAME : public FIRST, public SECOND                               \
	{                                                                      \
	public:                                                                \
		NAME( const NAME & );                                              \
		NAME##_SLOTS                                                       \
	};                                                                     \
	NAME::NAME( const NAME &o ) : FIRST( o ), SECOND( o ) {}

V3_COMPOSITE_COPY_CTOR( Rva005EC8B0, V3Mid01113190, FXParticleSystem::DefaultUpdateModuleInfo )
V3_COMPOSITE_COPY_CTOR( Rva005ECFA0, V3Mid01113190, FXParticleSystem::RenderObjectUpdateModuleInfo )
V3_COMPOSITE_COPY_CTOR( Rva005ECAF0, Rva005ECB80, FXParticleSystem::WindModuleInfo )
V3_COMPOSITE_COPY_CTOR( Rva005ED2B0, V3Mid01111994, FXParticleSystem::OrthoEmissionVelocityInfo )
V3_COMPOSITE_COPY_CTOR( Rva005ED810, Rva005ED870, V3Vt0110F980 )
