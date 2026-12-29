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

// RVA 008AB0E0: Apt string property dispatch (__stdcall owner, key; ret 8).
// The key is hashed through the string-method table Rva008A9710; id 1 returns
// the owner's name length as a pooled integer (getName + bfmeUtf8Length), ids
// 2..13 lazily build and cache one native callable (0x24 bytes, ctor 0x00899FC0)
// per string method -- the landed callbacks 0x008A9E20..0x008AAFD0 (substring,
// slice, codepoint and string-builder bodies). No symbol names the function,
// so it keeps the address token. Model: ArrayProperties008BA0B0.cpp (pooled
// integer and callable caches) and SubstringValue008AAB20.cpp (string handle).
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

struct BfmeStringData3AF0 {
    unsigned short m_refCount, m_length, m_capacity, m_unknown06;
};
struct BfmeStringPool3AF0 {
    void *m_unknown00;
    void (__cdecl *free)(void *);
};
class EAStringC { public: class StringDataC; int bfmeUtf8Length() const; };
extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
class Rva8CD130String {
public:
    __forceinline Rva8CD130String() {
        m_data = (BfmeStringData3AF0 *)&g_rva012D5298Empty;
        ++m_data->m_refCount;
    }
    __forceinline ~Rva8CD130String() {
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_rva01337A30AllocPair->free(old);
    }
    BfmeStringData3AF0 *m_data;
};
class Rva8CD130Value { public: void getName(Rva8CD130String *output); };

struct R4Word { const char *name; int id; };
const R4Word *Rva008A9710(const char *, unsigned);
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
// The defining declaration of this class lives in
// game/GameEngine/Source/Common/Rva008A98B0ReleaseAll.cpp (no header covers it);
// the layout members this TU needs are TU-local extensions of that name.
class Rva008A98B0Releasable {
public:
    virtual void slot00();
    virtual void slot04();
    unsigned flags;
};
struct StringBuffer008AB0E0 { unsigned short field00, field02; char field04[4]; };
struct String008AB0E0 { StringBuffer008AB0E0 *field00; };

// The twelve string-method callbacks, by retail VA.
extern "C" void __identifier("?rva008A9E20CodepointStringValue@@YAPAVRva008A9B00@@PAVAptValue@@@Z")();
#define Va00CA9E20 __identifier("?rva008A9E20CodepointStringValue@@YAPAVRva008A9B00@@PAVAptValue@@@Z")
extern "C" void __identifier("?rva008A9F70CodepointStringValue@@YAPAVRva008A9B00@@PAVAptValue@@@Z")();
#define Va00CA9F70 __identifier("?rva008A9F70CodepointStringValue@@YAPAVRva008A9B00@@PAVAptValue@@@Z")
extern "C" void __identifier("?rva008AA130@@YAPAURva008C3B60Node@@PAVBfmeHostEAW@@H@Z")();
#define Va00CAA130 __identifier("?rva008AA130@@YAPAURva008C3B60Node@@PAVBfmeHostEAW@@H@Z")
extern "C" void __identifier("?rva008AA2B0@@YAPAURva008C3B60Node@@HH@Z")();
#define Va00CAA2B0 __identifier("?rva008AA2B0@@YAPAURva008C3B60Node@@HH@Z")
extern "C" void __identifier("?findStringValue008A9C30@@YAPAURva008A1110Value@@PAVRva8CD130Value@@H@Z")();
#define Va00CA9C30 __identifier("?findStringValue008A9C30@@YAPAURva008A1110Value@@PAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?Rva008A99C0Get@@YAPAVAptValue@@XZ")();
#define Va00CA99C0 __identifier("?Rva008A99C0Get@@YAPAVAptValue@@XZ")
extern "C" void __identifier("?sliceValue008AA420@@YAPAVRva008A9B00@@PAVRva8CD130Value@@H@Z")();
#define Va00CAA420 __identifier("?sliceValue008AA420@@YAPAVRva008A9B00@@PAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?rva008AA650StringSplit@@YAPAXPAVRva8CD130Value@@H@Z")();
#define Va00CAA650 __identifier("?rva008AA650StringSplit@@YAPAXPAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?substringValue008AAB20@@YAPAVRva008A9B00@@PAVRva8CD130Value@@H@Z")();
#define Va00CAAB20 __identifier("?substringValue008AAB20@@YAPAVRva008A9B00@@PAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?substringBoundsValue008AACF0@@YAPAVRva008A9B00@@PAVRva8CD130Value@@H@Z")();
#define Va00CAACF0 __identifier("?substringBoundsValue008AACF0@@YAPAVRva008A9B00@@PAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?rva8AAEC0MakeString@@YAPAVRva008A9B00@@PAVBfmeE1233@@@Z")();
#define Va00CAAEC0 __identifier("?rva8AAEC0MakeString@@YAPAVRva008A9B00@@PAVBfmeE1233@@@Z")
extern "C" void __identifier("?rva008AAFD0Make@@YAPAVRva008A9B00@@PAVBfmeE1233@@@Z")();
#define Va00CAAFD0 __identifier("?rva008AAFD0Make@@YAPAVRva008A9B00@@PAVBfmeE1233@@@Z")

