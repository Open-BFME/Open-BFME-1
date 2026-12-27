// cl: /EHsc

extern "C" void ( __cdecl *__identifier("?TheBfmeFree@@3P6AXPAXI@ZA") )( void *storage, unsigned int size );
#define g_Va01337830 __identifier("?TheBfmeFree@@3P6AXPAXI@ZA")
class BfmeItemDX;

// ?bfmeRemove@@YAXPAVBfmeItemDX@@@Z  (retail 0x00897330)
extern void __cdecl bfmeRemove( BfmeItemDX *item );

class Rva00892ED0Base
{
public:
	virtual ~Rva00892ED0Base() {}

	static void operator delete( void *storage, unsigned int size )
	{
		bfmeRemove( (BfmeItemDX *)storage );
		g_Va01337830( (char *)storage - 8, size + 8 );
	}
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
