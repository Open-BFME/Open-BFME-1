// cl: /DNDEBUG /MD /EHs-c-

// Open-BFME5: eighteen scalar deleting destructors from the DirtySock slice,
// in two shapes.
//
// `??_G` is not written, it is GENERATED: MSVC emits one per class with a
// virtual destructor, and it is the function the vtable's destructor slot
// actually points at.  Its body is always the same three steps -- run the
// destructor, test bit 0 of the hidden flag argument, free only if it is set
// -- and the `push <SIZE> / push this / call / add esp,8` says the class
// declares the C++98 MEMBER `operator delete(void *, size_t)`, because the
// global one-argument form takes no size.  The size in the instruction stream
// IS the class's size, which is where each `m_bfmePad` below comes from.
//
// SHAPE ONE (nine bodies) calls a destructor out of line and nothing else, so
// the class's own destructor is out of line; each has its own.
//
// SHAPE TWO (nine bodies) stores a vptr and then calls a SHARED destructor at
// 0x007EB6C0.  That is a derived class whose own destructor is INLINE and
// empty: what survives inlining is the vptr restore the compiler emits at the
// head of every destructor, followed by the base's.  Eight of the nine are
// 0xC bytes and one is 0x70, but all nine share the base, so the base is one
// class and only the vtables tell them apart.
//
// GETTING MSVC TO EMIT `??_G` AT ALL takes a defined constructor: the vtable
// is emitted only where something instantiates the class, and `??_G` rides
// along with it.  Declaring the destructor is not enough, and neither is an
// extra inline virtual -- both were tried and emit nothing.  Those eighteen
// constructors are the price of the recipe; retail has them somewhere and
// this file does not know where, so each is marked present-unmatched rather
// than claimed.
//
// IDENTITY IS NOT RECOVERED.  Classes are named for their `??_G` address, the
// padding carries the size the delete call names, and the shared base is
// named for its destructor.

struct BfmeDirtyBase
{
	BfmeDirtyBase();
	virtual ~BfmeDirtyBase();		// retail 0x007EB6C0
};

// This constructor forces MSVC to emit the base's vtable and its generated
// scalar deleting destructor; the retail scalar body at 0x007E9060 calls the
// shared base destructor at 0x007EB6C0 and the global operator delete.
BfmeDirtyBase::BfmeDirtyBase() {}
__declspec(noinline) BfmeDirtyBase::~BfmeDirtyBase() {}

void force_BfmeDirtyBase_scalar()
{
	BfmeDirtyBase value;
}

extern "C" void __identifier( "??3Gen007F0170@@SAXPAX@Z" )() throw( ... );

struct Gen007E9B10 : BfmeDirtyBase
{
	Gen007E9B10();
	virtual ~Gen007E9B10() {}
	static __declspec( noinline ) void operator delete( void * p, unsigned int n )
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( *function )( void *, unsigned int ); } call;
		call.symbol = &__identifier( "??3Gen007F0170@@SAXPAX@Z" );
		call.function( p, n );
	}

	char m_bfmePad[ 0xC - 4 ];
};

// ??0Gen007E9B10@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007E9B10::Gen007E9B10() {}

// ServiceHubImpl's matching constructor, complete destructor, initializer,
// and singleton factory already establish this scalar-deleting wrapper's
// class identity; the other DirtySock wrappers in this TU remain opaque.
struct ServiceHubImpl
{
	ServiceHubImpl();
	virtual ~ServiceHubImpl();		// retail 0x007EA6F0
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0x2B0 - 4 ];
};

// ??0ServiceHubImpl@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
ServiceHubImpl::ServiceHubImpl() {}

struct Gen007F1BF0 : BfmeDirtyBase
{
	Gen007F1BF0();
	virtual ~Gen007F1BF0() {}
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0xC - 4 ];
};

// ??0Gen007F1BF0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007F1BF0::Gen007F1BF0() {}

struct Gen007F2120 : BfmeDirtyBase
{
	Gen007F2120();
	virtual ~Gen007F2120() {}
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0xC - 4 ];
};

// ??0Gen007F2120@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007F2120::Gen007F2120() {}

