// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// RVA 0x003CA9D0: tells the owner of every region in the holder to drop the
// "ConqueredEffectFlareup" and "ConqueredEffectEvenglow" effects, except on the
// region that was found. Owner names stay address-derived; the caller is
// Rva003BCA90::run in V4GuardedLookupFieldReads.cpp.

#include "ascii_string.h"

extern "C" void __identifier("?notify04@Rva003BAD00Owner@@QAEXHH@Z")() throw(...);
class Rva003BAD00Owner
{
public:
	void notify0C( const AsciiString &key, int payload, int b );
	__forceinline void notify04(const AsciiString &key, int a)
	{
		union { void (*symbol)(); void (Rva003BAD00Owner::*member)(const AsciiString &, int); } call;
		call.symbol = &__identifier("?notify04@Rva003BAD00Owner@@QAEXHH@Z");
		(this->*call.member)(key, a);
	}
};

class Gen003C8A50Result;
class Gen003C8A50Inner;

class Gen003C8A50Holder
{
public:
	char m_pad00[ 0x30 ];
	Gen003C8A50Inner **m_begin;
	Gen003C8A50Inner **m_end;
	char m_pad38[ 0x8 ];
	Rva003BAD00Owner m_owner;
};

class Gen003C8A50
{
public:
	void drop( Gen003C8A50Result *found );

private:
	void *m_vtable;
	Gen003C8A50Holder *m_holder;
};

class Gen003C8A50Inner
{
public:
	char m_pad00[ 0x28 ];
	AsciiString m_name;
	char m_pad2C[ 0x88 ];
	void *m_atB4;
};

class Gen003C8A50Result
{
public:
	char m_pad00[ 0x28 ];
	AsciiString m_name;
};

struct BigObfSlot
{
	int (__cdecl *m_hook)( void *, void *, __int64 );
	int (__cdecl *m_alt)( void *, void *, __int64 );
	char m_pad08[ 0x80 ];
	void *m_a;
	void *m_b;
};

extern BigObfSlot g_Slot012BE394;

class Obf003C87A0
{
public:
	Obf003C87A0( int *a, int *b );
	unsigned int m_bits[ 8 ];
};

struct BigObfSelectorRecord
{
	unsigned int m_key[ 5 ];
	unsigned int m_seed[ 5 ];
};

// The constructors use the same two-bit selector helpers already recovered in
// Q3SelectorRecordReaders.cpp and R3SelectorRecordReadersEbp.cpp.  VC7.1 has
// no intrinsic for rdtsc, and neither esp nor ebp can be read as a C++ value,
// so these one-instruction selectors are the only non-C++ part of the bodies.
// The xor chain is ordinary C++; its final two inputs are intentionally the
// pre-existing object words, as the retail anti-tamper code reads them before
// writing them.

#define BFME_OBF_RECORD( ADDR )                                           \
	extern BigObfSelectorRecord g_ObfRecord##ADDR;

#define BFME_OBF_CTOR_BODY( ADDR, RECORD, SELECTOR, C1, C2, C3 )          \
	__declspec(noinline) Obf##ADDR::Obf##ADDR( int *a, int *b )                                \
	{                                                                     \
		unsigned int selector = 0;                                         \
		SELECTOR                                                           \
		unsigned int index = selector & 3;                                 \
		unsigned int key = RECORD.m_key[ index ];                          \
		m_bits[ 0 ] = RECORD.m_seed[ index ];                              \
		m_bits[ 1 ] = C1;                                                  \
		m_bits[ 2 ] = C2;                                                  \
		m_bits[ 3 ] = C3;                                                  \
		m_bits[ 4 ] = *a;                                                  \
		m_bits[ 5 ] = *b;                                                  \
		m_bits[ 1 ] ^= key * key;                                          \
		m_bits[ 2 ] ^= m_bits[ 1 ] * key;                                 \
		m_bits[ 3 ] ^= m_bits[ 2 ] * key;                                 \
		m_bits[ 4 ] ^= m_bits[ 3 ] * key;                                 \
		m_bits[ 5 ] ^= m_bits[ 4 ] * key;                                 \
		m_bits[ 6 ] ^= m_bits[ 5 ] * key;                                 \
		m_bits[ 7 ] ^= m_bits[ 6 ] * key;                                 \
	}

#define BFME_OBF_SELECT_STACK __asm { mov selector, esp }
#define BFME_OBF_SELECT_FRAME __asm { mov selector, ebp }
#define BFME_OBF_SELECT_TIMESTAMP __asm { rdtsc } __asm { mov selector, eax }


BFME_OBF_RECORD( 012B488C )
BFME_OBF_CTOR_BODY( 003C87A0, g_ObfRecord012B488C, BFME_OBF_SELECT_STACK, 0x140C4A01, 0x140C4A05, 0x54A008CD )

extern "C" void __identifier("?d_003c78b0@@YAXXZ")() throw(...);
static __forceinline int __cdecl Gen003C78B0(int a, int b)
{
    typedef int (__cdecl *Function)(int, int);
    return reinterpret_cast<Function>(&__identifier("?d_003c78b0@@YAXXZ"))(a, b);
}

typedef int (__cdecl *Gen003C8A50Hook)( void *, void *, __int64 );

static __forceinline int invokeGen003C8A50( int a, int b )
{
	Gen003C8A50Hook hook = g_Slot012BE394.m_hook;
	if( hook )
		goto hot;
	if( g_Slot012BE394.m_alt )
	{
hot:
		void *pa = g_Slot012BE394.m_a;
		void *pb = g_Slot012BE394.m_b;
		Obf003C87A0 state( &a, &b );
		return hook( pa, pb, (__int64)(int)&state );
	}
	return Gen003C78B0( a, b );
}

void Gen003C8A50::drop( Gen003C8A50Result *found )
{
	Gen003C8A50Holder *holder = m_holder;
	Rva003BAD00Owner *owner = &holder->m_owner;
	Gen003C8A50Inner **last = holder->m_end;
	Gen003C8A50Inner **it = holder->m_begin;

	if( it != last )
	{
		do
		{
			owner->notify0C( AsciiString( "ConqueredEffectFlareup" ),
				(int)((char *)*it + 0x28), 0 );
			++it;
		} while( it != holder->m_end );
	}

	owner->notify0C( AsciiString( "ConqueredEffectFlareup" ),
		(int)&found->m_name, 1 );

	it = holder->m_begin;
	last = holder->m_end;
	if( it != last )
	{
		do
		{
			Gen003C8A50Inner *inner = *it;
			int fn = (int)inner->m_atB4;
			int result = invokeGen003C8A50( fn, fn );
			if( result == 1 )
			{
				if( found->m_name.compare( (*it)->m_name ) != 0 )
				{
					owner->notify0C( AsciiString( "ConqueredEffectEvenglow" ),
						(int)((char *)*it + 0x28), 1 );
					continue;
				}
			}
			owner->notify0C( AsciiString( "ConqueredEffectEvenglow" ),
				(int)((char *)*it + 0x28), 0 );
		} while( ++it, it != holder->m_end );
	}

	owner->notify04( AsciiString( "ConqueredEffectFlareup" ), 1 );
	owner->notify04( AsciiString( "ConqueredEffectEvenglow" ), 1 );
}
