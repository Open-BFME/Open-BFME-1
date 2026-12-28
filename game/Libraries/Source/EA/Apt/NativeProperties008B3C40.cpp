// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899670SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A11A0SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D2A10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D2A80@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D2A20Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D2A90Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00899650Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A1180Zero@@QBEHXZ")() throw(...);

// RVA 008B3C40: native property dispatch; split from the oversized 008B3AA0 dump.
// Evidence: targets/game/reverse/identity_evidence/008b3aa0-boundaries-and-008b3c40-callee.md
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
extern "C" Rva008A1110Value *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define Rva013387D0 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")
static __forceinline Rva008A1110Value *pooledInteger(int value) {
    Rva008A1110Value *v = Rva013387D0;
    if (v) {
        Rva013387D0 = v->m_next;
        g_rva01337810GcRoots->addPooled(v);
        v->m_value = value;
        return v;
    }
    return new Rva008A1110Value(value);
}

struct R4Word { const char *name; int id; };
const R4Word *Rva008D5DC0(const char *, unsigned);
void *Rva00897640(unsigned);
class Rva00897670HeaderedDelete { public: static void operator delete(void *, unsigned); };
class Rva00899FC0 : public Rva00897670HeaderedDelete {
public:
    static void *operator new(unsigned n);
    __declspec(noinline) Rva00899FC0(int);
    void *vtable;
    unsigned flags;
    char field08[0x18];
    int field20;
};
class BfmeS1082 {
public:
    virtual void slot00();
    virtual void slot04();
    unsigned flags;
};

