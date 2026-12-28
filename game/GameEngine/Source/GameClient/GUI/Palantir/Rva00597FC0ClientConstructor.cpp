// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath
// stlport
//
// Rva00597FC0Client constructor, retail 0x00597FC0 (1953 bytes). The class is
// the base AptPalantir derives from (its constructor 0x0079D9F0 reaches this
// body through ILT 0x0000DA58); it is not GameClient, see
// identity_evidence/00431380-gameclient-vs-00597fc0-client.md.
//
// It builds the Palantir panels, registers the eleven Palantir callbacks with
// the window manager and clears the four panel positions. The destructor
// (0x00596500, GameClientDestructor.cpp) unregisters the same names.

#include <deque>
#include <map>
#include "ascii_string.h"
#include "coord2d.h"

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_0058d5c0@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0058D260FunctorInvoke@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GGen_dtor_0058d600@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0058D2B0FunctorInvoke@@QAEXXZ" )() throw( ... );

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() {}

private:
	void *m_name;
};

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void crc() {}
	virtual void xfer() {}
	virtual void loadPostProcess() {}
};

class __multiple_inheritance FunctorTarget;
typedef void (FunctorTarget::*FunctorMethod)( void );

struct FunctorBinding
{
	FunctorBinding( FunctorMethod method, FunctorTarget *target )
		: m_target( target ), m_method( method ) {}

	FunctorTarget *m_target;
	unsigned int m_unmodelled;
	FunctorMethod m_method;
};

// Retail inlines the two wrapper constructors here. The out-of-line bodies
// 0x0058D220 and 0x0058D270 belong to FunctorBindWrapperCtors.cpp; the unused tag
// keeps the inline ones from being a second definition of the same names.
enum InlineHere { inlineHere };

class FunctorWrapperHead
{
public:
	FunctorWrapperHead() : m_refCount( 0 ) {}
	virtual void functorWrapperAnchor() = 0;

	unsigned int m_refCount;
public:
	BFME_TABLE_BASE
	virtual void functorWrapperHeadSlot01() = 0;
};

// Wrapper with one bound argument, vtable 0x0110BD0C.
class Rva0058D220FunctorWrapper : public FunctorWrapperHead
{
public:
	__forceinline Rva0058D220FunctorWrapper( const FunctorBinding &binding, InlineHere )
		: m_binding( binding ) {}

	FunctorBinding m_binding;
public:
	BFME_TABLE_SLOT( functorWrapperAnchor, FunctorWrapperHead, "??_GGen_dtor_0058d5c0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( functorWrapperHeadSlot01, FunctorWrapperHead, "?invoke@Rva0058D260FunctorInvoke@@QAEXXZ" )
};

// Wrapper without a bound argument, vtable 0x0110BD18.
class Rva0058D270FunctorWrapper : public FunctorWrapperHead
{
public:
	__forceinline Rva0058D270FunctorWrapper( const FunctorBinding &binding, InlineHere )
		: m_binding( binding ) {}

	FunctorBinding m_binding;
public:
	BFME_TABLE_SLOT( functorWrapperAnchor, FunctorWrapperHead, "??_GGen_dtor_0058d600@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( functorWrapperHeadSlot01, FunctorWrapperHead, "?invoke@Rva0058D2B0FunctorInvoke@@QAEXXZ" )
};

class Rva0050F920FunctorHolder
{
public:
	__forceinline Rva0050F920FunctorHolder( FunctorBinding binding )
	{
		m_ptr = new Rva0058D220FunctorWrapper( binding, inlineHere );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	Rva0058D220FunctorWrapper *m_ptr;
};

class Rva0050F8B0FunctorHolder
{
public:
	__forceinline Rva0050F8B0FunctorHolder( FunctorBinding binding )
	{
		m_ptr = new Rva0058D270FunctorWrapper( binding, inlineHere );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	Rva0058D270FunctorWrapper *m_ptr;
};

class WindowManager
{
public:
	void bindShown( const AsciiString &name, Rva0050F8B0FunctorHolder callback );
	void bindShownWithArg( const AsciiString &name, void *arg,
		Rva0050F920FunctorHolder callback );
	void bfmeBindRva004650F0( const AsciiString &name,
		Rva0050F8B0FunctorHolder callback );
};

extern WindowManager *g_rva012F19E8WindowManager;

// The one-time AptPalantir callback registration (0x00565F30) and the
// constructor of the +0x68 member (0x005936A0), both by their ILT thunks.
extern void j_0002c2a5();
extern void j_00020473();

class Rva00597FC0ClientMember68
{
public:
	Rva00597FC0ClientMember68()
	{
		((void (__fastcall *)( Rva00597FC0ClientMember68 * ))j_00020473)( this );
	}
	~Rva00597FC0ClientMember68();

private:
	unsigned char m_pad[ 0xec ];
};

class Rva00593980GameClientMember
{
public:
	Rva00593980GameClientMember();
	~Rva00593980GameClientMember();

private:
	unsigned char m_pad[ 0x28 ];
};

class Rva00597790
{
public:
	Rva00597790();
	~Rva00597790();

private:
	unsigned char m_pad[ 0x13c ];
};

class AptPalantirHeroSelector
{
public:
	AptPalantirHeroSelector();
	~AptPalantirHeroSelector();

private:
	unsigned char m_pad[ 0x1a8 ];
};

class Rva00592570ResourceImageSlot
{
public:
	Rva00592570ResourceImageSlot();
	~Rva00592570ResourceImageSlot();

private:
	unsigned char m_pad[ 0x28 ];
};

class Rva00592640Owner
{
public:
	Rva00592640Owner();
	~Rva00592640Owner();

