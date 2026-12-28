// Open-BFME5 conversions.

void *__cdecl operator new[](unsigned int size);
void __cdecl operator delete[](void *block);

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Delete_This@RefCountClass@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GRefCountClass@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "??_G?$ShareBufferClass@PAVTextureClass@@@@UAEPAXI@Z" )() throw( ... );

class TextureBaseClass
{
public:
	void Release_Ref();
};

class BfmeElemVVE
{
public:
	BfmeElemVVE() : m_bfme00( 0 ) {}
	~BfmeElemVVE();
	BfmeElemVVE &operator =( const BfmeElemVVE & that )
	{
		if ( that.m_bfme00 != 0 )
			++*(unsigned short *)( (char *)that.m_bfme00 + 4 );
		if ( m_bfme00 != 0 )
			m_bfme00->Release_Ref();
		m_bfme00 = that.m_bfme00;
		return *this;
	}

	TextureBaseClass *m_bfme00;
};

// Slot 0 of the vtables at 0x011135AC and 0x0113C308 is the thunk 0x00005D5D of
// RefCountClass::Delete_This.
class __declspec(novtable) RefCountClass
{
public:
	enum NoInitClass { NoInit };
	__forceinline RefCountClass( NoInitClass ) {}
	virtual void Delete_This() = 0;
public:
	BFME_TABLE_BASE
	virtual void refCountClassSlot01() = 0;
};

class BfmeBaseVVE : public RefCountClass
{
public:
	BfmeBaseVVE() : RefCountClass( NoInit ), m_bfmeRefs( 1 ) {}
	~BfmeBaseVVE() { }
	int m_bfmeRefs;
public:
	BFME_TABLE_SLOT( Delete_This, RefCountClass, "?Delete_This@RefCountClass@@UAEXXZ" )
	BFME_TABLE_SLOT( refCountClassSlot01, RefCountClass, "??_GRefCountClass@@MAEPAXI@Z" )
};

class BfmeOwnVVE : public BfmeBaseVVE
{
public:
	BfmeOwnVVE( const BfmeOwnVVE & that );
	~BfmeOwnVVE();
	BfmeElemVVE *m_bfme08;
	BfmeElemVVE *m_bfme0C;
	int m_bfme10;
	int m_bfme14;
public:
	BFME_TABLE_SLOT( refCountClassSlot01, RefCountClass, "??_G?$ShareBufferClass@PAVTextureClass@@@@UAEPAXI@Z" )
};

BfmeOwnVVE::BfmeOwnVVE( const BfmeOwnVVE & that )
	: m_bfme10( that.m_bfme10 ), m_bfme14( that.m_bfme14 )
{
	if ( m_bfme14 == 0 )
	{
		m_bfme08 = new BfmeElemVVE[ m_bfme10 ];
		m_bfme0C = m_bfme08;
	}
	else
	{
		m_bfme08 = (BfmeElemVVE *)::operator new[](
			m_bfme10 * sizeof( BfmeElemVVE ) + m_bfme14 );
		m_bfme0C = (BfmeElemVVE *)(
			( (unsigned int)m_bfme08 + m_bfme14 - 1 ) &
			~(unsigned int)( m_bfme14 - 1 ) );
	}
	for ( int index = 0; index < m_bfme10; ++index )
		m_bfme0C[ index ] = that.m_bfme0C[ index ];
}

BfmeOwnVVE::~BfmeOwnVVE()
{
	delete [] m_bfme08;
}

// Retail 0x00030652 jumps to the matched texture handle destructor at 0x0005CC00.
#pragma comment(linker, "/alternatename:??1BfmeElemVVE@@QAE@XZ=?j_00030652@@YAXXZ")