struct Gen007F2E30 : BfmeDirtyBase
{
	Gen007F2E30();
	virtual ~Gen007F2E30() {}
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0xC - 4 ];
};

// ??0Gen007F2E30@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007F2E30::Gen007F2E30() {}

struct Gen007F33E0 : BfmeDirtyBase
{
	Gen007F33E0();
	virtual ~Gen007F33E0() {}
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0xC - 4 ];
};

// ??0Gen007F33E0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007F33E0::Gen007F33E0() {}

struct Gen007F40C0 : BfmeDirtyBase
{
	Gen007F40C0();
	virtual ~Gen007F40C0() {}
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0xC - 4 ];
};

// ??0Gen007F40C0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007F40C0::Gen007F40C0() {}

struct Gen007F47E0 : BfmeDirtyBase
{
	Gen007F47E0();
	virtual ~Gen007F47E0() {}
	static __declspec( noinline ) void operator delete( void * p, unsigned int n )
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( *function )( void *, unsigned int ); } call;
		call.symbol = &__identifier( "??3Gen007F0170@@SAXPAX@Z" );
		call.function( p, n );
	}

	char m_bfmePad[ 0x70 - 4 ];
};

// ??0Gen007F47E0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007F47E0::Gen007F47E0() {}

struct Gen007F4D00
{
	Gen007F4D00();
	virtual ~Gen007F4D00();		// retail 0x007F4D20
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0x18 - 4 ];
};

// ??0Gen007F4D00@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007F4D00::Gen007F4D00() {}

struct Gen007F86D0
{
	Gen007F86D0();
	virtual ~Gen007F86D0();		// retail 0x007F8090
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0x6E0 - 4 ];
};

// ??0Gen007F86D0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007F86D0::Gen007F86D0() {}

struct Gen007FA290
{
	Gen007FA290();
	virtual ~Gen007FA290();		// retail 0x007F9C50
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0x6B8 - 4 ];
};

// ??0Gen007FA290@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007FA290::Gen007FA290() {}

struct Gen007FBAF0 : BfmeDirtyBase
{
	Gen007FBAF0();
	virtual ~Gen007FBAF0() {}
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0xC - 4 ];
};

// ??0Gen007FBAF0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007FBAF0::Gen007FBAF0() {}

struct Gen007FCF50 : BfmeDirtyBase
{
	Gen007FCF50();
	virtual ~Gen007FCF50() {}
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0xC - 4 ];
};

// ??0Gen007FCF50@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen007FCF50::Gen007FCF50() {}

struct Gen008030A0
{
	Gen008030A0();
	virtual ~Gen008030A0();		// retail 0x00802F50
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0x14 - 4 ];
};

// ??0Gen008030A0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen008030A0::Gen008030A0() {}

struct Gen00803D10
{
	Gen00803D10();
	virtual ~Gen00803D10();		// retail 0x00803890
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0x1C - 4 ];
};

// ??0Gen00803D10@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen00803D10::Gen00803D10() {}

struct Gen00808FB0
{
	Gen00808FB0();
	virtual ~Gen00808FB0();		// retail 0x007E86C0
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0x38 - 4 ];
};

// ??0Gen00808FB0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen00808FB0::Gen00808FB0() {}

struct Gen00809750
{
	Gen00809750();
	virtual ~Gen00809750();		// retail 0x008096F0
	void operator delete( void *p, unsigned int n );

	char m_bfmePad[ 0xB4 - 4 ];
};

// ??0Gen00809750@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen00809750::Gen00809750() {}

// Retail 0x007E86C0: the shared seven-byte cleanup the FESL message bodies call
// (store the base vtable 0x01129358 into *this, then ret).  The child message's
// explicit destructor call is the only reference to it, so it is spelled through
// this neutral declaration instead.  The definition lives in
// game/gen_small/fun_005.cpp.
class Gen_007e86c0
{
public:
	void m();
};

class BfmeMsgVJH
{
public:
	char m_pad00[ 0x10 ];
	void *m_field10;
	void *m_field14;
};

class GenAlloc
{
public:
	virtual void v0();
	virtual void v1();
	virtual void *allocate( unsigned int size, int flags );
	virtual void release( void *block, int flags );
};

