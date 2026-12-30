// 26 forty-two-byte __thiscall members with one shape:
//
//     push esi / mov esi,ecx / call <destructor> / test byte ptr [esp+8],1 /
//     je +21 / push esi / call 0x00897330 / lea eax,[esi-8] / push <SIZE> /
//     push eax / call dword ptr [0x01337830] / add esp,0xc /
//     mov eax,esi / pop esi / ret 4
//
// WHAT THE BODY IS.  MSVC 7.1's scalar deleting destructor `??_G`, and the
// second flavour of the sized deallocator landed in SizedDeleteDestructors.cpp:
// the same run-time deallocator pointer at 0x01337830, called with the same
// (storage, size) pair, but reached through a longer `operator delete` -- one
// that first hands the object to 0x00897330 and then frees EIGHT BYTES BEFORE it.
// Freeing `p - 8` for a block whose size is passed alongside is an allocation
// header: the block the allocator owns starts eight bytes ahead of the object.
//
// WHAT VARIES AND WHAT DOES NOT.  Across all 26 bodies the -8, the notify call
// and the deallocator pointer are IDENTICAL, and only the size and the
// destructor differ.  That is what puts the -8 and the two calls inside one
// shared `operator delete` and leaves the size to `sizeof`: a class-level
// `operator delete( void *, size_t )` receives the class's own size, which is
// what fixes each class's padding below.  The size it passes ON is the object
// plus its header: HeaderedDeleteOperators.cpp lands fifteen out-of-line copies
// of this very operator, and they read `size + 8`, so the constant each helper
// pushes is eight MORE than the class it belongs to.  The padding here is set
// from that, not from the constant.  Declared inline on the base, it is
// folded into every helper, which is what produces the single merged
// `add esp,0xc` for two separate __cdecl calls.
//
// 26 bodies, 26 distinct destructors -- one each, no folding here.  Each is an
// address decoded from the retail REL32 and pinned in `targets/game/reverse/symbols.csv`
// under an address-derived name, as is the notify call.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.

extern "C" void ( __cdecl *__identifier("?TheBfmeFree@@3P6AXPAXI@ZA") )( void *storage, unsigned int size );
#define g_Va01337830 __identifier("?TheBfmeFree@@3P6AXPAXI@ZA")

extern "C" void __identifier("?bfmeRemove@@YAXPAVBfmeItemDX@@@Z")() throw(...);
static __forceinline void __cdecl Rva00897330NotifyFree(void *storage)
{
    typedef void (__cdecl *Function)(void *);
    reinterpret_cast<Function>(&__identifier("?bfmeRemove@@YAXPAVBfmeItemDX@@@Z"))(storage);
}

// Only the deallocator is shared.  The bodies call different destructors, so
// there is no common base destructor to name.
class HeaderedDeleteBase
{
public:
	static void operator delete( void *storage, unsigned int size )
	{
		Rva00897330NotifyFree( storage );
		g_Va01337830( (char *)storage - 8, size + 8 );
	}
};

class Q4Sub00C9CC70
{
public:
	~Q4Sub00C9CC70();
};

class Q4Base00D35D68
{
public:
	void notify( int a, int b );
};

class Rva008B01E0HeaderedRoot
{
public:
	virtual ~Rva008B01E0HeaderedRoot() {}

	static void operator delete( void *storage, unsigned int size )
	{
		Rva00897330NotifyFree( storage );
		g_Va01337830( (char *)storage - 8, size + 8 );
	}
};

struct Rva008B01E0ReferenceCount
{
	unsigned short m_count;
};

// The Apt allocator-hook pair pointer at VA 0x01337A30, defined once by
// game/Libraries/Source/Apt/Apt.cpp.  Slot +4 is the deallocator this TU calls;
// the view below is the TU-local spelling of that second slot.
struct BfmeStringPool3AF0;
extern struct BfmeStringPool3AF0 *g_rva01337A30AllocPair;

struct Rva01337A30PoolView
{
	void *m_alloc;
	void ( __cdecl *m_free )( void *storage );
};

class Rva008B01E0Reference
{
public:
	~Rva008B01E0Reference()
	{
		Rva008B01E0ReferenceCount *reference = m_reference;
		--reference->m_count;
		if( reference->m_count == 0 )
			( (Rva01337A30PoolView *)g_rva01337A30AllocPair )->m_free( reference );
	}

private:
	Rva008B01E0ReferenceCount *m_reference;
};

class Rva008B01E0HeaderedMiddle : public Rva008B01E0HeaderedRoot
{
public:
	__forceinline virtual ~Rva008B01E0HeaderedMiddle()
	{
		((Q4Base00D35D68 *)this)->notify( 0, 0 );
		m_flag = 0;
	}

private:
	char m_gap0[ 8 - 4 ];
	Q4Sub00C9CC70 m_sub;
	char m_gap1[ 0x18 - 9 ];
	int m_flag;
	char m_gap2[ 0x20 - 0x1C ];
};

class Rva008B01E0HeaderedDeleting : public Rva008B01E0HeaderedMiddle
{
public:
	virtual ~Rva008B01E0HeaderedDeleting();

private:
	Rva008B01E0Reference m_reference;
	char m_pad[ 0x40 - 0x24 ];
};

Rva008B01E0HeaderedDeleting::~Rva008B01E0HeaderedDeleting()
{
}

