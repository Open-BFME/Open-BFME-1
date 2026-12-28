// ?_FunctionAptActionEquals2@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899670SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D2A80@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D2A90Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00899650Zero@@QBEHXZ")() throw(...);

// Opcode 0x49 (0x008C8AC0, 2,954 bytes): compares the two values on top of the
// stack and pushes a boolean. Two numbers, booleans or strings may be mixed: a
// string is compared as a number when it reads as one (with a tolerance when a
// '.' or a float is involved), otherwise as text.
// The opcode table at VA 0x012D5A68 holds this body in entry 0x49, ActionEquals2
// in the SWF format. BFME 2's handler of the same name has the same structure;
// here the number test, the pops and the boolean factory are expanded in place.
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
extern "C" long __cdecl strtol(const char *, char **, int);
extern "C" int __cdecl isdigit(int);
extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(memcmp, fabs)

struct AptStringBlock
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct AptStringPool
{
	void *slot0;
	void (__cdecl *free)(void *);
};

extern "C" AptStringBlock __identifier("?g_bfmeDefaultString1284@@3UAptStringBlock@@A");
#define g_aptEmptyString __identifier("?g_bfmeDefaultString1284@@3UAptStringBlock@@A")
extern "C" AptStringPool *__identifier("?g_pool01337A30@@3PAUAptStringPool@@A");
#define g_aptStringPool __identifier("?g_pool01337A30@@3PAUAptStringPool@@A")

unsigned int AptGetSwfVersion();

class EAStringC
{
public:
	EAStringC() : m_data(&g_aptEmptyString)
	{
		++m_data->m_refCount;
	}
	__forceinline ~EAStringC()
	{
		AptStringBlock *old = m_data;
		if (--old->m_refCount == 0)
			g_aptStringPool->free(old);
	}
	int Find(char c, int start);
	int getLength() const { return m_data->m_length; }
	char *text() const { return (char *)(m_data + 1); }
	int find(char c) { return Find(c, 0); }
	__forceinline bool isEqualTo(const EAStringC *other) const
	{
		int length = getLength();
		if (length != other->getLength())
			return false;
		if (m_data == other->m_data)
			return true;
		if (memcmp(text(), other->text(), length) == 0)
			return true;
		return false;
	}

	AptStringBlock *m_data;
};

class Rva8CD130String;

class Rva8CD130Value
{
public:
	void getName(Rva8CD130String *output);
};

class AptValue
{
public:
	virtual void AddRef();
	virtual void Release();
	float toNumber();
	int toInteger() const;

	void toString(EAStringC *output)
	{
		((Rva8CD130Value *)this)->getName((Rva8CD130String *)output);
	}
	__forceinline bool isUndefined() const { return !m_defined; }
	__forceinline bool isInteger() const { return m_type == 7 && !isUndefined(); }
	__forceinline bool isFloat() const { return m_type == 6 && !isUndefined(); }
	__forceinline bool isString() const
	{
		return (m_type == 1 || m_type == 42) && !isUndefined();
	}
	__forceinline bool isNone() const { return m_type == 3; }
	__forceinline bool isBoolean() const { return m_type == 5 && !isUndefined(); }
	__forceinline int getVtblIndex() const { return m_type; }
	__forceinline EAStringC *string()
	{
		return (EAStringC *)&(m_type == 1 ? this : m_indirect)->m_value;
	}
	bool GetMaxRefCountHit() const { return (m_flags >> 30 & 1) != 0; }

	union
	{
		unsigned int m_flags;
		struct
		{
			unsigned int m_type : 6;
			unsigned int m_bits06 : 9;
			unsigned int m_defined : 1;
		};
	};
	int m_value;
	char m_pad0c[0x14];
	AptValue *m_indirect;
};

// The pool of collected values and the free list of the boolean type
// (Rva00899560AptValueCtor.cpp, AptBooleanCreate.cpp).
struct AptValueRegistry
{
	int m_capacity;
	int m_count;
	AptValue **m_values;

	template<class V> __forceinline void addPooled(V *value)
	{
		int &count = m_count;
		if (count >= m_capacity)
		{
			value->m_flags &= 0xbfffffff;
			return;
		}
		m_values[count] = (AptValue *)value;
		++count;
	}
};

