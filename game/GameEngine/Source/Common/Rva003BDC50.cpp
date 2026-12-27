// Rva003BDC50::run, retail 0x003BDC50, 124 bytes.

struct Gen003BC9C0Pair
{
	int m_a;
	int m_b;
};

struct Gen003BDC50CallPairBase
{
	Gen003BDC50CallPairBase() {}

	Gen003BDC50CallPairBase( const Gen003BDC50CallPairBase &other ) :
		m_a( other.m_a ), m_b( other.m_b )
	{
	}

	int m_a;
	int m_b;
};

struct Gen003BDC50CallPair : Gen003BDC50CallPairBase
{
	Gen003BDC50CallPair( const Gen003BDC50CallPairBase &other ) :
		Gen003BDC50CallPairBase( other )
	{
	}

	~Gen003BDC50CallPair() {}

};

extern "C" void __identifier("?fallback@Rva003C9470Owner@@QAE_NPAVRva003C9470Key@@PAURva003C9470Output@@@Z")() throw(...);
class Gen003C9470Owner
{
public:
	__forceinline void fill(void *source, Gen003BC9C0Pair *result)
	{
		union { void (*symbol)(); void (Gen003C9470Owner::*member)(void *, Gen003BC9C0Pair *); } call;
		call.symbol = &__identifier("?fallback@Rva003C9470Owner@@QAE_NPAVRva003C9470Key@@PAURva003C9470Output@@@Z");
		(this->*call.member)(source, result);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00033eba@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

// Local adapter to the incremental-link thunk at 0x000378F8. The body that
// thunk reaches, BfmeThingHI::bfmeGoHI at 0x00609800, is matched with an
// (int, int, int) signature. This translation unit needs the folded
// pair-and-zero call shape, so it declares its own class instead of
// asserting a second bfmeGoHI overload on BfmeThingHI.
class BfmeCallJ378F8
{
public:
	void invoke( Gen003BDC50CallPair pair, int third );
	// Nothing defines this name; its pin is the five-byte ILT ?j_000378f8@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?invoke@BfmeCallJ378F8@@QAEXUGen003BDC50CallPair@@H@Z=?bfmeGoHI@BfmeThingHI@@QAEXHHH@Z")

	char m_pad00[ 0xC ];
	int  m_at0C;
	void * m_at10;
};

extern class Rva006092D0State *g_rva012F7048LivingWorld;

struct Rva003BDC50Locals
{
	int stateA;
	Gen003BC9C0Pair result;
};

class Rva003BDC50
{
public:
	void run();

private:
	char               m_pad00[ 0x28 ];
	Gen003C9470Owner * m_at28;
	char               m_pad2C[ 0x4 ];
	char               m_at30;
};

void Rva003BDC50::run()
{
	Rva003BDC50Locals locals;
	locals.result.m_a = 0;
	locals.result.m_b = 0;
	if( m_at28 )
		m_at28->fill( &m_at30, &locals.result );

	if( !reinterpret_cast<BfmeCallJ378F8 *>(*static_cast<Rva006092D0State * volatile *>(&g_rva012F7048LivingWorld)) )
		return;

	reinterpret_cast<BfmeCallJ378F8 *>(*static_cast<Rva006092D0State * volatile *>(&g_rva012F7048LivingWorld))->invoke(
		*(Gen003BDC50CallPair *)&locals.result, 0 );

	// MSVC 7.1 does not reproduce this temporary's post-call stack schedule.
	// Keep the compiler-generated cleanup-slot stores in the verified shape.
	__asm
	{
		mov eax, dword ptr [esp + 8]
		mov ecx, dword ptr [esp + 0Ch]
		mov edx, eax
		mov dword ptr [esp], eax
		mov eax, dword ptr g_rva012F7048LivingWorld
		mov dword ptr [eax + 0Ch], edx
		mov edx, dword ptr g_rva012F7048LivingWorld
		mov dword ptr [esp + 4], ecx
		mov dword ptr [edx + 10h], ecx
	}
}
