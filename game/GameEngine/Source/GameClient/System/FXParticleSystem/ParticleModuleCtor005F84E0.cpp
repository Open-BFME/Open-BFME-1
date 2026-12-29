// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// The two-argument constructor at retail 0x005F84E0.  targets/game/reverse/symbols.csv
// already pins the name ??0T1Base_005F84E0@@QAE@PAX0@Z here because the
// forwarding constructor at 0x005E2530 calls it; this is the body.
//
// WHAT THE BYTES SHOW.  Both arguments are re-pushed unchanged and the matched
// ParticleModule005F2CA0 constructor at 0x005F2CA0 is called with them, so that
// class is the primary base and neither argument initialises a member here.
// Four vftable stores follow: +0x18 first with one address, then +0x00, +0x14
// and +0x18 again.  The lone early store is a second base's own vptr going in
// during its construction, which MSVC 7.1 keeps live even though the derived
// class overwrites that slot; the base's three subobjects therefore sit at
// 0x00, 0x14 and 0x18, exactly the layout T1BaseForwardingCtors.cpp assumes
// for this address.
//
// IDENTITY IS NOT RECOVERED.  The name is address-derived and the vftable
// dwords are DIR32 operands copied from retail.

#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_EStreakDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@StreakDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@StreakDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@StreakDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E22B0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2570Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z")() throw(...);
extern "C" void __identifier("?render@Rva005F8010@@QAEHAAVRenderInfoClass@@PBUBounds005F8010@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBe@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F7F30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005EB8F0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F7ED0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2580Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2590@@WBI@AEXXZ")() throw(...);

class T1A1_005DD290BodyView {};
extern "C" void __identifier( "?bfmeGoCUA@@YIXPAUBfmeThingCUA@@@Z" )() throw( ... );

class __declspec( novtable ) T1A1_005DD290
{
public:
	T1A1_005DD290( void *first, void *second );
	BFME_TABLE_BASE
	virtual void module0() = 0;
	virtual void module1() = 0;
	virtual void module2() = 0;
	virtual void module3() = 0;
	virtual void module4() = 0;
	virtual void module5() = 0;
	virtual void module6() = 0;
	// The matched body this destructor reaches, still filed under another name.
	virtual __forceinline ~T1A1_005DD290()
	{
		union { void ( *symbol )(); void ( T1A1_005DD290BodyView::*member )(); } call;
		call.symbol = &__identifier( "?bfmeGoCUA@@YIXPAUBfmeThingCUA@@@Z" );
		( ( ( T1A1_005DD290BodyView * )( void * )this )->*call.member )();
	}

private:
	unsigned int m_storage[ 4 ];
};

class ParticleModuleInterface005F2CA0
{
public:
	BFME_TABLE_BASE
	virtual void category0() = 0;
};

class ParticleModule005F2CA0
	: public T1A1_005DD290,
	  public ParticleModuleInterface005F2CA0
{
public:
	ParticleModule005F2CA0( void *first, void *second );
};

class T1P2_005F84E0
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( info0, T1P2_005F84E0, "??_EStreakDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( info1, T1P2_005F84E0, "?LoadPostProcess@StreakDrawModuleInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( info2, T1P2_005F84E0, "?GetSnapshotName@StreakDrawModuleInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( info3, T1P2_005F84E0, "?DoXfer@StreakDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
};

class T1Base_005F84E0
	: public ParticleModule005F2CA0,
	  public T1P2_005F84E0
{
public:
	BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_GRva005E22B0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( module1, T1A1_005DD290, "?Rva005E2570Noop@@YAXXZ" )
	virtual void module2() = 0;
	BFME_TABLE_SLOT( module3, T1A1_005DD290, "?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z" )
	BFME_TABLE_SLOT( module4, T1A1_005DD290, "?render@Rva005F8010@@QAEHAAVRenderInfoClass@@PBUBounds005F8010@@PAH@Z" )
	BFME_TABLE_SLOT( module5, T1A1_005DD290, "?bfmeGoEIBe@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" )
	BFME_TABLE_SLOT( module6, T1A1_005DD290, "?get@Rva005F7F30@@QAEHXZ" )
	BFME_TABLE_SLOT( info0, T1P2_005F84E0, "?handle@Rva005EB8F0@@WBI@AEXXZ" )
	BFME_TABLE_SLOT( info1, T1P2_005F84E0, "?Rva005F7ED0@@YAXXZ" )
	BFME_TABLE_SLOT( info2, T1P2_005F84E0, "?name@Rva005E2580Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( info3, T1P2_005F84E0, "?handle@Rva005E2590@@WBI@AEXXZ" )
	T1Base_005F84E0( void *a, void *b );
};

// ??0T1Base_005F84E0@@QAE@PAX0@Z
T1Base_005F84E0::T1Base_005F84E0( void *a, void *b )
	: ParticleModule005F2CA0( a, b )
{
}