GenAlloc *Gen007EFFC0();
extern "C" void Rva0080E4D0( void *object );

class Gen0080ACD0Vtable
{
public:
	virtual void v0();
	virtual void v1( int value );
};

// Neutral identity: scalar deleting dtor ??_GGen0080ACD0@@UAEPAXI@Z at 0x0080ACD0 passes size 0x194.
// Retail 0x0080A830 owns 16 x 0x20 child slots at +0x18 and a 0xB4 secondary at +0x58.
// Its pinned callees are manager 0x007EFFC0, child dtor 0x007E86C0, sized delete 0x007F0170, and helper 0x0080E4D0.
struct Gen0080ACD0
{
	Gen0080ACD0();
	// Retail vtable VA 0x0112C830 places scalar dtor 0x0080ACD0 in slot 4.
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual ~Gen0080ACD0();		// retail 0x0080A830
	void operator delete( void *p, unsigned int n );

	void *m_field04;
	void *m_field08;
	void *m_field0c;
	Gen0080ACD0Vtable *m_field10;
	void *m_field14;
	struct BfmeMsgVJH *m_messages[ 16 ];
	struct Gen00809750 *m_secondary;
	int m_pad5c;
	char m_pad60[ 4 ];
	int m_pad64;
	char m_pad68[ 0x100 ];
	char m_flag168;
	char m_pad169[ 3 ];
	int m_field16c;
	int m_field170;
	char m_flag174;
	char m_bfmePad[ 0x194 - 0x175 ];
};

// ??0Gen0080ACD0@@QAE@XZ present-unmatched   emitted only to force the vtable, and with it ??_G
Gen0080ACD0::Gen0080ACD0() {}

Gen0080ACD0::~Gen0080ACD0()
{
	BfmeMsgVJH **message = m_messages;
	int remaining = 16;

	while ( remaining != 0 )
	{
		BfmeMsgVJH *current = *message;
		if ( current != 0 )
		{
			if ( current->m_field14 != 0 )
				Gen007EFFC0()->release( current->m_field14, 0 );
			current->m_field14 = 0;
			current->m_field10 = 0;
			reinterpret_cast< Gen_007e86c0 * >( current )->m();
			Gen0080ACD0::operator delete( current, 0x20 );
		}
		++message;
		--remaining;
	}

	Gen00809750 *secondary = m_secondary;
	if ( secondary != 0 )
	{
		secondary->Gen00809750::~Gen00809750();
		Gen0080ACD0::operator delete( secondary, 0xB4 );
	}

	m_field10->v1( 0 );
	Rva0080E4D0( m_field0c );
	m_field08 = 0;
	m_field04 = 0;
	m_field0c = 0;
	m_field10 = 0;
	m_field14 = 0;
	m_secondary = 0;
	m_pad5c = 0;
	m_pad64 = 0;
	m_flag168 = 0;
	m_field16c = 0;
	m_field170 = 0;

	for ( int i = 0; i < 16; ++i )
		m_messages[ i ] = 0;

	m_flag174 = 0;
}

extern void *g_bfmeRva0112B3FCVt;
extern void *const g_bfmeVft969D1[3];
struct __declspec(novtable) Rva007F4950Base
{
	virtual ~Rva007F4950Base();
};

struct Rva007F4930Deleting
{
	// ??1Rva007F4930Deleting@@UAE@XZ absent-from-retail
	virtual ~Rva007F4930Deleting() {}
};

struct __declspec(novtable) Rva007F4950View : Rva007F4950Base, Rva007F4930Deleting
{
	Rva007F4950View();
	virtual ~Rva007F4950View();
	void operator delete( void *p, unsigned int n );

	int m_08;
	int m_0C;
	int m_10;
	int m_14;
};

// Open BFME 2: Code/Libraries/Source/DirtySock/Y2ScalarDeleters.cpp
// ??0Rva007F4950View@@QAE@XZ
Rva007F4950View::Rva007F4950View()
{
	*(void **)this = &g_bfmeRva0112B3FCVt;
	*(void *volatile *)((char *)this+4) = (void *)g_bfmeVft969D1;
	m_08 = 0;
	m_0C = 0;
	m_10 = 0;
	m_14 = 0;

}
