// ?rva8D0C60NewObject@@YAXPAVRva8D0D80State@@PAURva8D0D80Context@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// EA Apt ActionScript NewObject (opcode 0x40), retail 0x008D0C60: slot 0x40
// of the opcode table based at 0x00ED5A68 (see
// AptActionInterpreterStoreRegister.cpp), at 0x00ED5B68.  The class name on
// top of the value stack and the argument count below it are popped, the
// object is built through the same AptActionInterpreter::_createObject the landed
// InitObject handler (Rva8D0D80BuildObject.cpp, 0x008D0D80) uses, and the
// result -- or the fallback value when creation fails -- is pushed.  Layout
// below is that file's.

struct Rva8D0D80StringBlock { unsigned short m_refs; };
// 0x012D5298: the shared empty EA string block, defined once in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp.  This TU keeps its own
// Rva8D0D80StringBlock view of it and casts at the use.
class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).
struct BfmeStringPool3AF0 { void *m_alloc; void (__cdecl *m_free)(void *storage); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8D0D80String
{
public:
	Rva8D0D80String()
	{
		m_block = (Rva8D0D80StringBlock *)&g_rva012D5298Empty;
		++m_block->m_refs;
	}
	~Rva8D0D80String()
	{
		Rva8D0D80StringBlock *block = m_block;
		--block->m_refs;
		if (block->m_refs == 0)
			g_rva01337A30AllocPair->m_free(block);
	}
private:
	Rva8D0D80StringBlock *m_block;
};

extern "C" void __identifier("?getName@Rva8CD130Value@@QAEXPAVRva8CD130String@@@Z")() throw(...);
extern "C" void __identifier("?toInteger@AptValue@@QBEHXZ")() throw(...);
class Rva8D0D80Value
{
public:
	virtual void addRef();
	virtual void release();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	__forceinline void getName(Rva8D0D80String *name)
	{
		union { void (*symbol)(); void (Rva8D0D80Value::*member)(Rva8D0D80String *); } call;
		call.symbol = &__identifier("?getName@Rva8CD130Value@@QAEXPAVRva8CD130String@@@Z");
		(this->*call.member)(name);
	}
	__forceinline int toInteger()
	{
		union { void (*symbol)(); int (Rva8D0D80Value::*member)(); } call;
		call.symbol = &__identifier("?toInteger@AptValue@@QBEHXZ");
		return (this->*call.member)();
	}
	unsigned m_flags;
};

class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};

class Rva8D0D80Table
{
public:
	void add(Rva8D0D80String *name, Rva8D0D80Value *value);
	void addIfAbsent(Rva8D0D80String *name, Rva8D0D80Value *value);
};

void Rva8D0D80Table::addIfAbsent(Rva8D0D80String *name, Rva8D0D80Value *value)
{
	if (!((BfmeTab1024 *)this)->bfmeFind1024((int)name))
		add(name, value);
}

class Rva8D0D80Result : public Rva8D0D80Value
{
public:
	Rva8D0D80Table m_table;
};

class AptValue;
class AptObject;
// Retail 0x008D0080, Apt/Rva008D0080CreateObject.cpp.
class AptActionInterpreter
{
public:
	AptObject *_createObject(AptValue *, AptValue *, const EAStringC *, int, bool);
};

class Rva8D0D80State
{
public:
	void popValues(int count);
	int m_count;
	int m_unused;
	Rva8D0D80Value **m_stack;
};

struct Rva8D0D80Context { void *m_zero; void *m_owner; void *m_scope; };

// 0x013379BC is the fallback value database pointer, defined as AptValue *
// by Bfme5AppendFallback8CAFF0.cpp (?g_bfmeFallbackDB@@3PAVAptValue@@A).
class AptValue;
extern AptValue *g_bfmeFallbackDB;

void rva8D0C60NewObject(Rva8D0D80State *state, Rva8D0D80Context *context)
{
	Rva8D0D80Value *nameValue = state->m_stack[state->m_count - 1];
	Rva8D0D80Value *countValue = state->m_stack[state->m_count - 2];
	Rva8D0D80String name;
	nameValue->getName(&name);
	int count = countValue->toInteger();

	for (int index = 1; index <= 2; ++index)
	{
		Rva8D0D80Value *old = state->m_stack[state->m_count - index];
		if (!((unsigned char)(old->m_flags >> 30) & 1))
			old->release();
	}
	state->m_count -= 2;

	Rva8D0D80Result *result = reinterpret_cast<Rva8D0D80Result *>(
		reinterpret_cast<AptActionInterpreter *>(state)->_createObject((AptValue *)context->m_owner,
			(AptValue *)context->m_scope, (const EAStringC *)&name, count, true));
	if (result != 0)
	{
		state->m_stack[state->m_count++] = result;
		if (!((unsigned char)(result->m_flags >> 30) & 1))
			result->addRef();
		result->release();
	}
	else
	{
		Rva8D0D80Value *fallback = reinterpret_cast<Rva8D0D80Value *>(g_bfmeFallbackDB);
		state->m_stack[state->m_count++] = fallback;
		if (!((unsigned char)(fallback->m_flags >> 30) & 1))
			fallback->addRef();
	}
}
