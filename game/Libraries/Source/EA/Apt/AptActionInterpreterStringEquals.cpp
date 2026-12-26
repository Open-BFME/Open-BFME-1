// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Apt opcode 0x13 (string equality), retail 0x008C7500, 752 bytes. For SWF 7
// two undefined operands are equal and one gives the undefined value; otherwise
// the operands' names are compared.

#include <string.h>

extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)

struct BfmeStringData3AF0
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct BfmeStringPool3AF0
{
	void *m_unused;
	void (__cdecl *free)(void *);
};

class EAStringC
{
public:
	class StringDataC;
};

extern EAStringC::StringDataC g_rva012D5298Empty;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8CD130String
{
public:
	Rva8CD130String()
	{
		m_data = (BfmeStringData3AF0 *)&g_rva012D5298Empty;
		++m_data->m_refCount;
	}

	~Rva8CD130String()
	{
		BfmeStringData3AF0 *old = m_data;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}

	__forceinline bool operator==(const Rva8CD130String &other) const
	{
		int left = m_data->m_length;
		return left == other.m_data->m_length && (m_data == other.m_data || memcmp(m_data + 1, other.m_data + 1, left) == 0);
	}

	BfmeStringData3AF0 *m_data;
};

class Rva8CD130Value
{
public:
	virtual void AddRef();
	virtual void Release();
	void getName(Rva8CD130String *output);

	bool isUndefined() const
	{
		return ((m_flags >> 15) & 1) == 0;
	}

	bool maxRefCountHit() const
	{
		return ((m_flags >> 30) & 1) != 0;
	}

	unsigned m_flags;
};

struct Rva008D2A30Node
{
	void *m_vtable;
	unsigned m_flags;
	union
	{
		Rva008D2A30Node *m_next;
		bool m_value;
	};
};

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	Rva008D2A30Node **m_items;

	__forceinline void addPooled(Rva008D2A30Node *node)
	{
		int &count = m_count;
		if (count >= m_capacity)
			node->m_flags &= 0xbfffffff;
		else
		{
			m_items[count] = node;
			count++;
		}
	}
};

class Rva008D2A80;
extern Rva008D2A80 *g_rva008D2A80;
extern Rva00899560Pool *g_rva01337810GcRoots;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int bytes);
extern const char vtable01135D68[];	// base AptValue table
extern const char vtable011360A8[];	// boolean value table

struct Rva008C7500Boolean
{
	void *m_vtable;
	unsigned m_flags;
	union
	{
		Rva008C7500Boolean *m_next;
		bool m_value;
	};

	__forceinline static Rva008C7500Boolean *Create(bool value)
	{
		Rva008C7500Boolean *object =
			(Rva008C7500Boolean *)g_rva008D2A80;

		if (object != 0)
		{
			g_rva008D2A80 = (Rva008D2A80 *)object->m_next;
			g_rva01337810GcRoots->addPooled((Rva008D2A30Node *)object);
			object->m_value = value;
		}
		else
		{
			void *memory = Rva008C5D70Alloc(12);
			if (memory != 0)
			{
				object = (Rva008C7500Boolean *)memory;
				object->m_vtable = (void *)vtable01135D68;
				object->m_flags = (object->m_flags & 0xf0008005) | 0x40008005;
				g_rva01337810GcRoots->addPooled((Rva008D2A30Node *)object);
				object->m_vtable = (void *)vtable011360A8;
				object->m_value = value;
			}
			else
				object = 0;
		}

		return object;
	}
};

class AptActionInterpreter
{
public:
	struct LocalContextT;

	static void _FunctionRva008C7500(
		AptActionInterpreter *interpreter, LocalContextT *);

	int m_stackTop;
	int m_stackCapacity;
	Rva8CD130Value **m_stack;
};

extern unsigned int AptGetSwfVersion();
class AptValue;
extern AptValue *g_bfmeFallbackDB;

void AptActionInterpreter::_FunctionRva008C7500(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	Rva8CD130Value *top = interpreter->m_stack[interpreter->m_stackTop - 1];
	Rva8CD130Value *under = interpreter->m_stack[interpreter->m_stackTop - 2];
	Rva8CD130Value *result = 0;
	int undefinedCount = 0;

	if (AptGetSwfVersion() == 7)
	{
		if (top->isUndefined())
			++undefinedCount;
		if (under->isUndefined())
			++undefinedCount;

		switch (undefinedCount)
		{
		case 1:
			result = (Rva8CD130Value *)g_bfmeFallbackDB;
			_WriteBarrier();	// the barriers keep `under` out of the cases' registers
			break;
		case 2:
			result = (Rva8CD130Value *)Rva008C7500Boolean::Create(true);
			if (result)
				_WriteBarrier();
			else
				_WriteBarrier();
			break;
		}
	}

	if (result == 0)
	{
		Rva8CD130String topName;
		Rva8CD130String underName;
		top->getName(&topName);
		under->getName(&underName);
		if (topName == underName)
			undefinedCount = 1;
		result = (Rva8CD130Value *)Rva008C7500Boolean::Create(undefinedCount != 0);
	}

	for (int index = 1; index <= 2; ++index)
	{
		Rva8CD130Value *value =
			interpreter->m_stack[interpreter->m_stackTop - index];
		if (!value->maxRefCountHit())
			value->Release();
	}

	interpreter->m_stackTop -= 2;
	interpreter->m_stack[interpreter->m_stackTop] = result;
	++interpreter->m_stackTop;
	if (!result->maxRefCountHit())
		result->AddRef();
}

// The two tables under the names dir32_addresses.csv records.
#pragma comment(linker, "/alternatename:?vtable01135D68@@3QBDB=??_7Rva008A9B00Base@@6B@")
#pragma comment(linker, "/alternatename:?vtable011360A8@@3QBDB=??_7Rva008995E0Value@@6B@")