extern "C" AptValueRegistry *__identifier("?g_bfmeRegistryVNF@@3PAUAptValueRegistry@@A");
#define g_aptValueRegistry __identifier("?g_bfmeRegistryVNF@@3PAUAptValueRegistry@@A")
extern "C" void *(__cdecl *__identifier("?Rva008C5D70Alloc@@3P6APAXI@ZA"))(unsigned int);
#define g_aptAllocate __identifier("?Rva008C5D70Alloc@@3P6APAXI@ZA")

class Rva00899560Value
{
public:
	virtual void AddRef();
	virtual void Release();

	__forceinline Rva00899560Value(int type)
	{
		unsigned int flags =
			(((m_flags & ~0x3f) | type) & 0xf000803f) | 0x8000;
		m_flags = flags;
		if (type != 0x1c && type != 0xa)
		{
			m_flags = flags | 0x40000000;
			g_aptValueRegistry->addPooled(this);
		}
		else
		{
			m_flags = flags & 0xbfffffff;
		}
	}

	unsigned int m_flags;
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, Rva00899560Value, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva00899560Value, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva00899560Value, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva00899560Value, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva00899560Value, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva00899560Value, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva00899560Value, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899560Value, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva00899560Value, "?Rva008918C0Noop@@YAXXZ" )
};

class Rva008995E0Value : public Rva00899560Value
{
public:
	static void *operator new(unsigned int bytes)
	{
		return g_aptAllocate(bytes);
	}
	__forceinline Rva008995E0Value(bool value)
		: Rva00899560Value(5), m_value(value) {}

	union
	{
		Rva008995E0Value *m_next;
		bool m_value;
	};
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A90Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva00899650Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A80@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva00899670SizedDeleting@@UAEPAXI@Z" )
};

class Rva008D2A80;
extern Rva008D2A80 *g_rva008D2A80;

static __forceinline AptValue *makeBoolean(bool value)
{
	Rva008995E0Value *object = (Rva008995E0Value *)g_rva008D2A80;
	if (object)
	{
		g_rva008D2A80 = (Rva008D2A80 *)object->m_next;
		g_aptValueRegistry->addPooled(object);
		object->m_value = value;
		return (AptValue *)object;
	}
	return (AptValue *)new Rva008995E0Value(value);
}

// Expanded in place here; its own body is matched at 0x008C4A30
// (Rva008C4A30Check.cpp).
static __forceinline bool failsNumericConversion(AptValue *value)
{
	if (value->isInteger() || value->isFloat())
		return false;

	if (value->isString())
	{
		EAStringC string;
		value->toString(&string);

		if (string.getLength() == 0)
			return true;

		if (string.text()[0] == '0' && string.getLength() > 2
			&& string.text()[1] == 'x')
		{
			char *end;
			strtol(string.text(), &end, 16);
			if (*end == 0)
				return false;
		}

		bool sawDot = false;
		char last = string.text()[string.getLength() - 1];
		if (last != '-' && last != '+' && last != 'e' && last != '.'
			&& !isdigit(last))
			return true;

		char first = string.text()[0];
		if (first != '.' && first != '-' && first != '+' && !isdigit(first))
			return true;

		for (int index = 1; index < string.getLength(); ++index)
		{
			if (string.text()[index] == '.' && !sawDot)
			{
				sawDot = true;
				continue;
			}
			if (string.text()[index] == 'e' && index != 1)
			{
				if (index == 2 && (string.text()[0] == '+'
					|| string.text()[0] == '-'))
					return true;
				int next = index + 1;
				if (next < string.getLength())
				{
					char following = string.text()[index + 1];
					if (following != '-' && following != '+'
						&& !isdigit(following))
						return true;
					index = next;
				}
				continue;
			}
			if (!isdigit(string.text()[index]))
				return true;
		}
		return false;
	}

	if (!value->isUndefined() && !value->isNone())
		return true;
	if (AptGetSwfVersion() == 7)
		return true;
	return false;
}

extern AptValue *g_bfmeFallbackDB;

