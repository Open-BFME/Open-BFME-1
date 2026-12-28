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

// RVA 008A9C30: cdecl value/count -> integer-value pointer. Opaque identity.
// Contracts and layouts: docs/analysis/0x008985c0.md, plus retail 008A9C30.
struct BfmeStringData3AF0 {
    unsigned short m_refCount, m_length, m_capacity, m_unknown06;
};
struct BfmeStringPool3AF0 {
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
class Rva8CD130String {
public:
    __forceinline Rva8CD130String() {
        m_data = sharedEmptyString012D5298();
        ++m_data->m_refCount;
    }
    __forceinline ~Rva8CD130String() {
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_rva01337A30AllocPair->free(old);
    }
    // 0089FF80: ECX is a handle; stack (text pointer, signed start); ret8.
    // +08 reads [ECX], +CD reads text, +F3/+13C return signed EAX.
    int find0089FF80(const char *text, int start);
    BfmeStringData3AF0 *m_data;
};
class Rva8CD130Value { public: void getName(Rva8CD130String *output); };
class AptValue { public: int toInteger() const; };
struct Rva008AE770Stack { int field00; };
extern Rva008AE770Stack Rva008AE770TheStack;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);
struct Rva00899560Value;
struct Rva00899560Pool {
	int m_capacity; int m_count; Rva00899560Value** m_items;
	template<class V> __forceinline void addPooled(V* v)
	{
		int& count = m_count;
		if (count >= m_capacity) {
			v->m_flags &= 0xBFFFFFFF;
			return;
		}
		m_items[count] = v;
		count++;
	}
};
extern Rva00899560Pool* g_rva01337810GcRoots;
struct Rva00899560Value {
	virtual ~Rva00899560Value();
	unsigned int m_flags;
	__forceinline Rva00899560Value(int type)
	{
		unsigned int flags = (((m_flags & ~0x3f) | type) & 0xF000803F) | 0x8000;
		m_flags = flags;
		if (type != 0x1c && type != 0xa) {
			m_flags = flags | 0x40000000;
			g_rva01337810GcRoots->addPooled(this);
		} else {
			m_flags = flags & 0xBFFFFFFF;
		}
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
struct Rva008A1110Value : Rva00899560Value {
	int m_value;
	__forceinline void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
    __forceinline Rva008A1110Value(int value) : Rva00899560Value(7), m_value(value) {}
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A20Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A1180Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A10@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A11A0SizedDeleting@@UAEPAXI@Z" )
};

extern "C" Rva008A1110Value *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define g_free013387D0 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")
// 0x013379BC is the fallback value database pointer, defined as AptValue *
// by Bfme5AppendFallback8CAFF0.cpp (?g_bfmeFallbackDB@@3PAVAptValue@@A).
extern AptValue *g_bfmeFallbackDB;
__forceinline Rva008A1110Value *makeInteger008A9C30(int value) {
    Rva008A1110Value *obj = g_free013387D0;
    if (obj) {
        g_free013387D0 = (Rva008A1110Value *)obj->m_value;
        g_rva01337810GcRoots->addPooled(obj);
        obj->m_value = value;
        return obj;
    }
    return new Rva008A1110Value(value);
}
Rva008A1110Value *findStringValue008A9C30(Rva8CD130Value *value, int count) {
    Rva8CD130String text;
    Rva8CD130String needle;
    int start = 0;
    value->getName(&text);
    if (!count) return (Rva008A1110Value *)g_bfmeFallbackDB;
    Rva8CD130Value *top = (Rva8CD130Value *)(*(AptValue ***)((char *)&Rva008AE770TheStack + 8))[Rva008AE770TheStack.field00 - 1];
    top->getName(&needle);
    if (count == 2) {
        start = (*(AptValue ***)((char *)&Rva008AE770TheStack + 8))[Rva008AE770TheStack.field00 - 2]->toInteger();
        if (start < 0) start = 0;
    }
    int found = text.find0089FF80((const char *)(needle.m_data + 1), start);
    return makeInteger008A9C30(found);
}
