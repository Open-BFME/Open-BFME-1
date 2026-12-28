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
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A1180Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A4C70Zero@@QBEHXZ")() throw(...);

// RVA 008A6CB0: builds an Apt result with event id and axis-value properties.
// Identity remains address-derived. Retail: 1465 bytes, RET, no argument reads.
struct Rva00899560Value;
struct Rva00899560Pool {
    int m_capacity, m_count;
    Rva00899560Value **m_items;
    template<class T> __forceinline void addPooled(T *v) {
        int &count = m_count;
        if (count >= m_capacity) { v->m_flags &= 0xbfffffff; return; }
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
        unsigned flags = (((m_flags & ~0x3f) | type) & 0xf000803f) | 0x8000;
        m_flags = flags;
        if (type != 0x1c && type != 0xa) {
            m_flags = flags | 0x40000000;
            g_rva01337810GcRoots->addPooled(this);
        } else m_flags = flags & 0xbfffffff;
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
    union { int m_value; Rva008A1110Value *m_next; };
    __forceinline Rva008A1110Value(int value) : Rva00899560Value(7), m_value(value) {}
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A20Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A1180Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A10@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A11A0SizedDeleting@@UAEPAXI@Z" )
};
struct Rva008A4C00Value : Rva00899560Value {
    union { float m_value; Rva008A4C00Value *m_next; };
    __forceinline Rva008A4C00Value(float value) : Rva00899560Value(6), m_value(value) {}
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D29B0Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A4C70Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D29A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A4C90SizedDeleting@@UAEPAXI@Z" )
};
// The pooled-integer free head at 0x013387D0 is the defining Rva008D2A10 list
// (see game/GameEngine/Source/Common/Rva008D2A10Link.cpp); it has no header,
// so forward-declare it and spell the reference with its defining type.
class Rva008D2A10;
extern "C" Rva008D2A10 *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define g_rva008D2A10 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")
class Rva008D29A0;
extern Rva008D29A0 *g_rva008D29A0;
static __forceinline Rva008A1110Value *makeInteger(int value) {
    Rva008A1110Value *object = (Rva008A1110Value *)g_rva008D2A10;
    if (object) {
        g_rva008D2A10 = (Rva008D2A10 *)object->m_next;
        g_rva01337810GcRoots->addPooled(object);
        object->m_value = value;
        return object;
    }
    return new Rva008A1110Value(value);
}
static __forceinline Rva008A4C00Value *makeFloat(float value) {
    Rva008A4C00Value *object = (Rva008A4C00Value *)g_rva008D29A0;
    if (object) {
        g_rva008D29A0 = (Rva008D29A0 *)object->m_next;
        g_rva01337810GcRoots->addPooled(object);
        object->m_value = value;
        return object;
    }
    return new Rva008A4C00Value(value);
}
class BfmeItemDX;
void bfmePush(BfmeItemDX *);
class Rva00897670HeaderedDelete {
public:
    static void operator delete(void *, unsigned);
};
class Rva00899F00Base : public Rva00897670HeaderedDelete {
public:
    Rva00899F00Base(unsigned, int);
    static void *operator new(unsigned size) {
        char *raw = (char *)Rva008C5D70Alloc(size + 8);
        char *p = raw + 8;
        bfmePush((BfmeItemDX *)p);
        return p;
    }
    char bytes[32];
};
struct BfmeStringData3AF0 { unsigned short m_refCount, m_length, m_capacity, m_unknown06; };
struct BfmeStringPool3AF0 { void *m_unknown00; void (__cdecl *free)(void *); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
class BfmeStrVKI {
public:
    void bfmeSetVKI(const char *);
    __forceinline BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
    __forceinline ~BfmeStrVKI() {
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_rva01337A30AllocPair->free(old);
    }
    __forceinline BfmeStrVKI &operator=(const BfmeStrVKI &other) {
        ++other.m_data->m_refCount;
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_rva01337A30AllocPair->free(old);
        m_data = other.m_data;
        return *this;
    }
    BfmeStringData3AF0 *m_data;
};
class Rva8D0D80String;
class Rva8D0D80Value;
class Rva8D0D80Table { public: void add(Rva8D0D80String *, Rva8D0D80Value *); };
extern unsigned Rva008A5250LastKey;
// retail 0x013377D8; defining spelling (BfmePicker1284.cpp), declared
// incomplete here because only raw fields at +0x127c.. are read.
struct BfmePickWorld1284;
extern BfmePickWorld1284 *g_bfmeHolderBU;
// Opaque Apt emit key at retail VA 0x0133853C: used only by address (see
// targets/game/reverse/identity_evidence/0133853c-key.md). Retail holds 0,
// so a one-byte BSS definition matches; the true bound is unevidenced.
char key0133853C[1];
Rva00899F00Base *axisEvent008A6CB0() {
    unsigned event = 0x1f7;
    unsigned id = 0;
    if (Rva008A5250LastKey) {
        event = Rva008A5250LastKey >> 17;
        id = (Rva008A5250LastKey >> 2) & 0xff;
    }
    id -= 2;
    Rva00899F00Base *result = new Rva00899F00Base(0x1b, 8);
    Rva8D0D80Value *integer = (Rva8D0D80Value *)makeInteger(id);
    Rva8D0D80Table *table = (Rva8D0D80Table *)((char *)result + 8);
    table->add((Rva8D0D80String *)key0133853C, integer);
    BfmeStrVKI key("fXAxisValue");
    if (event == 0x1f5) {
        Rva8D0D80Value *x = (Rva8D0D80Value *)makeFloat(*(float *)((char *)g_bfmeHolderBU + 0x127c));
        Rva8D0D80Value *y = (Rva8D0D80Value *)makeFloat(*(float *)((char *)g_bfmeHolderBU + 0x1280));
        table->add((Rva8D0D80String *)&key, x);
        key = "fYAxisValue";
        table->add((Rva8D0D80String *)&key, y);
    } else if (event == 0x1f6) {
        Rva8D0D80Value *x = (Rva8D0D80Value *)makeFloat(*(float *)((char *)g_bfmeHolderBU + 0x128c));
        Rva8D0D80Value *y = (Rva8D0D80Value *)makeFloat(*(float *)((char *)g_bfmeHolderBU + 0x1290));
        key = "fXAxisValue";
        table->add((Rva8D0D80String *)&key, x);
        key = "fYAxisValue";
        table->add((Rva8D0D80String *)&key, y);
    }
    return result;
}
