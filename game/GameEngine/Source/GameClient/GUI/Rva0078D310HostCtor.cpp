// cl: /O2 /Ob1 /GF /Gy /MD /EHsc /GR /DNDEBUG /DWIN32 /D_WINDOWS

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGoEHCa@BfmeThingEHCa@@QAEHPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoEHCb@BfmeThingEHCb@@QAEHPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeDispatch@Gen_0078d0d0@@QAEHPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeDispatch@Gen_004655b0@@QAEHPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo934C@BfmeThing934C@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477D80@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0078d800@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477DD0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0078D120@@QBEEXZ" )() throw( ... );

class Gen0078D1C0
{
public:
	Gen0078D1C0();
};

class BfmeAptScreenBaseBodyView {};
extern "C" void __identifier( "??1GameWindow@@MAE@XZ" )() throw( ... );

class __declspec( novtable ) BfmeAptScreenBase
{
public:
	BfmeAptScreenBase( void *context );
	// The matched body this destructor reaches, still filed under another name.
	virtual __forceinline ~BfmeAptScreenBase()
	{
		union { void ( *symbol )(); void ( BfmeAptScreenBaseBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1GameWindow@@MAE@XZ" );
		( ( ( BfmeAptScreenBaseBodyView * )( void * )this )->*call.member )();
	}

protected:
	Gen0078D1C0 *m_memberPointer;
	char m_unreconstructed[ 0x210 ];
public:
	BFME_TABLE_BASE
	virtual void bfmeAptScreenBaseSlot01() = 0;
	virtual void bfmeAptScreenBaseSlot02() = 0;
	virtual void bfmeAptScreenBaseSlot03() = 0;
	virtual void bfmeAptScreenBaseSlot04() = 0;
	virtual void bfmeAptScreenBaseSlot05() = 0;
	virtual void bfmeAptScreenBaseSlot06() = 0;
	virtual void bfmeAptScreenBaseSlot07() = 0;
	virtual void bfmeAptScreenBaseSlot08() = 0;
	virtual void bfmeAptScreenBaseSlot09() = 0;
	virtual void bfmeAptScreenBaseSlot10() = 0;
};

class Rva0078D310Host : public BfmeAptScreenBase
{
public:
	Rva0078D310Host( void *context );
	virtual ~Rva0078D310Host();

private:
	Gen0078D1C0 m_member;
public:
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot01, BfmeAptScreenBase, "?bfmeGoEHCa@BfmeThingEHCa@@QAEHPAX00@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot02, BfmeAptScreenBase, "?bfmeGoEHCb@BfmeThingEHCb@@QAEHPAX00@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot03, BfmeAptScreenBase, "?bfmeDispatch@Gen_0078d0d0@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot04, BfmeAptScreenBase, "?bfmeDispatch@Gen_004655b0@@QAEHPAX0@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot05, BfmeAptScreenBase, "?bfmeGo934C@BfmeThing934C@@QAEHXZ" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot06, BfmeAptScreenBase, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot07, BfmeAptScreenBase, "?m@Gen_0078d800@@QAEIXZ" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot08, BfmeAptScreenBase, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot09, BfmeAptScreenBase, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( bfmeAptScreenBaseSlot10, BfmeAptScreenBase, "?get@Rva0078D120@@QBEEXZ" )
};

Rva0078D310Host::Rva0078D310Host( void *context )
	: BfmeAptScreenBase( context )
{
	m_memberPointer = &m_member;
}