struct Rva008995E0Value : Rva00899560Value {
    union { bool m_value; Rva008995E0Value *m_next; };
    __forceinline Rva008995E0Value(bool x) : Rva00899560Value(5), m_value(x) {}
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A90Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva00899650Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A80@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva00899670SizedDeleting@@UAEPAXI@Z" )
};
class Rva008D2A80;
extern Rva008D2A80 *g_rva008D2A80;
static __forceinline Rva008995E0Value *pooledBoolean(bool value) {
    Rva008995E0Value *v = (Rva008995E0Value *)g_rva008D2A80;
    if (v) {
        g_rva008D2A80 = (Rva008D2A80 *)v->m_next;
        g_rva01337810GcRoots->addPooled(v);
        v->m_value = value;
        return v;
    }
    return new Rva008995E0Value(value);
}
struct StringBlock008B3C40 { unsigned short refs, length; };
struct String008B3C40 { StringBlock008B3C40 *data; };
// Retail 0x012D5298 is ?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A
// (data_rows.csv, Common/Data/Rva012D5298.cpp); g_default012D5298 was only a pin.
class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
#define g_default012D5298 ( *(StringBlock008B3C40 *)&g_rva012D5298Empty )
class BfmeStrVKK { public: void bfmeTruncVKK(unsigned); };
class Rva008A9B00 {
public:
    static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
    Rva008A9B00();
    static void operator delete(void *, unsigned);
    void *vtable;
    unsigned m_flags;
    StringBlock008B3C40 *field08;
    Rva008A9B00 *field0C;
};
// The Apt global node free list at 0x01338478, defined once by
// game/GameEngine/Source/Common/Data/Rva01338478.cpp.  This TU keeps its own
// view of a node (Rva008A9B00) and reaches the next link through it.
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;
static __forceinline Rva008A9B00 *&rva01338478FreeHead() {
    return *(Rva008A9B00 **)&g_rva01338478NodeHead;
}
static __forceinline Rva008A9B00 *pooledString() {
    Rva008A9B00 *v = rva01338478FreeHead();
    if (v) {
        rva01338478FreeHead() = v->field0C;
        g_rva01337810GcRoots->addPooled(v);
        if (v->field08 != &g_default012D5298)
            ((BfmeStrVKK *)&v->field08)->bfmeTruncVKK(0);
    } else v = new Rva008A9B00;
    return v;
}
class Rva008B2EA0Node { public: void append(void *); };
extern void *g_rva008B2EA0Base;
struct NativeSlots008B3C40 {
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4C();
    virtual void slot50();
    virtual void slot54();
    virtual void * slot58();
    virtual void slot5C();
    virtual void slot60();
    virtual void slot64();
    virtual void * slot68();
    virtual void slot6C();
    virtual void slot70();
    virtual void slot74();
    virtual void slot78();
    virtual int slot7C();
    virtual void slot80();
    virtual int slot84();
    virtual void slot88();
    virtual void slot8C();
    virtual void slot90();
    virtual int slot94();
};
class NativeProperties008B3C40 {
public:
    void *field00;
    unsigned field04;
    char field08[0x18];
    NativeSlots008B3C40 *field20;
    void *lookup(NativeProperties008B3C40 *, String008B3C40 *);
};
class PropertyLookup008B2F50 {
public:
    Rva00899560Value *lookup(NativeProperties008B3C40 *, String008B3C40 *);
};
extern BfmeS1082 *g_bfmeS1082_0;
extern char Va00CB3A40[];
extern BfmeS1082 *g_bfmeS1082_1;
extern char Va00CB3A70[];
extern BfmeS1082 *g_bfmeS1082_2;
extern char Va00CB3AA0[];
extern BfmeS1082 *g_bfmeS1082_3;
extern char Va00CB3B70[];
void *NativeProperties008B3C40::lookup(NativeProperties008B3C40 *owner, String008B3C40 *key) {
    owner->field04 = (owner->field04 & ~0x3fu) | 0x20;
    Rva00899560Value *inherited = ((PropertyLookup008B2F50 *)this)->lookup(owner, key);
    owner->field04 = (owner->field04 & ~0x3fu) | 0x21;
    if (inherited && (inherited->m_flags & 0x8000)) return inherited;
    const R4Word *word = Rva008D5DC0((char *)key->data + 8, key->data->length);
    if (word) {
        NativeSlots008B3C40 *native = field20;
        switch (word->id) {
        case 100: {
            Rva008A9B00 *v = pooledString();
            ((Rva008B2EA0Node *)v)->append((char *)g_rva008B2EA0Base + 8);
            if (field20) {
                void *text = native->slot58();
                if (text) ((Rva008B2EA0Node *)v)->append(text);
            }
            return v;
        }
        case 103: {
            Rva008A9B00 *v = pooledString();
            ((Rva008B2EA0Node *)v)->append((char *)g_rva008B2EA0Base + 8);
            if (field20) {
                void *text = native->slot68();
                if (text) ((Rva008B2EA0Node *)v)->append(text);
            }
            return v;
        }
        case 104:
            if (!g_bfmeS1082_0) {
                g_bfmeS1082_0 = (BfmeS1082 *)new Rva00899FC0((int)Va00CB3A40);
                g_bfmeS1082_0->flags = (g_bfmeS1082_0->flags & 0xffffc07f) | 0x40;
                g_bfmeS1082_0->slot00();
            }
            return g_bfmeS1082_0;
        case 105:
            if (!g_bfmeS1082_1) {
                g_bfmeS1082_1 = (BfmeS1082 *)new Rva00899FC0((int)Va00CB3A70);
                g_bfmeS1082_1->flags = (g_bfmeS1082_1->flags & 0xffffc07f) | 0x40;
                g_bfmeS1082_1->slot00();
            }
            return g_bfmeS1082_1;
        case 106: return pooledBoolean(native->slot7C() != 0);
        case 107:
            if (!g_bfmeS1082_2) {
                g_bfmeS1082_2 = (BfmeS1082 *)new Rva00899FC0((int)Va00CB3AA0);
                g_bfmeS1082_2->flags = (g_bfmeS1082_2->flags & 0xffffc07f) | 0x40;
                g_bfmeS1082_2->slot00();
            }
            return g_bfmeS1082_2;
        case 108: return pooledBoolean(native->slot84() != 0);
        case 109:
            if (!g_bfmeS1082_3) {
                g_bfmeS1082_3 = (BfmeS1082 *)new Rva00899FC0((int)Va00CB3B70);
                g_bfmeS1082_3->flags = (g_bfmeS1082_3->flags & 0xffffc07f) | 0x40;
                g_bfmeS1082_3->slot00();
            }
            return g_bfmeS1082_3;
        case 112: return pooledInteger(native->slot94());
        }
    }
    return 0;
}