#define BFME_HEADERED_DELETE_DTOR( NAME, PAD )                                \
	class NAME : public HeaderedDeleteBase                                    \
	{                                                                         \
	public:                                                                   \
		virtual ~NAME();                                                      \
                                                                              \
		char m_pad[ PAD ];                                                    \
	};

BFME_HEADERED_DELETE_DTOR( Rva00892ED0HeaderedDeleting, 96 )
BFME_HEADERED_DELETE_DTOR( Rva00899500HeaderedDeleting, 28 )
BFME_HEADERED_DELETE_DTOR( Rva00899E80HeaderedDeleting, 24 )
BFME_HEADERED_DELETE_DTOR( Rva00899FE0HeaderedDeleting, 32 )
BFME_HEADERED_DELETE_DTOR( Rva0089A3E0HeaderedDeleting, 20 )
BFME_HEADERED_DELETE_DTOR( Rva0089A4B0HeaderedDeleting, 28 )
BFME_HEADERED_DELETE_DTOR( Rva0089A660HeaderedDeleting, 20 )
BFME_HEADERED_DELETE_DTOR( Rva0089A800HeaderedDeleting, 20 )
BFME_HEADERED_DELETE_DTOR( Rva0089A9A0HeaderedDeleting, 20 )
BFME_HEADERED_DELETE_DTOR( Rva0089AB40HeaderedDeleting, 20 )
BFME_HEADERED_DELETE_DTOR( Rva008A6410HeaderedDeleting, 36 )
BFME_HEADERED_DELETE_DTOR( Rva008B2F20HeaderedDeleting, 36 )
BFME_HEADERED_DELETE_DTOR( Rva008B3A10HeaderedDeleting, 36 )
BFME_HEADERED_DELETE_DTOR( Rva008B46D0HeaderedDeleting, 32 )
BFME_HEADERED_DELETE_DTOR( Rva008B58B0HeaderedDeleting, 40 )
BFME_HEADERED_DELETE_DTOR( Rva008B9C90HeaderedDeleting, 40 )
BFME_HEADERED_DELETE_DTOR( Rva008CB760HeaderedDeleting, 32 )
BFME_HEADERED_DELETE_DTOR( Rva008CB9F0HeaderedDeleting, 96 )
BFME_HEADERED_DELETE_DTOR( Rva008CBAA0HeaderedDeleting, 28 )
BFME_HEADERED_DELETE_DTOR( Rva008CBB50HeaderedDeleting, 32 )
BFME_HEADERED_DELETE_DTOR( Rva008CBD70HeaderedDeleting, 20 )
// The complete destructor 0x008D56E0 is matched strong in
// WWLib/Rva008D5780HeaderedDeletingDtor.cpp; this view keeps only the scalar
// deleting destructor and only declares the complete one.
class Rva008D5780HeaderedDeleting : public HeaderedDeleteBase
{
public:
	virtual ~Rva008D5780HeaderedDeleting();

	char m_pad[ 32 ];
};
BFME_HEADERED_DELETE_DTOR( Rva008D6260HeaderedDeleting, 44 )
BFME_HEADERED_DELETE_DTOR( Rva008D62C0HeaderedDeleting, 48 )
BFME_HEADERED_DELETE_DTOR( Rva008D6320HeaderedDeleting, 48 )

// The complete destructors are not here.  Each is matched at the address its
// ??_G calls, under the name of the unit that owns the body, so the classes only
// declare theirs; TableSlotTinyBodies.cpp forwards the names that differ.  The
// placement construction below is what makes MSVC emit the tables with the ??_G.
inline void *__cdecl operator new( unsigned int, void *storage )
{
	return storage;
}

// ?forceHeaderedDeleteVtables@@YAXPAX@Z absent-from-retail
void forceHeaderedDeleteVtables( void *storage )
{
	::new( storage ) Rva00892ED0HeaderedDeleting;
	::new( storage ) Rva00899500HeaderedDeleting;
	::new( storage ) Rva00899E80HeaderedDeleting;
	::new( storage ) Rva00899FE0HeaderedDeleting;
	::new( storage ) Rva0089A3E0HeaderedDeleting;
	::new( storage ) Rva0089A4B0HeaderedDeleting;
	::new( storage ) Rva0089A660HeaderedDeleting;
	::new( storage ) Rva0089A800HeaderedDeleting;
	::new( storage ) Rva0089A9A0HeaderedDeleting;
	::new( storage ) Rva0089AB40HeaderedDeleting;
	::new( storage ) Rva008A6410HeaderedDeleting;
	::new( storage ) Rva008B2F20HeaderedDeleting;
	::new( storage ) Rva008B3A10HeaderedDeleting;
	::new( storage ) Rva008B46D0HeaderedDeleting;
	::new( storage ) Rva008B58B0HeaderedDeleting;
	::new( storage ) Rva008B9C90HeaderedDeleting;
	::new( storage ) Rva008CB760HeaderedDeleting;
	::new( storage ) Rva008CB9F0HeaderedDeleting;
	::new( storage ) Rva008CBAA0HeaderedDeleting;
	::new( storage ) Rva008CBB50HeaderedDeleting;
	::new( storage ) Rva008CBD70HeaderedDeleting;
	::new( storage ) Rva008D6260HeaderedDeleting;
	::new( storage ) Rva008D62C0HeaderedDeleting;
	::new( storage ) Rva008D6320HeaderedDeleting;
	::new( storage ) Rva008D5780HeaderedDeleting;
}
