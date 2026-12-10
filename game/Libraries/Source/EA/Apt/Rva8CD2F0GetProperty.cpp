// ?rva8CD2F0GetProperty@@YAXPAVRva8CD2F0State@@PAURva8CD2F0Context@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// EA Apt ActionScript GetProperty (opcode 0x22), retail 0x008CD2F0: slot 0x22
// of the opcode table based at 0x00ED5A68 (see
// AptActionInterpreterStoreRegister.cpp), at 0x00ED5AF0.  The mirror of the
// landed SetProperty handler (Rva8CD3F0RouteDispatch.cpp, 0x008CD3F0): the
// target below the property index is resolved (rva8CCCE0ResolveValue), the
// index is mapped through the same route tables to a property key, and the
// property value is fetched with the interpreter's createString (0x008CC940,
// as EnsureName008CDAD0.cpp calls it).  Both operands are popped and the
// value -- or the fallback value when the target does not resolve -- is
// pushed.

class BfmeStrVKI;
class AptValue { public: int toInteger() const; };
class Rva00899770;

class Rva8CCCE0Value
{
public:
	virtual void addRef();
	virtual void release();

	unsigned m_flags;
};

struct Rva8CD2F0Context
{
	int m_unused;
	void *m_first;
	void *m_second;
};

class Rva008AE770Stack
{
public:
	Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int);
};

class Rva8CD2F0State
{
public:
	int m_count;
	int m_unused;
	Rva8CCCE0Value **m_stack;
};

// VA 0x012D5A10: the property-index table this handler and SetProperty
// (Rva8CD3F0RouteDispatch.cpp, 0x008CD3F0) map an ActionScript property
// number (0..21) through to its key slot in bfmeObjDAE. Retail .data holds
// these 22 dwords; the next absolute reference is the opcode table at
// 0x012D5A68. Open BFME 2 defines the same values as
// g_aptPropertyCodesAtDDC928[22] (AptActionInterpreterConstantHandlers.cpp).
int g_rva8CD3F0RouteIndices[22] = {
	23, 26, 25, 28, 2, 17, 1, 21, 22, 8, 14,
	16, 6, 11, 4, 20, 9, 5, 15, 12, 24, 27
};
extern "C" int __identifier("bfmeObjDAE")[];
#define g_bfmeRouteKeys1282 __identifier("bfmeObjDAE")
extern AptValue *g_bfmeFallbackDB;

void rva8CCCE0ResolveValue(void *first, void *second, Rva8CCCE0Value *value,
	Rva8CCCE0Value **result);

// The key is fetched through an inline lookup taking the mapped route code,
// the shape Open BFME 2's _FunctionAptActionGetProperty (AptActionInterpreterConstantHandlers.cpp
// at b5a7b8290a) spells as
// Rva0070B4F0GetString(g_aptPropertyCodes[n]); it keeps retail's registers.
inline BfmeStrVKI *rva8CD2F0GetString(int code) { return (BfmeStrVKI *)&g_bfmeRouteKeys1282[code]; }

void rva8CD2F0GetProperty(Rva8CD2F0State *state, Rva8CD2F0Context *context)
{
	Rva8CCCE0Value *top = state->m_stack[state->m_count - 1];
	Rva8CCCE0Value *under = state->m_stack[state->m_count - 2];
	Rva8CCCE0Value *resolved;
	rva8CCCE0ResolveValue(context->m_first, context->m_second, under, &resolved);
	Rva8CCCE0Value *target = resolved;
	if (target != 0)
	{
		unsigned int n = ((const AptValue *)top)->toInteger();
		Rva8CCCE0Value *value = (Rva8CCCE0Value *)((Rva008AE770Stack *)state)->createString(
			target, (int)context->m_second, rva8CD2F0GetString(g_rva8CD3F0RouteIndices[n]), 1, 1, 0);
		for (int i = 1; i <= 2; ++i)
		{
			Rva8CCCE0Value *old = state->m_stack[state->m_count - i];
			if (!((unsigned char)(old->m_flags >> 30) & 1))
				old->release();
		}
		state->m_count -= 2;
		state->m_stack[state->m_count++] = value;
		if (!((unsigned char)(value->m_flags >> 30) & 1))
			value->addRef();
	}
	else
	{
		for (int i = 1; i <= 2; ++i)
		{
			Rva8CCCE0Value *old = state->m_stack[state->m_count - i];
			if (!((unsigned char)(old->m_flags >> 30) & 1))
				old->release();
		}
		state->m_count -= 2;
		Rva8CCCE0Value *fallback = (Rva8CCCE0Value *)g_bfmeFallbackDB;
		state->m_stack[state->m_count++] = fallback;
		if (!((unsigned char)(fallback->m_flags >> 30) & 1))
			fallback->addRef();
	}
}
