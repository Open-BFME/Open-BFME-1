// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// RVA 0x008B2F50: base native property lookup of the Apt XML node value (vtable
// 0x011369F0 slot 10, installed by the constructor 0x008B2EF0).  The matched derived
// dispatcher 0x008B3C40 calls it before its own lookup.  Evidence:
// targets/game/reverse/identity_evidence/008b2f50-native-property-dispatch.md
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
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
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A1180Zero@@QBEHXZ")() throw(...);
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
// The concrete classes supply slots 3 and 4 in their own tables.
// This unit emits the base and integer tables in the pooled integer path.
struct Rva00899560Value {
#include "../Rva00899560ValueSlots.inl"
    unsigned m_flags;
    __declspec(dllimport) __forceinline Rva00899560Value(int type) {
        unsigned flags = (((m_flags & ~0x3f) | type) & 0xF000803F) | 0x8000;
        m_flags = flags;
        if (type != 0x1c && type != 0xa) {
            m_flags = flags | 0x40000000;
            g_rva01337810GcRoots->addPooled(this);
        } else
            m_flags = flags & 0xBFFFFFFF;
    }
    Rva00899560Value() {}
    static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
};
struct Rva008A1110Value : Rva00899560Value {
    union {
        int m_value;
        Rva008A1110Value *m_next;
    };
    __declspec(dllimport) __forceinline Rva008A1110Value(int x) : Rva00899560Value(7), m_value(x) {}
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
void *Rva008A90F0(unsigned);
void *Rva008B2AE0(unsigned);
void *Rva008B2B40(unsigned);
class BfmeItemDX;
void bfmeRemove(BfmeItemDX *block);
extern void (__cdecl *TheBfmeFree)(void *, unsigned);
class Rva008A9120HeaderedDelete { public: static void operator delete(void *, unsigned); };
class Rva00897670HeaderedDelete { public: static void operator delete(void *, unsigned); };
class Rva00899FC0 : public Rva00897670HeaderedDelete {
public:
    // dllimport __forceinline emits no copy here (docs/shape_levers.md):
    // Rva008B4DA0CandidateLookup.cpp emits the retail body 0x00897640.
    typedef void *Memory;
    typedef unsigned Size;
    __declspec(dllimport) static __forceinline Memory operator new(Size n) { return Rva00897640(n); }
    Rva00899FC0(int);
    virtual void retain();
    unsigned m_flags;
    char m_unmodelled08[0x18];
    int m_value20;
};

struct StringBlock008B3C40 { unsigned short refs, length; };
struct String008B3C40 { StringBlock008B3C40 *data; };
class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty; // shared empty string block
struct BfmeStringPool3AF0 { void *m_unknown00; void (__cdecl *free)(void *); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
class BfmeStrVKK { public: void bfmeTruncVKK(unsigned); };
class BfmeStrVKI { public: void bfmeSetVKI(const char *); };
class Rva8D0D80String {
public:
    Rva8D0D80String(const char *text) { ((BfmeStrVKI *)this)->bfmeSetVKI(text); }
    __forceinline ~Rva8D0D80String() {
        StringBlock008B3C40 *block = m_block;
        --block->refs;
        if (block->refs == 0)
            g_rva01337A30AllocPair->free(block);
    }
    StringBlock008B3C40 *m_block;
};
class Rva8D0D80Value;
class Rva8D0D80Table {
public:
    void add(Rva8D0D80String *name, Rva8D0D80Value *value);
};

class Rva008A9B00 : public Rva00899560Value {
public:
    virtual void tableSlot03();
    virtual void tableSlot04();
    Rva008A9B00();
    static void operator delete(void *, unsigned);
    StringBlock008B3C40 *field08;
    Rva008A9B00 *field0C;
};
// The Apt string free list head, defined in Common/Data/Rva01338478.cpp.
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;
static __forceinline Rva008A9B00 *&stringFreeHead() { return *(Rva008A9B00 **)&g_rva01338478NodeHead; }
static __forceinline Rva008A9B00 *pooledString() {
    Rva008A9B00 *v = stringFreeHead();
    if (v) {
        stringFreeHead() = v->field0C;
        g_rva01337810GcRoots->addPooled(v);
        if (v->field08 != (StringBlock008B3C40 *)&g_rva012D5298Empty)
            ((BfmeStrVKK *)&v->field08)->bfmeTruncVKK(0);
    } else v = new Rva008A9B00;
    return v;
}
class Rva008B2EA0Node { public: void append(void *); };
extern void *g_rva008B2EA0Base;

// Allocated wrappers: each class's operator new is its own eight-byte-headered
// allocator.
class Rva008B2EF0 : public Rva00899560Value {
public:
    virtual void tableSlot03();
    virtual void tableSlot04();
    static void *operator new(unsigned n) { return Rva008B2AE0(n); }
    static void operator delete(void *p, unsigned n);
    Rva008B2EF0(unsigned, unsigned);
    char m_unmodelled08[0x18];
    unsigned m_value20;
    unsigned m_value24;
};
class Rva008D5750Object : public Rva00899560Value {
public:
    virtual void tableSlot03();
    virtual void tableSlot04();
    static void *operator new(unsigned n) { return Rva008B2B40(n); }
    static void operator delete(void *p, unsigned n);
    Rva008D5750Object(int, void *);
    Rva8D0D80Table m_table;
    char m_unmodelled09[0x17];
    void *m_value20;
};
class BfmeE1242;
class BfmeN1242 { public: void rva008B8E10(int, BfmeE1242 *); };
class Rva008B9C90HeaderedDeleting : public Rva00899560Value, public Rva008A9120HeaderedDelete {
public:
    virtual void tableSlot03();
    virtual void tableSlot04();
    static void *operator new(unsigned n) { return Rva008A90F0(n); }
    Rva008B9C90HeaderedDeleting();
    char m_unmodelled08[0x24];
};

struct NativePair008B2F50 { const char *name; const char *value; };
struct NativeSlots008B2F50 {
    virtual void slot00();
    virtual void slot04();
    virtual NativePair008B2F50 slot08();
    virtual NativePair008B2F50 slot0C();
    virtual void slot10();
    virtual void *slot14();
    virtual void *slot18();
    virtual void slot1C();
    virtual void *slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void *slot2C();
    virtual void *slot30();
    virtual const void *slot34();
    virtual void slot38();
    virtual int slot3C();
    virtual const void *slot40();
    virtual void slot44();
    virtual void *slot48();
    virtual void *slot4C();
};
class NativeProperties008B3C40;
class PropertyLookup008B2F50 {
public:
    char m_unmodelled00[0x20];
    NativeSlots008B2F50 *m_value20;
    Rva00899560Value *lookup(NativeProperties008B3C40 *, String008B3C40 *);
};
class AptValue;
extern AptValue *g_bfmeFallbackDB;
// Six cached native functions; 0x008B2BD0 releases them under these names.
class Rva008B2BD0Item {
public:
    virtual void retain();
    virtual void release();
    unsigned m_flags;
};
extern Rva008B2BD0Item *g_rva008B2BD0_0;
extern Rva008B2BD0Item *g_rva008B2BD0_1;
extern Rva008B2BD0Item *g_rva008B2BD0_2;
extern Rva008B2BD0Item *g_rva008B2BD0_3;
extern Rva008B2BD0Item *g_rva008B2BD0_4;
extern Rva008B2BD0Item *g_rva008B2BD0_5;
class AptValue;
AptValue *Rva008B2DB0Get();
AptValue *Rva008B2DC0Get();
AptValue *Rva008B2DD0Get();
AptValue *Rva008B2DE0Get();
struct Rva008B2E60Value;
AptValue *aptQueryBool(Rva008B2E60Value *, int);
class Rva008B2EA0Obj;
void *rva008B2EA0Walk(Rva008B2EA0Obj *);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Emits no code; the extra use keeps the list index in the register retail gives it.
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

#define NATIVE_FUNCTION(global, callback)                                   \
    if (!global) {                                                          \
        global = (Rva008B2BD0Item *)new Rva00899FC0((int)(callback));                        \
        global->m_flags = (global->m_flags & 0xffffc07f) | 0x40;            \
        global->retain();                                                   \
    }                                                                       \
    return (Rva00899560Value *)global;

Rva00899560Value *PropertyLookup008B2F50::lookup(NativeProperties008B3C40 *owner, String008B3C40 *key) {
    if (owner) {
    const R4Word *word = Rva008D5DC0((char *)key->data + 8, key->data->length);
    if (word) {
    switch (word->id) {
    case 1:
        NATIVE_FUNCTION(g_rva008B2BD0_0, Rva008B2DB0Get)
    case 2: {
        Rva008D5750Object *object = new Rva008D5750Object(0x22, m_value20);
        if (m_value20) {
            NativePair008B2F50 it = m_value20->slot08();
            while (it.name && it.value) {
                Rva008A9B00 *text = pooledString();
                ((Rva008B2EA0Node *)text)->append((void *)it.value);
                Rva8D0D80String name(it.name);
                object->m_table.add(&name, (Rva8D0D80Value *)text);
                it = m_value20->slot0C();
            }
        }
        if (object) return object;
        return (Rva00899560Value *)g_bfmeFallbackDB;
    }
    case 3: {
        if (!m_value20) return (Rva00899560Value *)g_bfmeFallbackDB;
        Rva008B9C90HeaderedDeleting *array = new Rva008B9C90HeaderedDeleting;
        if (!array) return 0;
        void *item = m_value20->slot14();
        int index = 0;
        while (item) {
            KEEP_USE(index)
            ((BfmeN1242 *)array)->rva008B8E10(index, (BfmeE1242 *)new Rva008B2EF0(0x20, (unsigned)item));
            ++index;
            item = m_value20->slot18();
        }
        return array;
    }
    case 4:
        NATIVE_FUNCTION(g_rva008B2BD0_1, Rva008B2DC0Get)
    case 5: {
        if (m_value20) {
            void *item = m_value20->slot20();
            if (item) {
                Rva00899560Value *v = new Rva008B2EF0(0x20, (unsigned)item);
                if (v->m_flags & 0x8000) return v;
                break;
            }
        }
        return (Rva00899560Value *)g_bfmeFallbackDB;
    }
    case 6:
        NATIVE_FUNCTION(g_rva008B2BD0_2, aptQueryBool)
    case 7:
        NATIVE_FUNCTION(g_rva008B2BD0_3, Rva008B2DD0Get)
    case 8: {
        if (m_value20) {
            void *item = m_value20->slot2C();
            if (item) {
                Rva00899560Value *v = new Rva008B2EF0(0x20, (unsigned)item);
                if (v->m_flags & 0x8000) return v;
                break;
            }
        }
        return (Rva00899560Value *)g_bfmeFallbackDB;
    }
    case 9: {
        if (m_value20) {
            void *item = m_value20->slot30();
            if (item) {
                Rva00899560Value *v = new Rva008B2EF0(0x20, (unsigned)item);
                if (v->m_flags & 0x8000) return v;
                break;
            }
        }
        return (Rva00899560Value *)g_bfmeFallbackDB;
    }
    case 10: {
        Rva008A9B00 *v = pooledString();
        ((Rva008B2EA0Node *)v)->append((char *)g_rva008B2EA0Base + 8);
        if (m_value20) {
            const void *text = m_value20->slot34();
            if (text) ((Rva008B2EA0Node *)v)->append((void *)text);
        }
        return v;
    }
    case 11:
        if (!m_value20) return (Rva00899560Value *)g_bfmeFallbackDB;
        return pooledInteger(m_value20->slot3C());
    case 12: {
        Rva008A9B00 *v = pooledString();
        ((Rva008B2EA0Node *)v)->append((char *)g_rva008B2EA0Base + 8);
        if (m_value20) {
            const void *text = m_value20->slot40();
            if (text) ((Rva008B2EA0Node *)v)->append((void *)text);
        }
        return v;
    }
    case 13: {
        Rva00899560Value *v = (Rva00899560Value *)g_bfmeFallbackDB;
        if (m_value20) {
            void *item = m_value20->slot48();
            if (item) {
                v = new Rva008B2EF0(0x20, (unsigned)item);
                if (v->m_flags & 0x8000) return v;
            }
        }
        return v;
    }
    case 14: {
        if (m_value20) {
            void *item = m_value20->slot4C();
            if (item) {
                Rva00899560Value *v = new Rva008B2EF0(0x20, (unsigned)item);
                if (v->m_flags & 0x8000) return v;
                break;
            }
        }
        return (Rva00899560Value *)g_bfmeFallbackDB;
    }
    case 15:
        NATIVE_FUNCTION(g_rva008B2BD0_4, Rva008B2DE0Get)
    case 16:
        NATIVE_FUNCTION(g_rva008B2BD0_5, rva008B2EA0Walk)
    }
    }
    }
    return 0;
}

// The constructor body 0x008D5750 under the name of its row.
#pragma comment(linker, "/alternatename:??0Rva008D5750Object@@QAE@HPAX@Z=?bfmeGo911F@BfmeThing911F@@QAEPAV1@HPAX@Z")

// 0x008B2B10. The allocation includes an eight-byte header.
void Rva008B2EF0::operator delete(void *p, unsigned n)
{
    bfmeRemove(static_cast<BfmeItemDX *>(p));
    TheBfmeFree(static_cast<char *>(p) - 8, n + 8);
}

// 0x008B2B70. The allocation includes an eight-byte header.
void Rva008D5750Object::operator delete(void *p, unsigned n)
{
    bfmeRemove(static_cast<BfmeItemDX *>(p));
    TheBfmeFree(static_cast<char *>(p) - 8, n + 8);
}