	void clearTail()
	{
		unsigned char *point = m_tail;
		unsigned char *end = m_tail + sizeof( m_tail );
		while( point != end )
			*point++ = 0;
	}

private:
	unsigned char m_pad[ 0x30 ];
	unsigned char m_tail[ 0x0c ];
};

class Rva00597FC0ClientTailFields
{
public:
	__forceinline Rva00597FC0ClientTailFields()
		: m_4c4( 0 ), m_4c5( 0 ), m_4c8( 0 ), m_4cc( 0 ), m_4d0( -1 ), m_4d4( 0 ) {}
	~Rva00597FC0ClientTailFields() { ::operator delete( m_4cc ); }

private:
	unsigned char m_4c4;
	unsigned char m_4c5;
	unsigned char m_pad[ 2 ];
	unsigned int m_4c8;
	void *m_4cc;
	int m_4d0;
	unsigned char m_4d4;
	unsigned char m_tailPad[ 3 ];
};

// Element and payload types carry only their proven sizes.
struct Gen_t_0058f2f0_p12cd
{
	char m_body[ 12 ];
};

struct Gen_t_005908c0_p4pod
{
	int m_value;
};

typedef _STL::pair<const int, Gen_t_005908c0_p4pod> Rva005908C0Pair;
typedef _STL::_Rb_tree<int, Rva005908C0Pair, _STL::_Select1st<Rva005908C0Pair>,
	_STL::less<int>, _STL::allocator<Rva005908C0Pair> > Rva005908C0Tree;

struct Rva00597FC0ClientPosition
{
	float x;
	float y;
};

// The ledger names the class's two vtables as data, so the constructor installs
// them itself, as the destructor does (GameClientDestructor.cpp).
extern const void *Rva00597FC0ClientVftable[];
extern const void *Rva00597FC0ClientSecondaryVftable[];

class __declspec(novtable) Rva00597FC0Client : public SubsystemInterface, public Snapshot
{
public:
	Rva00597FC0Client();
	virtual ~Rva00597FC0Client();

	// Callbacks bound by the constructor, named by address.
	void rva00589870();
	void rva0058ECA0();
	void rva0058EED0();
	void rva0058EDB0();
	void rva0058C050();
	void rva0058C100();
	void rva0058C1A0();
	void rva005898C0();
	void rva005898E0();
	void rva00589900();
	void rva00589920();

private:
	__forceinline unsigned int installVftables()
	{
		*(const void ***)this = Rva00597FC0ClientVftable;
		*(const void ***)( (char *)this + 8 ) = Rva00597FC0ClientSecondaryVftable;
		return 0;
	}