// Retail 0x01337AC8..0x01337AF4: one cached callable per string method.
// These are the twelve release-loop slots released by
// ?rva008A98B0ReleaseAll@@YAXXZ, so they carry its defining names.
extern Rva008A98B0Releasable *g_rva008A98B0_0;
extern Rva008A98B0Releasable *g_rva008A98B0_1;
extern Rva008A98B0Releasable *g_rva008A98B0_2;
extern Rva008A98B0Releasable *g_rva008A98B0_3;
extern Rva008A98B0Releasable *g_rva008A98B0_4;
extern Rva008A98B0Releasable *g_rva008A98B0_5;
extern Rva008A98B0Releasable *g_rva008A98B0_6;
extern Rva008A98B0Releasable *g_rva008A98B0_7;
extern Rva008A98B0Releasable *g_rva008A98B0_8;
extern Rva008A98B0Releasable *g_rva008A98B0_9;
extern Rva008A98B0Releasable *g_rva008A98B0_10;
extern Rva008A98B0Releasable *g_rva008A98B0_11;

#define CACHED_METHOD(cache, callback) \
    if (!cache) { \
        cache = (Rva008A98B0Releasable *)new Rva00899FC0((int)callback); \
        cache->flags = (cache->flags & 0xffffc07f) | 0x40; \
        cache->slot00(); \
    } \
    return cache;

void *__stdcall Rva008AB0E0StringProperties(Rva8CD130Value *owner, String008AB0E0 *key)
{
    if (owner) {
        const R4Word *word = Rva008A9710((char *)key->field00 + 8, key->field00->field02);
        if (word) {
            switch (word->id) {
            case 1: {
                Rva8CD130String name;
                owner->getName(&name);
                return pooledInteger(((EAStringC *)&name)->bfmeUtf8Length());
            }
            case 2: CACHED_METHOD(g_rva008A98B0_0, Va00CA9E20)
            case 3: CACHED_METHOD(g_rva008A98B0_1, Va00CA9F70)
            case 4: CACHED_METHOD(g_rva008A98B0_2, Va00CAA130)
            case 5: CACHED_METHOD(g_rva008A98B0_3, Va00CAA2B0)
            case 6: CACHED_METHOD(g_rva008A98B0_4, Va00CA9C30)
            case 7: CACHED_METHOD(g_rva008A98B0_5, Va00CA99C0)
            case 8: CACHED_METHOD(g_rva008A98B0_6, Va00CAA420)
            case 9: CACHED_METHOD(g_rva008A98B0_7, Va00CAA650)
            case 10: CACHED_METHOD(g_rva008A98B0_8, Va00CAAB20)
            case 11: CACHED_METHOD(g_rva008A98B0_9, Va00CAACF0)
            case 12: CACHED_METHOD(g_rva008A98B0_10, Va00CAAEC0)
            case 13: CACHED_METHOD(g_rva008A98B0_11, Va00CAAFD0)
            }
        }
    }
    return 0;
}