class AptActionInterpreter
{
public:
	struct LocalContextT;
	static void _FunctionAptActionEquals2(AptActionInterpreter *interpreter,
		LocalContextT *context);

private:
	AptValue *at(int index) { return m_stack[m_stackTop - index - 1]; }
	__forceinline void pop(int count)
	{
		for (int index = 1; index <= count; ++index)
		{
			AptValue *value = m_stack[m_stackTop - index];
			if (!value->GetMaxRefCountHit())
				value->Release();
		}
		m_stackTop -= count;
	}
	__forceinline void push(AptValue *value)
	{
		m_stack[m_stackTop++] = value;
		if (!value->GetMaxRefCountHit())
			value->AddRef();
	}

	int m_stackTop;
	int m_stackCapacity;
	AptValue **m_stack;
};

void AptActionInterpreter::_FunctionAptActionEquals2(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *a = interpreter->at(0);
	AptValue *b = interpreter->at(1);
	int result = 0;

	if (a->getVtblIndex() == 19)
		a = g_bfmeFallbackDB;
	if (b->getVtblIndex() == 19)
		b = g_bfmeFallbackDB;

	if (AptGetSwfVersion() == 7)
	{
		if (a->isUndefined())
			result++;
		if (b->isUndefined())
			result++;
		if (result > 0)
		{
			interpreter->pop(2);
			interpreter->push(makeBoolean(result == 2));
			return;
		}
	}

	if (((a->isInteger() || a->isFloat() || a->isBoolean() || a->isString())
			&& (b->isInteger() || b->isFloat() || b->isBoolean() || b->isString()))
		|| a->getVtblIndex() == b->getVtblIndex())
	{
		if (a->isUndefined())
			result = 1;
		else if (a->isInteger() && b->isInteger())
			result = a->toInteger() == b->toInteger();
		else if (a->isFloat() && b->isFloat())
			result = a->toNumber() == b->toNumber();
		else if (a->isString() && b->isString())
		{
			// The string itself, or the one a wrapper (type 42) points to.
			AptValue *sa = a->getVtblIndex() == 1 ? a : a->m_indirect;
			AptValue *sb = b->getVtblIndex() == 1 ? b : b->m_indirect;
			if (((EAStringC *)&sb->m_value)->isEqualTo((EAStringC *)&sa->m_value))
				result = 1;
		}
		else if (((a->isInteger() || a->isFloat()) && !failsNumericConversion(b))
			|| ((b->isInteger() || b->isFloat()) && !failsNumericConversion(a)))
		{
			bool aHasDot = false;
			bool bHasDot = false;
			if (a->isString() || a->isFloat())
			{
				if (a->isFloat() || a->string()->find('.') != -1)
					aHasDot = true;
			}
			if (b->isString() || b->isFloat())
			{
				if (b->isFloat() || b->string()->find('.') != -1)
					bHasDot = true;
			}
			if (a->isInteger())
			{
				int na = a->toInteger();
				if (bHasDot)
				{
					float fb = b->toNumber();
					result = (float)fabs(na - fb) < 0.001f;
				}
				else
				{
					int nb = b->toInteger();
					result = na == nb;
				}
			}
			else if (b->isInteger())
			{
				int nb = b->toInteger();
				if (aHasDot)
				{
					float fa = a->toNumber();
					result = (float)fabs(fa - nb) < 0.001f;
				}
				else
				{
					int na = a->toInteger();
					result = na == nb;
				}
			}
			else
			{
				float fa = a->toNumber();
				float fb = b->toNumber();
				result = (float)fabs(fa - fb) < 0.001f;
			}
		}
		else if (a->isString() && !b->isBoolean())
		{
			EAStringC textA, textB;
			a->toString(&textA);
			b->toString(&textB);
			result = textA.isEqualTo(&textB) ? 1 : 0;
		}
		else if (a->isBoolean() && !b->isString())
			result = a->toInteger() == b->toInteger() ? 1 : 0;
		else
			result = a == b;
	}
	else if (a->isUndefined() && b->isUndefined())
		result = 1;

	interpreter->pop(2);
	interpreter->push(makeBoolean(result != 0));
}

// Same address as the defined data row (dir32_addresses.csv).
#pragma comment(linker, "/alternatename:?g_bfmeDefaultString1284@@3UAptStringBlock@@A=?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A")
#pragma comment(linker, "/alternatename:?g_bfmeRegistryVNF@@3PAUAptValueRegistry@@A=?g_rva01337810GcRoots@@3PAURva00899560Pool@@A")
#pragma comment(linker, "/alternatename:?g_pool01337A30@@3PAUAptStringPool@@A=?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A")
