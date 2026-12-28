// ?_FunctionAptActionToNumber@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// Opcode 0x4A: turns the value on top of the stack into a number. A string that
// holds a '.' becomes a float, any other numeric value an integer. A value that
// is no number, and an undefined one in SWF 7, becomes "undefined".
// The opcode table at VA 0x012D5A68 holds this body in entry 0x4A, ActionToNumber
// in the SWF format; the table is described in
// targets/game/reverse/identity_evidence/008CA3A0-boundary.md.
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A11A0SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A4C90SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D29A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D2A10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D29B0Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D2A20Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A1180Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A4C70Zero@@QBEHXZ")() throw(...);

extern "C" long __cdecl strtol(const char *, char **, int);
extern "C" int __cdecl isdigit(int);

struct BfmeStringData3AF0
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct BfmeStringPool3AF0
{
	void *slot0;
	void (__cdecl *free)(void *);
};

class EAStringC
{
public:
	class StringDataC;
};

extern EAStringC::StringDataC g_rva012D5298Empty;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

unsigned int AptGetSwfVersion();

class Rva8CD130String
{
public:
	Rva8CD130String() : m_data((BfmeStringData3AF0 *)&g_rva012D5298Empty)
	{
		++m_data->m_refCount;
	}
	__forceinline ~Rva8CD130String()
	{
		BfmeStringData3AF0 *old = m_data;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}
	int getLength() const { return m_data->m_length; }
	char *text() const { return (char *)(m_data + 1); }
	int find0089FF80(const char *needle, int start);

	BfmeStringData3AF0 *m_data;
};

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

	void toString(Rva8CD130String *output)
	{
		((Rva8CD130Value *)this)->getName(output);
	}
	bool isUndefined() const { return !m_defined; }
	bool isInteger() const { return m_type == 7 && !isUndefined(); }
	bool isFloat() const { return m_type == 6 && !isUndefined(); }
	bool isString() const
	{
		return (m_type == 1 || m_type == 42) && !isUndefined();
	}
	bool isNone() const { return m_type == 3; }
	bool GetMaxRefCountHit() const { return (m_flags >> 30 & 1) != 0; }

private:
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
};

// The pool of collected values and the free lists of the two number types
// (Rva00899560AptValueCtor.cpp, AptFloatCreate.cpp, AptIntegerCreate.cpp).
class Rva00899560Value;

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	Rva00899560Value **m_items;

	template<class V> __forceinline void addPooled(V *value)
	{
		int &count = m_count;
		if (count >= m_capacity)
		{
			value->m_flags &= 0xbfffffff;
			return;
		}
		m_items[count] = value;
		++count;
	}
};

extern Rva00899560Pool *g_rva01337810GcRoots;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);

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
			g_rva01337810GcRoots->addPooled(this);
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

class Rva008A4C00Value : public Rva00899560Value
{
public:
	static void *operator new(unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}
	__forceinline Rva008A4C00Value(float value)
		: Rva00899560Value(6), m_value(value) {}

	union
	{
		Rva008A4C00Value *m_next;
		float m_value;
	};
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D29B0Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A4C70Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D29A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A4C90SizedDeleting@@UAEPAXI@Z" )
};

struct Rva008A1110Value : public Rva00899560Value
{
	static void *operator new(unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}
	__forceinline Rva008A1110Value(int value)
		: Rva00899560Value(7), m_value(value) {}

	union
	{
		Rva008A1110Value *m_next;
		int m_value;
	};
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A20Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A1180Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A10@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A11A0SizedDeleting@@UAEPAXI@Z" )
};

class Rva008D29A0;
class Rva008D2A10;
extern Rva008D29A0 *g_rva008D29A0;
extern "C" Rva008D2A10 *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define g_rva008D2A10 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")

static __forceinline AptValue *makeFloat(float value)
{
	Rva008A4C00Value *object = (Rva008A4C00Value *)g_rva008D29A0;
	if (object)
	{
		g_rva008D29A0 = (Rva008D29A0 *)object->m_next;
		g_rva01337810GcRoots->addPooled(object);
		object->m_value = value;
		return (AptValue *)object;
	}
	return (AptValue *)new Rva008A4C00Value(value);
}

static __forceinline AptValue *makeInteger(int value)
{
	Rva008A1110Value *object = (Rva008A1110Value *)g_rva008D2A10;
	if (object)
	{
		g_rva008D2A10 = (Rva008D2A10 *)object->m_next;
		g_rva01337810GcRoots->addPooled(object);
		object->m_value = value;
		return (AptValue *)object;
	}
	return (AptValue *)new Rva008A1110Value(value);
}

// Expanded in place here; its own body is matched at 0x008C4A30
// (Rva008C4A30Check.cpp).
static __forceinline bool failsNumericConversion(AptValue *value)
{
	if (value->isInteger() || value->isFloat())
		return false;

	if (value->isString())
	{
		Rva8CD130String string;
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
	static void _FunctionAptActionToNumber(AptActionInterpreter *interpreter,
		LocalContextT *context);

private:
	__forceinline void pop()
	{
		AptValue *value = m_stack[m_stackTop - 1];
		if (!value->GetMaxRefCountHit())
			value->Release();
		--m_stackTop;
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

void AptActionInterpreter::_FunctionAptActionToNumber(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *value = interpreter->m_stack[interpreter->m_stackTop - 1];
	if (value->isFloat() || value->isInteger())
		return;

	AptValue *result = g_bfmeFallbackDB;
	if (!failsNumericConversion(value))
	{
		if (AptGetSwfVersion() == 7 && value->isUndefined())
		{
			interpreter->pop();
			interpreter->push(result);
			return;
		}

		Rva8CD130String text;
		value->toString(&text);
		if (text.find0089FF80(".", 0) != -1)
			result = makeFloat(value->toNumber());
		else
			result = makeInteger(value->toInteger());
	}
	interpreter->pop();
	interpreter->push(result);
}
