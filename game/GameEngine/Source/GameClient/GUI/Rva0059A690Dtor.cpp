// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x0059A690 (18 B): re-seats vftable 0x0110C604, clears the int at
// +0x0C and tail-jumps to the base destructor at ILT 0x0001AA9B (the same
// base the VptrTailJumpDestructors family jumps to).  vftable 0x0110C604 is
// recorded in dir32_addresses.csv under the address-derived class
// Rva0059AA90, so this body references that class name; the owning class is
// ButtonFlashTransition per ilt_oracle, but the DIR32 rename is not done.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@ButtonFlashTransition@@UAEXPAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@ButtonFlashTransition@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0059aa70@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?draw@ButtonFlashTransition@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00489240Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?skip@ButtonFlashTransition@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00489250Body@@QBEHXZ" )() throw( ... );

class Rva0001AA9BTailBase
{
public:
	virtual ~Rva0001AA9BTailBase();
// Nothing defines this name; its pin is the five-byte ILT ?j_0001aa9b@@YAXXZ, a
// matched gen-thunk that pin_consistency routes to the base destructor this body
// tail-jumps to at ILT 0x0001AA9B, so bind it there.
#pragma comment(linker, "/alternatename:??1Rva0001AA9BTailBase@@UAE@XZ=?j_0001aa9b@@YAXXZ")
public:
	BFME_TABLE_BASE
	virtual void rva0001AA9BTailBaseSlot01() = 0;
	virtual void rva0001AA9BTailBaseSlot02() = 0;
	virtual void rva0001AA9BTailBaseSlot03() = 0;
	virtual void rva0001AA9BTailBaseSlot04() = 0;
	virtual void rva0001AA9BTailBaseSlot05() = 0;
	virtual void rva0001AA9BTailBaseSlot06() = 0;
	virtual void rva0001AA9BTailBaseSlot07() = 0;
};

class Rva0059AA90 : public Rva0001AA9BTailBase
{
public:
	virtual ~Rva0059AA90();

private:
	int m_04;
	int m_08;
	int m_0C;
public:
	BFME_TABLE_SLOT( rva0001AA9BTailBaseSlot01, Rva0001AA9BTailBase, "?init@ButtonFlashTransition@@UAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( rva0001AA9BTailBaseSlot02, Rva0001AA9BTailBase, "?update@ButtonFlashTransition@@UAEXH@Z" )
	BFME_TABLE_SLOT( rva0001AA9BTailBaseSlot03, Rva0001AA9BTailBase, "?m@Gen_0059aa70@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0001AA9BTailBaseSlot04, Rva0001AA9BTailBase, "?draw@ButtonFlashTransition@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0001AA9BTailBaseSlot05, Rva0001AA9BTailBase, "?Rva00489240Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva0001AA9BTailBaseSlot06, Rva0001AA9BTailBase, "?skip@ButtonFlashTransition@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0001AA9BTailBaseSlot07, Rva0001AA9BTailBase, "?body@Rva00489250Body@@QBEHXZ" )
};

Rva0059AA90::~Rva0059AA90()
{
	m_0C = 0;
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "??1Rva0059AA90@@UAE@XZ" )();
// ??1ButtonFlashTransition@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1ButtonFlashTransition@@MAE@XZ" )()
{
	__identifier( "??1Rva0059AA90@@UAE@XZ" )();
}
