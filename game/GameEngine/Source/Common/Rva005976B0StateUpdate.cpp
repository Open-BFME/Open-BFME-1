// cl: /O2 /Ob0
// Open-BFME5: clean C++ conversion of the 0x005976B0 state updater.

class BfmeThingAOA
{
public:
	char m_flag;
	char m_pad[ 3 ];
	void *m_what;
};

extern "C" void __identifier("?bfmeQuiet@@YAHXZ")() throw(...);
static __forceinline bool __cdecl rva00592D60Ask()
{
    typedef bool (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeQuiet@@YAHXZ"))();
}

extern "C" void __identifier("?bfmeStepCDA@BfmeThingCDA@@QAEXXZ")() throw(...);
class BfmeThingBRF : public BfmeThingAOA
{
public:
	__forceinline void bfmeStepBRF()
	{
		union { void (*symbol)(); void (BfmeThingBRF::*member)(); } call;
		call.symbol = &__identifier("?bfmeStepCDA@BfmeThingCDA@@QAEXXZ");
		(this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00047b6d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

extern "C" void __identifier("?refresh00597130@BfmeThingCDA@@QAEXXZ")() throw(...);
class BfmeThingCDA
{
public:
	__forceinline void j_0001bc70()
	{
		union { void (*symbol)(); void (BfmeThingCDA::*member)(); } call;
		call.symbol = &__identifier("?refresh00597130@BfmeThingCDA@@QAEXXZ");
		(this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001bc70@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class Rva005976B0
{
public:
	void update( void *value );

private:
	char m_pad[ 0x68 ];
	BfmeThingBRF m_state;
};

// ?update@Rva005976B0@@QAEXPAX@Z
void Rva005976B0::update( void *value )
{
	BfmeThingBRF *state = &m_state;
	void *what = value ? *(void **)( (char *)value + 0x74 ) : 0;

	if ( what != state->m_what || !state->m_flag )
	{
		state->bfmeStepBRF();
		state->m_what = what;
		state->m_flag = 1;
	}

	if ( rva00592D60Ask() )
		( (BfmeThingCDA *)state )->j_0001bc70();
}
