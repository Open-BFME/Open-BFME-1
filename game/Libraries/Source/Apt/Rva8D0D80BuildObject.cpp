// ?_FunctionAptActionInitObject@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

struct Rva8D0D80StringBlock { unsigned short m_refs; };
// The shared empty EA string block at 0x012D5298 is one global, EA's
// EAStringC::StringDataC g_rva012D5298Empty (defined in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp).  MSVC mangles the type
// into a global's name, so the reference must carry that exact spelling; the
// TU-local Rva8D0D80StringBlock view is only reached through a cast.
class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;
static __forceinline Rva8D0D80StringBlock *localEmptyString1284() { return (Rva8D0D80StringBlock *)&g_rva012D5298Empty; }
// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).
struct BfmeStringPool3AF0 { void *m_alloc; void (__cdecl *m_free)(void *storage); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8D0D80String
{
public:
	Rva8D0D80String()
	{
		m_block = localEmptyString1284();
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
class EAStringC;
class AptObject;
// Retail 0x008D0080, Apt/Rva008D0080CreateObject.cpp.
class AptActionInterpreter
{
public:
	struct LocalContextT;
	static void _FunctionAptActionInitObject(AptActionInterpreter *interpreter, LocalContextT *context);
	AptObject *_createObject(AptValue *, AptValue *, const EAStringC *, int, bool);
};

extern "C" void __identifier("?bfmePopN@BfmeStackBB@@QAEXH@Z")() throw(...);
class Rva8D0D80State
{
public:
	__forceinline void popValues(int count)
	{
		union { void (*symbol)(); void (Rva8D0D80State::*member)(int); } call;
		call.symbol = &__identifier("?bfmePopN@BfmeStackBB@@QAEXH@Z");
		(this->*call.member)(count);
	}
	int m_count;
	int m_unused;
	Rva8D0D80Value **m_stack;
};

struct Rva8D0D80Context { void *m_zero; void *m_owner; void *m_scope; };
extern "C" int bfmeObjDAE[178];
// 0x013379BC is the fallback value database pointer, defined as AptValue *
// by Bfme5AppendFallback8CAFF0.cpp (?g_bfmeFallbackDB@@3PAVAptValue@@A).
class AptValue;
extern AptValue *g_bfmeFallbackDB;

void AptActionInterpreter::_FunctionAptActionInitObject(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva8D0D80State *state = (Rva8D0D80State *)interpreter;
	Rva8D0D80Context *context = (Rva8D0D80Context *)localContext;
	int count = state->m_stack[state->m_count - 1]->toInteger();
	Rva8D0D80Value *countValue = state->m_stack[state->m_count - 1];
	if (!((unsigned char)(countValue->m_flags >> 30) & 1))
		countValue->release();
	--state->m_count;

	Rva8D0D80Context *callContext = context;
	Rva8D0D80Result *result = reinterpret_cast<Rva8D0D80Result *>(
		reinterpret_cast<AptActionInterpreter *>(state)->_createObject((AptValue *)callContext->m_owner,
			(AptValue *)callContext->m_scope, (const EAStringC *)&bfmeObjDAE[100], 0, true));
	if (result != 0)
	{
		for (int remaining = count; remaining > 0; --remaining)
		{
			Rva8D0D80Value *value = state->m_stack[state->m_count - 1];
			Rva8D0D80Value *nameValue = state->m_stack[state->m_count - 2];
			Rva8D0D80String name;
			nameValue->getName(&name);
			result->m_table.add(&name, value);

			for (int index = 1; index <= 2; ++index)
			{
				Rva8D0D80Value *old = state->m_stack[state->m_count - index];
				if (!((unsigned char)(old->m_flags >> 30) & 1))
					old->release();
			}
			state->m_count -= 2;
		}

		state->m_stack[state->m_count++] = result;
		if (!((unsigned char)(result->m_flags >> 30) & 1))
			result->addRef();
		result->release();
	}
	else
	{
		state->popValues(count + count);
		Rva8D0D80Value *fallback = reinterpret_cast<Rva8D0D80Value *>(g_bfmeFallbackDB);
		state->m_stack[state->m_count++] = fallback;
		if (!((unsigned char)(fallback->m_flags >> 30) & 1))
			fallback->addRef();
	}
}
