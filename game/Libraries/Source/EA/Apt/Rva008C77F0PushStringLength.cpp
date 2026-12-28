// ?rva8C77F0PushStringLength@@YAXPAVRva8C77F0State@@@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A11A0SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D2A10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D2A20Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A1180Zero@@QBEHXZ")() throw(...);

struct BfmeStringData3AF0
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct BfmeStringPool3AF0
{
	void *m_unknown00;
	void (__cdecl *free)(void *);
};

class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298
static inline BfmeStringData3AF0 *sharedEmptyString012D5298()
{
	return (BfmeStringData3AF0 *)&g_rva012D5298Empty;
}
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8CD130String
{
public:
	__forceinline Rva8CD130String()
	{
		m_data = sharedEmptyString012D5298();
		++m_data->m_refCount;
	}
	__forceinline ~Rva8CD130String()
	{
		BfmeStringData3AF0 *old = m_data;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}
	BfmeStringData3AF0 *m_data;
};

class Rva8CD130Value
{
public:
	virtual void addRef();
	virtual void release();
	void getName(Rva8CD130String *name);
	bool maxRefCountHit() const
	{
		return ((m_flags >> 30) & 1) != 0;
	}
	unsigned m_flags;
};

class Rva8C77F0State
{
public:
	int m_count;
	int m_unused;
	Rva8CD130Value **m_stack;
};

class AptValue
{
public:
	virtual ~AptValue() {}
	unsigned int m_flags;
	__forceinline AptValue(int type);
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, AptValue, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, AptValue, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, AptValue, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, AptValue, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, AptValue, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, AptValue, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, AptValue, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, AptValue, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, AptValue, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, AptValue, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, AptValue, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, AptValue, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, AptValue, "?Rva008918C0Noop@@YAXXZ" )
};

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	AptValue **m_items;

	__forceinline void addPooled(AptValue *node)
	{
		int &count = m_count;
		if (count >= m_capacity)
		{
			node->m_flags &= 0xbfffffff;
		}
		else
		{
			m_items[count] = node;
			count++;
		}
	}
};

// The pooled-integer free head at 0x013387D0 is the defining Rva008D2A10 list
// (see game/GameEngine/Source/Common/Rva008D2A10Link.cpp); it has no header,
// so forward-declare it and spell the reference with its defining type.
class Rva008D2A10;
extern "C" Rva008D2A10 *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define g_rva008D2A10 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")
extern Rva00899560Pool *g_rva01337810GcRoots;
extern void *(*Rva008C5D70Alloc)(unsigned int bytes);

__forceinline AptValue::AptValue(int type)
{
	unsigned int flags = (((m_flags & ~0x3f) | type) & 0xf000803f) | 0x8000;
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

class AptInteger : public AptValue
{
public:
	static void *operator new(unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}

	__forceinline AptInteger(int value)
		: AptValue(7), m_value(value)
	{
	}

	union
	{
		AptInteger *m_next;
		volatile int m_value;
	};

	static __forceinline AptInteger *CreateFromStringLength(int value)
	{
		AptInteger *object = (AptInteger *)g_rva008D2A10;

		if (object != 0)
		{
			g_rva008D2A10 = (Rva008D2A10 *)object->m_next;
			g_rva01337810GcRoots->addPooled(object);
			object->m_value = value;
			return object;
		}

		return new AptInteger(value);
	}
	BFME_TABLE_SLOT( tableSlot02, AptValue, "?link@Rva008D2A20Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, AptValue, "?value@Rva008A1180Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, AptValue, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, AptValue, "?apply@Rva008D2A10@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, AptValue, "??_GRva008A11A0SizedDeleting@@UAEPAXI@Z" )
};

// ?rva8C77F0PushStringLength@@YAXPAVRva8C77F0State@@@Z
void rva8C77F0PushStringLength(Rva8C77F0State *state)
{
	Rva8CD130Value *top = state->m_stack[state->m_count - 1];
	Rva8CD130String name;
	top->getName(&name);

	Rva8CD130Value *result = (Rva8CD130Value *)AptInteger::CreateFromStringLength(name.m_data->m_length);

	Rva8CD130Value *old = state->m_stack[state->m_count - 1];
	if (!old->maxRefCountHit())
		old->release();
	state->m_count--;

	state->m_stack[state->m_count] = result;
	state->m_count++;
	if (!result->maxRefCountHit())
		result->addRef();
}