	unsigned int m_0c;
	unsigned int m_10;
	unsigned int m_14;
	unsigned short m_18[ 4 ];		// the first three are cleared
	_STL::deque<Gen_t_0058f2f0_p12cd> m_20;
	unsigned char m_48;
	unsigned char m_49;
	unsigned char m_4a;
	unsigned char m_4b;
	unsigned char m_4c;
	unsigned int m_50;
	unsigned int m_54;
	unsigned char m_58;
	int m_5c;
	unsigned int m_60;
	unsigned int m_64;
	Rva00597FC0ClientMember68 m_68;
	Rva00593980GameClientMember m_154;
	Rva00597790 m_17c;
	AptPalantirHeroSelector m_2b8;
	Rva00592570ResourceImageSlot m_460;
	Rva00592640Owner m_488;
	Rva00597FC0ClientTailFields m_4c4;
	AsciiString m_4d8;
	Coord2D m_4dc[ 4 ];
	Rva005908C0Tree m_4fc;
	unsigned int m_508;
	unsigned char m_50c;
};

#define BIND( METHOD ) \
	FunctorBinding( (FunctorMethod)&Rva00597FC0Client::METHOD, (FunctorTarget *)this )

// ??0Rva00597FC0Client@@QAE@XZ
Rva00597FC0Client::Rva00597FC0Client()
	: m_0c( installVftables() ), m_10( 0 ), m_14( 0 )
	, m_48( 0 ), m_49( 0 ), m_4b( 1 ), m_4c( 1 ), m_50( 0 ), m_54( 0 )
	, m_58( m_58 & 4 ), m_5c( -1 ), m_60( 0 ), m_64( 1 )
	, m_508( 0 ), m_50c( 0 )
{
	FunctorMethod callback;
	j_0002c2a5();

	for( int i = 0; i < 3; ++i )
		m_18[ i ] = 0;

	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva00589870;
		AsciiString name( "PalantirMinLOD" );
		g_rva012F19E8WindowManager->bindShownWithArg( name, 0, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva0058ECA0;
		AsciiString name( "Palantir/PalantirButtons/Buttons/PlayerMagic/ButtonClip/" );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva0058EED0;
		AsciiString name( "Palantir/PalantirButtons/Buttons/Options" );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva0058EDB0;
		AsciiString name( "Palantir/PalantirButtons/Buttons/Objectives/ButtonClip/" );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva0058C050;
		AsciiString name( "Palantir/PalantirButtons/Buttons/PlayerPowerCap/" );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva0058C100;
		AsciiString name( "Palantir/ObserverStuff/NextPlayerBttn" );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva0058C1A0;
		AsciiString name( "Palantir/ObserverStuff/PriorPlayerBttn" );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva005898C0;
		AsciiString name( "AptPalantir::OnBttnObjectives" );
		g_rva012F19E8WindowManager->bindShown( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva005898E0;
		AsciiString name( "AptPalantir::OnBttnMovie" );
		g_rva012F19E8WindowManager->bindShown( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva00589900;
		AsciiString name( "AptPalantir::OnBttnObserveNextPlayer" );
		g_rva012F19E8WindowManager->bindShown( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}
	{
		callback = (FunctorMethod)&Rva00597FC0Client::rva00589920;
		AsciiString name( "AptPalantir::OnBttnObservePriorPlayer" );
		g_rva012F19E8WindowManager->bindShown( name, FunctorBinding( callback, (FunctorTarget *)this ) );
	}

	m_488.clearTail();

	Rva00597FC0ClientPosition zero;
	zero.x = 0.0f;
	zero.y = 0.0f;
	for( Coord2D *point = m_4dc; point != m_4dc + 4; ++point )
		*(Rva00597FC0ClientPosition *)point = zero;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?rva00589870@Rva00597FC0Client@@QAEXXZ=?j_00023be1@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva005898C0@Rva00597FC0Client@@QAEXXZ=?j_00042398@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva005898E0@Rva00597FC0Client@@QAEXXZ=?j_0000feac@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva00589900@Rva00597FC0Client@@QAEXXZ=?j_0000f33f@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva00589920@Rva00597FC0Client@@QAEXXZ=?j_00040cd2@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva0058C050@Rva00597FC0Client@@QAEXXZ=?j_00016739@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva0058C100@Rva00597FC0Client@@QAEXXZ=?j_00034879@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva0058C1A0@Rva00597FC0Client@@QAEXXZ=?j_0003c452@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva0058ECA0@Rva00597FC0Client@@QAEXXZ=?j_00012b48@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva0058EDB0@Rva00597FC0Client@@QAEXXZ=?j_00012a3a@@YAXXZ")
#pragma comment(linker, "/alternatename:?rva0058EED0@Rva00597FC0Client@@QAEXXZ=?j_0000dcb5@@YAXXZ")

// Addresses read from the retail vtable or unwind table; see the pins.
#pragma comment(linker, "/alternatename:??1Rva00593980GameClientMember@@QAE@XZ=?j_00042e51@@YAXXZ")
#pragma comment(linker, "/alternatename:??1Rva00597790@@QAE@XZ=?j_00011d42@@YAXXZ")
#pragma comment(linker, "/alternatename:??1Rva00592570ResourceImageSlot@@QAE@XZ=?j_00049e72@@YAXXZ")
