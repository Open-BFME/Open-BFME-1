// ?rva008AF330@@YAPAVRva008A4C00Value@@PAX@Z
// RVA 008AF330: convert an eligible pooled string through the callback at
// VA 013378B8, then return a pooled float value. Retail independently proves
// the callback ABI as int __cdecl(const char*, int): two pushed words,
// caller cleanup, EAX spilled and converted with FILD before a float store.
// Native value constructors preserve vtables 01135D68 and 01136698. The
// typed pool template also preserves the distinct base/derived alias contexts.
// The source kind and callback remain address-qualified: no guessed API name.
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A4C90SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D29A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D29B0Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A4C70Zero@@QBEHXZ")() throw(...);

struct BfmeStringData3AF0 {
    unsigned short m_refCount, m_length, m_capacity, m_flags;
};
struct BfmeStringPool3AF0 {
    void *m_unused;
    void (__cdecl *free)(void *);
};
class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298
static inline BfmeStringData3AF0 *sharedEmptyString012D5298()
{
	return (BfmeStringData3AF0 *)&g_rva012D5298Empty;
}
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeStrVKJ {
public:
    BfmeStrVKJ() : m_data(sharedEmptyString012D5298()) { ++m_data->m_refCount; }
    BfmeStrVKJ *bfmeAssignVKJ(const BfmeStrVKJ &other);
    ~BfmeStrVKJ() {
        BfmeStringData3AF0 *data = m_data;
        if (--data->m_refCount == 0) g_rva01337A30AllocPair->free(data);
    }
    BfmeStringData3AF0 *m_data;
};

class Rva00899560Value;
struct Rva00899560Pool {
    int m_capacity, m_count;
    Rva00899560Value **m_items;
    template<class V> __forceinline void addPooled(V *v) {
        int &count=m_count;
        if(count>=m_capacity) {v->m_flags &= 0xBFFFFFFF;return;}
        m_items[count]=v;
        ++count;
    }
};
extern Rva00899560Pool *g_rva01337810GcRoots;
class Rva00899560Value {
public:
    virtual ~Rva00899560Value();
    unsigned int m_flags;
    __forceinline Rva00899560Value(int type) {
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
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);

class Rva008A4C00Value : public Rva00899560Value {
public:
    static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
    __forceinline Rva008A4C00Value(float value) : Rva00899560Value(6), m_value(value) {}
    union { Rva008A4C00Value *m_next; float m_value; };
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D29B0Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A4C70Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D29A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A4C90SizedDeleting@@UAEPAXI@Z" )
};

// The free-list head at 0x013387CC is the global this TU spells
// Rva008AF330Head; Rva008D29A0Link.cpp defines it as ?g_rva008D29A0, a
// Rva008D29A0*. Only the pointer value moves here, so the defining name is
// referenced by its own class name (forward declared, never defined here).
class Rva008D29A0;
extern Rva008D29A0 *g_rva008D29A0;
extern int (__cdecl *Rva013378B8)(const char *, int);

static __forceinline Rva008A4C00Value *makeValue(float value)
{
    Rva008A4C00Value *result = (Rva008A4C00Value *)g_rva008D29A0;
    if (result) {
        g_rva008D29A0 = (Rva008D29A0 *)result->m_next;
        g_rva01337810GcRoots->addPooled(result);
        result->m_value = value;
        return result;
    }
    return new Rva008A4C00Value(value);
}

Rva008A4C00Value *rva008AF330(void *owner)
{
    BfmeStrVKJ text;
    unsigned int bits = *(unsigned int *)((char *)owner + 4);
    int type = bits & 0x3f;
    if (type >= 0x0c && type <= 0x13 && !((unsigned char)(~(bits >> 15)) & 1)) {
        if (type == 0x12) {
            void *source = *(void **)((char *)owner + 0x50);
            source = *(void **)((char *)source + 0x34);
            text.bfmeAssignVKJ(*(BfmeStrVKJ *)((char *)source + 4));
        }
    }
    float value = 0.0f;
    bits = *(unsigned int *)((char *)owner + 4);
    type = bits & 0x3f;
    if ((unsigned char)type == 0x12 && !((unsigned char)(~(bits >> 15)) & 1))
        value = (float)Rva013378B8((const char *)text.m_data + 8, 0);

    return makeValue(value);
}
