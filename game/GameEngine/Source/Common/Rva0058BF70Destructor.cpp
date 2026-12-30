// cl: /DNDEBUG /MD /EHsc

// ILT thunk 0x000126FC (game/gen_small/thunks_008.cpp) jumps to ?bfmeGoDZFa@@YAXH@Z
// (0x00564B50, game/GameEngine/Source/Common/BfmeConv799.cpp).
extern void j_000126fc( void );
static __forceinline void bfmeFreeBOG_Call( void *block )
{
	((void (__cdecl *)( void * ))j_000126fc)( block );
}
extern "C" void __identifier( "?bfmeGo1067A@@YAXHPAUBfmeN1067@@@Z" )() throw( ... );
__forceinline void rva0058BED0Register( int id, int value )
{
	union { void (*symbol)(); void (__cdecl *function)( int, int ); } call;
	call.symbol = &__identifier( "?bfmeGo1067A@@YAXHPAUBfmeN1067@@@Z" );
	call.function( id, value );
}
int g_rva0058BED0NextId;

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeSet@Gen_005891E0@@QAEXMM@Z")() throw(...);
extern "C" void __identifier("?bfmeGoBOG@BfmeThingBOG@@QAEXXZ")() throw(...);

class Rva0058BF70Base
{
public:
	Rva0058BF70Base() : m_value( 0 ) {}
	virtual ~Rva0058BF70Base() {}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( slot1, Rva0058BF70Base, "?bfmeSet@Gen_005891E0@@QAEXMM@Z" )
	BFME_TABLE_SLOT( slot2, Rva0058BF70Base, "?bfmeGoBOG@BfmeThingBOG@@QAEXXZ" )

protected:
	int m_value;
};

class Rva0058BF70Owner : public Rva0058BF70Base
{
public:
	Rva0058BF70Owner( int value );
	virtual ~Rva0058BF70Owner();

private:
	bool  m_released;
	char  m_pad09[ 3 ];
	void *m_block;
	int   m_tail0;
	int   m_tail1;
};

Rva0058BF70Owner::Rva0058BF70Owner( int value ) :
	m_released( false ),
	m_block( (void *)g_rva0058BED0NextId )
{
	++g_rva0058BED0NextId;
	m_tail0 = 0;
	m_tail1 = 0;
	if( g_rva0058BED0NextId >= 0xFFFF )
		g_rva0058BED0NextId = 0;

	rva0058BED0Register( (int)m_block, value );
}

Rva0058BF70Owner::~Rva0058BF70Owner()
{
	if( !m_released )
	{
		bfmeFreeBOG_Call( m_block );
		m_released = true;
	}
}
