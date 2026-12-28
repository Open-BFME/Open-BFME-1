// ?bfmeMirror1281@BfmeSlotDispatcher1281@@QAEXHHI@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x008BC120 (552 bytes of code, then a five entry jump table at
// 0x008BC348): sends one mouse event to every live Apt slot. Button presses go
// on as events 0x10 and 0x20 for group 0. Wheel events 3 and 4 set the scroll
// variable on the slot that has the focus when it is a scrollable kind, and are
// passed on as event 0x40000 otherwise. The Apt integer comes from the pooled
// constructor at 0x008A11E0, inlined here.

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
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

struct Rva008D2A30Node
{
	void *m_vtable;
	unsigned int m_flags;
};

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	Rva008D2A30Node **m_items;

	__forceinline void addPooled(Rva008D2A30Node *node)
	{
		if (m_count >= m_capacity)
			node->m_flags &= 0xbfffffff;
		else
		{
			m_items[m_count] = node;
			++m_count;
		}
	}
};

// Free list head of the pooled integers.
class Rva008D2A10;
extern "C" Rva008D2A10 *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define g_rva008D2A10 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")
extern "C" Rva00899560Pool *__identifier("?g_rva01337810GcRoots@@3PAURva00899560Pool@@A");
#define g_rva8CD130IdleHook __identifier("?g_rva01337810GcRoots@@3PAURva00899560Pool@@A")
extern void *(*Rva008C5D70Alloc)(unsigned int bytes);

struct Rva00899560Value
{
	virtual ~Rva00899560Value();
	unsigned int m_flags;

	__forceinline Rva00899560Value(int type)
	{
		unsigned int flags = (((m_flags & ~63) | type) & 0xf000803f) | 0x8000;
		m_flags = flags | 0x40000000;
		g_rva8CD130IdleHook->addPooled((Rva008D2A30Node *)this);
	}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Rva00899560Value, "?release@Rva00899560Value@@UAEXXZ" )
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

struct Rva008A1110Value : Rva00899560Value
{
	union
	{
		Rva008A1110Value *m_next;
		int m_value;
	};

	__forceinline Rva008A1110Value(int value) : Rva00899560Value(7), m_value(value) {}
	void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A20Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A1180Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A10@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A11A0SizedDeleting@@UAEPAXI@Z" )
};

class AptInteger
{
public:
	static __forceinline Rva008A1110Value *Create(int value)
	{
		Rva008A1110Value *object;
		if (g_rva008D2A10)
		{
			object = (Rva008A1110Value *)g_rva008D2A10;
			g_rva008D2A10 = (Rva008D2A10 *)object->m_next;
			g_rva8CD130IdleHook->addPooled((Rva008D2A30Node *)object);
			object->m_value = value;
			return object;
		}
		return new Rva008A1110Value(value);
	}
};

struct BfmeHdrVKI
{
	unsigned short m_bfme00;
	unsigned short m_bfme02, m_bfme04, m_bfme06;
};

struct BfmeStringPool3AF0
{
	void *field00;
	void (__cdecl *free)(void *);
};
extern "C" BfmeStringPool3AF0 *__identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A");
#define g_bfmeStringPool1284 __identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A")

class BfmeStrVKI
{
public:
	void bfmeSetVKI(const char *);
	BfmeHdrVKI *m_bfme00;

	BfmeStrVKI(const char *s) { bfmeSetVKI(s); }
	__forceinline ~BfmeStrVKI()
	{
		BfmeHdrVKI *p = m_bfme00;
		--p->m_bfme00;
		if (p->m_bfme00 == 0)
			g_bfmeStringPool1284->free(p);
	}
};

class Rva008A0F20Header
{
public:
	int isKind0F() const;
	void *vptr;
	unsigned int flags;
};

class Rva008AF650Object;
class AptValue;
bool rva008AF650Implementation(Rva008AF650Object *, BfmeStrVKI *, AptValue *);

class BfmeSlotDispatcher1281
{
public:
	char field000[0x924];
	int field924;
	Rva008A0F20Header *field928[64];
	char fielda28[0x1268 - 0xa28];
	Rva008A0F20Header *field1268;

	void bfmeMirror1281(int group, int slot, unsigned int encoded);
	void bfmeApplySlot1281(void *, int, void *);
};

void BfmeSlotDispatcher1281::bfmeMirror1281(int group, int slot, unsigned int encoded)
{
	int visited = 0;
	for (int index = 0; index < 64; ++index)
	{
		if (visited == field924)
			break;
		Rva008A0F20Header *entry = field928[index];
		if (entry)
		{
			switch (slot)
			{
			case 0:
				if (group == 0)
					bfmeApplySlot1281(entry, 0x10, (void *)encoded);
				break;
			case 1:
				if (group == 0)
					bfmeApplySlot1281(entry, 0x20, (void *)encoded);
				break;
			case 3:
			case 4:
			{
				unsigned int flags = entry->flags;
				int kind = flags & 63;
				if (kind >= 12 && kind <= 19 && !((unsigned char)~(flags >> 15) & 1) &&
					(unsigned char)entry->isKind0F())
				{
					if (field1268 == entry)
					{
						int amount = group;
						if (slot == 4)
							amount = -amount;
						Rva008A1110Value *integer = AptInteger::Create(amount);
						BfmeStrVKI name("scroll");
						rva008AF650Implementation((Rva008AF650Object *)entry, &name, (AptValue *)integer);
					}
				}
				else
					bfmeApplySlot1281(entry, 0x40000, (void *)encoded);
				break;
			}
			}
			++visited;
		}
	}
}
