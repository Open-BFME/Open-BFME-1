// cl: /EHsc

extern "C" void ( __cdecl *__identifier("?TheBfmeFree@@3P6AXPAXI@ZA") )( void *storage, unsigned int size );
#define g_Va01337830 __identifier("?TheBfmeFree@@3P6AXPAXI@ZA")
class BfmeItemDX;

// ?bfmeRemove@@YAXPAVBfmeItemDX@@@Z  (retail 0x00897330)
extern void __cdecl bfmeRemove( BfmeItemDX *item );

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?release@Rva00899560Value@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00891810Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891830False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891840Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891850Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00891860Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891870False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Init@CComModule@@QAEJPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva008918A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GMemoryPoolObject@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008918B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva008918C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Update@Rva008C3EC0State@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSize1237@BfmeN1238@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAt1238@BfmeN1238@@QAEPAVBfmeS1238@@H@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00892EC0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeValue@Gen_008C4200@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva00892EB0@@QBEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSetFlag@Gen_00892E90@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeHasThing@Gen_008C4230@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?lookup@Rva008C3E50@@UAEPAURva00899560Value@@PAURva008B0EE0Owner@@ABVBfmeStrVKI@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva008C3E70Adapter@@YGXHHH@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva00892ED0HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?go@Rva008C3E10@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo911D@BfmeThing911D@@QAEXXZ" )() throw( ... );

class Rva00892ED0Base
{
public:
	virtual ~Rva00892ED0Base() {}

	static void operator delete( void *storage, unsigned int size )
	{
		bfmeRemove( (BfmeItemDX *)storage );
		g_Va01337830( (char *)storage - 8, size + 8 );
	}
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva00892ED0BaseSlot01, Rva00892ED0Base, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot02, Rva00892ED0Base, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void rva00892ED0BaseSlot03() = 0;
	virtual void rva00892ED0BaseSlot04() = 0;
	BFME_TABLE_SLOT( rva00892ED0BaseSlot05, Rva00892ED0Base, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot06, Rva00892ED0Base, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot07, Rva00892ED0Base, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot08, Rva00892ED0Base, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot09, Rva00892ED0Base, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot10, Rva00892ED0Base, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot11, Rva00892ED0Base, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot12, Rva00892ED0Base, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot13, Rva00892ED0Base, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot14, Rva00892ED0Base, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot15, Rva00892ED0Base, "?Rva008918C0Noop@@YAXXZ" )
};

struct Rva00892ED0ReferenceCount
{
	unsigned short m_count;
};

// The pointer at VA 0x01337A30 has one canonical global; this TU views it as
// the {void *unused; void (*free)(void *);} table and casts at the use.
struct BfmeStringPool3AF0;

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva00892ED0Reference
{
public:
	~Rva00892ED0Reference()
	{
		Rva00892ED0ReferenceCount *reference = m_reference;
		--reference->m_count;
		if( reference->m_count == 0 )
			( ( void ( __cdecl ** ) ( void * ) ) g_rva01337A30AllocPair )[ 1 ]( reference );
	}

	Rva00892ED0ReferenceCount *m_reference;
};

class BfmeObj4310
{
public:
	void bfmeCleanup( int mode );
};

class BfmeNodeEA;
extern void __cdecl bfmeUnlink( BfmeNodeEA *node );

class Rva00892ED0HeaderedDeleting : public Rva00892ED0Base
{
public:
	virtual ~Rva00892ED0HeaderedDeleting();

	unsigned int m_flags;
	void *m_slot;
	Rva00892ED0Reference m_reference;
	char m_gap10[ 0x48 - 0x10 ];
	void *m_block;
	char m_gap4c[ 0x60 - 0x4c ];
	unsigned int m_state;
public:
	BFME_TABLE_SLOT( rva00892ED0BaseSlot01, Rva00892ED0Base, "?Update@Rva008C3EC0State@@QAEXXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot03, Rva00892ED0Base, "?bfmeSize1237@BfmeN1238@@QBEHXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot04, Rva00892ED0Base, "?bfmeAt1238@BfmeN1238@@QAEPAVBfmeS1238@@H@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot05, Rva00892ED0Base, "?value@Rva00892EC0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot06, Rva00892ED0Base, "?bfmeValue@Gen_008C4200@@QBEHXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot07, Rva00892ED0Base, "?method@Rva00892EB0@@QBEIXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot08, Rva00892ED0Base, "?bfmeSetFlag@Gen_00892E90@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot09, Rva00892ED0Base, "?bfmeHasThing@Gen_008C4230@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot10, Rva00892ED0Base, "?lookup@Rva008C3E50@@UAEPAURva00899560Value@@PAURva008B0EE0Owner@@ABVBfmeStrVKI@@@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot11, Rva00892ED0Base, "?rva008C3E70Adapter@@YGXHHH@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot13, Rva00892ED0Base, "??_GRva00892ED0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot14, Rva00892ED0Base, "?go@Rva008C3E10@@QAEXXZ" )
	BFME_TABLE_SLOT( rva00892ED0BaseSlot15, Rva00892ED0Base, "?bfmeGo911D@BfmeThing911D@@QAEXXZ" )
};

Rva00892ED0HeaderedDeleting::~Rva00892ED0HeaderedDeleting()
{
	void *block = m_block;

	if( block != 0 )
	{
		g_Va01337830( block, 0x30 );
		m_block = 0;
	}

	((BfmeObj4310 *)this)->bfmeCleanup( 0 );

	if( (m_state & 0xc0000) != 0x40000 )
		bfmeUnlink( (BfmeNodeEA *)this );
}
