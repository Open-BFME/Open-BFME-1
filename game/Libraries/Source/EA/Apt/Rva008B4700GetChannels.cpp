// cl: /DNDEBUG /MD /EHsc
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

// Retail RVA 0x008B4700: builds a type-0x1B object holding the eight channel
// values that the matched 0x008B4480 (aptApplyChannels008B4480) reads back
// through the same eight keys: fields +0x28..+0x34 scaled by 100 and +0x38..+0x44
// scaled by 255, the inverse of that setter's 0.01 and 1/255 factors.  Pooled
// integer and headered-object models follow the matched NativeProperties008B3C40
// and aptRelativeRect008B02A0; identities stay address-derived.
struct Rva00899560Value;
struct Rva00899560Pool {
    int m_capacity, m_count;
    Rva00899560Value **m_items;
    template <class T> __forceinline void addPooled(T *v) {
        int &count = m_count;
        if (count >= m_capacity) {
            v->m_flags &= 0xBFFFFFFF;
            return;
        }
        m_items[count] = (Rva00899560Value *)v;
        ++count;
    }
};
extern Rva00899560Pool *g_rva01337810GcRoots;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned);
struct Rva00899560Value {
    virtual ~Rva00899560Value();
    unsigned m_flags;
    __forceinline Rva00899560Value(int type) {
        unsigned flags = (((m_flags & ~0x3f) | type) & 0xF000803F) | 0x8000;
        m_flags = flags;
        if (type != 0x1c && type != 0xa) {
            m_flags = flags | 0x40000000;
            g_rva01337810GcRoots->addPooled(this);
        } else
            m_flags = flags & 0xBFFFFFFF;
    }
    static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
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
    union {
        int m_value;
        Rva008A1110Value *m_next;
    };
    __forceinline Rva008A1110Value(int x) : Rva00899560Value(7), m_value(x) {}
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A20Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A1180Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A10@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A11A0SizedDeleting@@UAEPAXI@Z" )
};
// The pooled-integer free head at 0x013387D0 is the defining Rva008D2A10 list
// (see game/GameEngine/Source/Common/Rva008D2A10Link.cpp); it has no header,
// so forward-declare it and spell the reference with its defining type.
class Rva008D2A10;
extern "C" Rva008D2A10 *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define g_rva008D2A10 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")
static __forceinline Rva008A1110Value *pooledInteger(int value) {
    Rva008A1110Value *v = (Rva008A1110Value *)g_rva008D2A10;
    if (v) {
        g_rva008D2A10 = (Rva008D2A10 *)v->m_next;
        g_rva01337810GcRoots->addPooled(v);
        v->m_value = value;
        return v;
    }
    return new Rva008A1110Value(value);
}

class BfmeItemDX;
void bfmePush(BfmeItemDX *);
// Retail unwind funclet 0x00C58CE0 frees the half-built object with
// (storage, 0x20) through the sized headered delete at 0x008A3160.
class Rva008A3160HeaderedDelete { public: static void operator delete(void *storage, unsigned int size); };
class Rva00899F00Base : public Rva008A3160HeaderedDelete {
public:
    Rva00899F00Base(unsigned, int);
    void *operator new(unsigned size) {
        char *raw = (char *)Rva008C5D70Alloc(size + 8);
        char *p = raw + 8;
        bfmePush((BfmeItemDX *)p);
        return p;
    }
    char m_bytes[32];
};
class Rva8D0D80String;
class Rva8D0D80Value;
class Rva8D0D80Table { public: void add(Rva8D0D80String *, Rva8D0D80Value *); };

struct Value008B4700 {
    int m_f0;
    unsigned m_flags;
    char pad08[0x20];
    float m_f28, m_f2C, m_f30, m_f34, m_f38, m_f3C, m_f40, m_f44;
};
struct Owner008B4700 { char pad00[0x20]; Value008B4700 *m_f20; };
// 0x013379BC is the fallback value database pointer, defined as AptValue *
// by Bfme5AppendFallback8CAFF0.cpp (?g_bfmeFallbackDB@@3PAVAptValue@@A).
class AptValue;
extern AptValue *g_bfmeFallbackDB;
extern int key01338668, key01338670, key01338568, key0133856C, key01338514, key01338518, key013384F4, key013384F8;

Rva00899F00Base *aptGetChannels008B4700(Owner008B4700 *self, int argc)
{
    if (argc > 0)
        return (Rva00899F00Base *)g_bfmeFallbackDB;
    Value008B4700 *v = self->m_f20;
    if (v->m_flags & 0x8000)
    {
    Rva00899F00Base *result = new Rva00899F00Base(0x1b, 8);
    Rva8D0D80Value *first = (Rva8D0D80Value *)pooledInteger((int)(v->m_f2C * 100.0f));
    Rva8D0D80Table *table = (Rva8D0D80Table *)((char *)result + 8);
    table->add((Rva8D0D80String *)&key01338668, first);
    table->add((Rva8D0D80String *)&key01338568, (Rva8D0D80Value *)pooledInteger((int)(v->m_f30 * 100.0f)));
    table->add((Rva8D0D80String *)&key01338514, (Rva8D0D80Value *)pooledInteger((int)(v->m_f34 * 100.0f)));
    table->add((Rva8D0D80String *)&key013384F4, (Rva8D0D80Value *)pooledInteger((int)(v->m_f28 * 100.0f)));
    table->add((Rva8D0D80String *)&key01338670, (Rva8D0D80Value *)pooledInteger((int)(v->m_f3C * 255.0f)));
    table->add((Rva8D0D80String *)&key0133856C, (Rva8D0D80Value *)pooledInteger((int)(v->m_f40 * 255.0f)));
    table->add((Rva8D0D80String *)&key01338518, (Rva8D0D80Value *)pooledInteger((int)(v->m_f44 * 255.0f)));
    table->add((Rva8D0D80String *)&key013384F8, (Rva8D0D80Value *)pooledInteger((int)(v->m_f38 * 255.0f)));
    return result;
    }
    return (Rva00899F00Base *)g_bfmeFallbackDB;
}
