// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899670SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A11A0SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A4C90SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D29A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D2A10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D2A80@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D29B0Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D2A20Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D2A90Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00899650Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A1180Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A4C70Zero@@QBEHXZ")() throw(...);

// RVA 008B0EE0: Apt object member lookup by name. Text fields first try the text
// property table, then every movie object tries the common property and method table.
// Structure from the BFME 2 AptCharacterObjectMemberLookup.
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
    static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
#include "Rva00899560ValueSlots.inl"
};
struct Rva008995E0Value : Rva00899560Value {
    union {
        bool m_value;
        Rva008995E0Value *m_next;
    };
    __declspec(dllimport) __forceinline Rva008995E0Value(bool x) : Rva00899560Value(5), m_value(x) {}
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A90Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva00899650Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A80@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva00899670SizedDeleting@@UAEPAXI@Z" )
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
class Rva008A4C00Value : public Rva00899560Value {
  public:
    union {
        float m_value;
        Rva008A4C00Value *m_next;
    };
    __declspec(dllimport) __forceinline Rva008A4C00Value(float x) : Rva00899560Value(6), m_value(x) {}
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D29B0Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A4C70Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D29A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A4C90SizedDeleting@@UAEPAXI@Z" )
};
class Rva008D2A80;
extern Rva008D2A80 *g_rva008D2A80;
extern "C" Rva008A1110Value *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define Rva013387D0 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")
extern "C" Rva008A4C00Value *__identifier("?g_rva008D29A0@@3PAVRva008D29A0@@A");
#define Rva008AF330Head __identifier("?g_rva008D29A0@@3PAVRva008D29A0@@A")
template <class T, class V> __forceinline T *pooled(T *&head, V value) {
    T *v = head;
    if (v) {
        head = v->m_next;
        g_rva01337810GcRoots->addPooled(v);
        v->m_value = value;
        return v;
    }
    return new T(value);
}
struct BfmeStringData3AF0 {
    unsigned short m_refCount, m_length, m_capacity, m_unknown06;
};
struct BfmeStringPool3AF0 {
    void *m_unknown00;
    void(__cdecl *free)(void *);
};
class EAStringC {
  public:
    class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
extern "C" BfmeStringPool3AF0 *__identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A");
#define g_bfmeStringPool1284 __identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A")
class BfmeStrVKI {
  public:
    BfmeStringData3AF0 *m_data;
    __forceinline BfmeStrVKI() : m_data((BfmeStringData3AF0 *)&g_rva012D5298Empty) { ++m_data->m_refCount; }
    __forceinline ~BfmeStrVKI() {
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0)
            g_bfmeStringPool1284->free(old);
    }
    __forceinline BfmeStrVKI &operator=(const BfmeStrVKI &other) {
        ++other.m_data->m_refCount;
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0)
            g_bfmeStringPool1284->free(old);
        m_data = other.m_data;
        return *this;
    }
};
class BfmeStrVKK {
  public:
    void bfmeTruncVKK(unsigned);
};
struct Rva008A9A70Str {
    BfmeStringData3AF0 *m_block;
};
class Rva008A9A70 {
  public:
    void set(const Rva008A9A70Str &);
};
class Rva008B2EA0Node {
  public:
    void append(void *);
};
class Rva008A9B00 {
  public:
    static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
    static void operator delete(void *, unsigned);
    Rva008A9B00();
    void *m_vtable;
    unsigned m_flags;
    BfmeStrVKI m_string;
    Rva008A9B00 *m_next;
};
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;
__forceinline Rva008A9B00 *pooledString() {
    Rva008A9B00 *v = (Rva008A9B00 *)g_rva01338478NodeHead;
    if (v) {
        g_rva01338478NodeHead = (Rva008C3B60Node *)v->m_next;
        g_rva01337810GcRoots->addPooled(v);
        if (v->m_string.m_data != (BfmeStringData3AF0 *)&g_rva012D5298Empty)
            ((BfmeStrVKK *)&v->m_string)->bfmeTruncVKK(0);
    } else
        v = new Rva008A9B00;
    return v;
}
struct Rva8BB1A0Bounds {
    float left, top, right, bottom;
};
class BfmeN1235 {
  public:
    void bfmeInitEmpty1235(Rva8BB1A0Bounds *);
};
class Rva008AD8F0 {
  public:
    void method(void *);
};
class Rva008A0F20Header {
  public:
    int isKind0F() const;
};
class Rva8CD130Value;
class Rva008AD750StringBinding {
  public:
    void refresh(Rva8CD130Value *);
};
struct BfmeM1208 {
    float m[6];
};
void bfmeMul1208(const BfmeM1208 *, const BfmeM1208 *, BfmeM1208 *);
void bfmeNormalizeEVF(void *, BfmeStrVKI *);
void bfmeResetEVF(void *, BfmeStrVKI *);
class BfmeSlotState1289 {
  public:
    void rva008AC790();
};
struct R4Word {
    const char *name;
    int value;
};
const R4Word *Rva008ABF40(const char *, unsigned);
const R4Word *Rva008D48F0(const char *, unsigned);
struct Rva008B0EE0State {
    char gap00[0xc];
    char *field0c;
    char gap10[8];
    BfmeStrVKI field18, field1c;
    unsigned field20, field24, field28, field2c, field30, field34;
    int field38;
    char gap3c[8];
    float field44, field48;
    char gap4c[0x20];
    unsigned field6c, field70, field74;
};
struct Rva008B0EE0Owner {
    void *vtable;
    unsigned flags;
    unsigned field08;
    BfmeStrVKI field0c;
    BfmeM1208 field10;
    float field28;
    char gap2c[0x1c];
    float *field48;
    Rva008B0EE0Owner *field4c;
    Rva008B0EE0State *field50;
    __forceinline bool active() const { return !((unsigned char)(~(flags >> 15)) & 1); }
    __forceinline void refresh() { ((Rva008AD8F0 *)this)->method(field4c); }
};
extern Rva008A9A70Str g_013385D8, g_01338678, g_01338524, g_Va01338604;
class AptValue;
class BfmeA1029;
extern AptValue *g_bfmeFallbackDB;
extern BfmeA1029 *g_Va013379EC, *g_Va013379C4, *g_Va013379C8, *g_Va013379F8, *g_Va013379B8,
    *g_Va013379B0;
extern "C" BfmeM1208 g_bfmeD1206;
struct BfmePickWorld1284 {
    char gap[0x1274];
    int field1274, field1278;
};
extern BfmePickWorld1284 *g_bfmeHolderBU;
void *Rva00897640(unsigned);
class Rva00897670HeaderedDelete {
  public:
    static void operator delete(void *, unsigned);
};
class Rva00899FC0 : public Rva00897670HeaderedDelete {
  public:
    // Retail 0x00897640; Rva008B4DA0CandidateLookup.cpp emits the matched copy.
    static void *operator new(unsigned n);
    __declspec(noinline) Rva00899FC0(int callback);
    void *vtable;
    unsigned flags;
    char gap08[0x18];
    int callback;
};
class Rva008ACAC0Releaseable {
  public:
    virtual void slot00();
    unsigned flags;
};
// Each native method object is created on first use and kept in its own global.
static __forceinline Rva00899560Value *nativeFunction(Rva008ACAC0Releaseable *&slot,
                                                      int callback) {
    if (!slot) {
        slot = (Rva008ACAC0Releaseable *)new Rva00899FC0(callback);
        slot->flags = (slot->flags & 0xffffc07f) | 0x40;
        slot->slot00();
    }
    return (Rva00899560Value *)slot;
}
// The native function constructor stores each callback address at +0x20.
class BfmeStateGW;
class BfmeThingCBC;
class BfmeThingCBD;
class BfmeThingGW;
class Rva00899F00Base;
class Rva008AED50Obj;
struct Owner008AE7C0;
struct Owner008AF0B0;
struct Owner008B09A0;
struct Rva008AEA80Value;
struct Value008AEAC0;
struct Value008B02A0;

extern Rva008ACAC0Releaseable *g_01338300;
int rva008AE490(void *, int);
extern Rva008ACAC0Releaseable *g_0133830C;
AptValue *aptInvokeThree(void *, int);
extern Rva008ACAC0Releaseable *g_013382FC;
AptValue *aptHelperSetFlag008AE470(void *, int);
extern Rva008ACAC0Releaseable *g_013382F8;
AptValue *aptHelperClearFlag008AE450(void *, int);
extern Rva008ACAC0Releaseable *g_01338304;
// refresh uses a class key for Rva8CD130Value. The callback provider uses struct.
extern "C" Rva8CD130Value *__identifier("?rva008AE600@@YAPAURva8CD130Value@@PAX@Z")(void *);
extern Rva008ACAC0Releaseable *g_01338338;
AptValue *rva008AF210ParseNameCallback(void *, int);
extern Rva008ACAC0Releaseable *g_01338340;
BfmeStateGW *bfmeShow(BfmeThingGW *);
extern Rva008ACAC0Releaseable *g_01338348;
int bfmeGoCBD(BfmeThingCBD *);
extern Rva008ACAC0Releaseable *g_01338310;
AptValue *aptConsumeResolved008ACEA0(void *);
extern Rva008ACAC0Releaseable *g_0133833C;
BfmeStateGW *bfmeHide(BfmeThingGW *);
extern Rva008ACAC0Releaseable *g_01338350;
Rva008A4C00Value *rva008AF4C0(void *);
extern Rva008ACAC0Releaseable *g_0133834C;
Rva008A4C00Value *rva008AF330(void *);
extern Rva008ACAC0Releaseable *g_01338344;
int bfmeGoCBC(BfmeThingCBC *);
extern Rva008ACAC0Releaseable *g_01338318;
AptValue *aptCreateChannels008AE7C0(Owner008AE7C0 *, int);
extern Rva008ACAC0Releaseable *g_0133831C;
AptValue *aptPooledIndex(Rva008AEA80Value *, int);
extern Rva008ACAC0Releaseable *g_01338334;
AptValue *aptCreateNode008AF0B0(Owner008AF0B0 *, int);
extern Rva008ACAC0Releaseable *g_01338328;
Rva00899F00Base *aptRelativeRect008B02A0(Value008B02A0 *, int);
extern Rva008ACAC0Releaseable *g_01338330;
AptValue *Rva008AEEC0(BfmeN1235 *, int);
extern Rva008ACAC0Releaseable *g_01338314;
AptValue *aptConsumeResolved008ACF00(void *);
extern Rva008ACAC0Releaseable *g_01338320;
AptValue *aptSwapKeys008AEAC0(Value008AEAC0 *, int);
extern Rva008ACAC0Releaseable *g_01338308;
AptValue *rva008ACDC0(void *);
extern Rva008ACAC0Releaseable *g_01338324;
AptValue *aptSetNextKey008AECC0(Value008AEAC0 *, int);
extern Rva008ACAC0Releaseable *g_01338358;
void *aptCopyRecord008B0B00(Owner008B09A0 *, int);
extern Rva008ACAC0Releaseable *g_0133835C;
void *aptCopyRecord008B0CF0(Owner008B09A0 *, int);
extern Rva008ACAC0Releaseable *g_01338354;
void *aptApplyRecord008B09A0(Owner008B09A0 *, int);
extern Rva008ACAC0Releaseable *g_0133832C;
void *Rva008AED50Ctor(Rva008AED50Obj *, int);
Rva00899560Value *rva008B0EE0(Rva008B0EE0Owner *owner, const BfmeStrVKI &key) {
    unsigned flags = owner->flags;
    int kind = flags & 0x3f;
    bool isText = kind == 15 && !((unsigned char)(~(flags >> 15)) & 1);
    float number;
    Rva00899560Value *result;
    const R4Word *word;
    if (isText &&
        (word = Rva008ABF40((const char *)key.m_data + 8, key.m_data->m_length))) {
        Rva008B0EE0State *state = owner->field50;
        switch (word->value) {
        case 1: {
            Rva008A9B00 *v = pooledString();
            switch (state->field38) {
            case 0:
                ((Rva008A9A70 *)v)->set(g_013385D8);
                break;
            case 1:
                ((Rva008A9A70 *)v)->set(g_01338678);
                break;
            case 2:
                ((Rva008A9A70 *)v)->set(g_01338524);
                break;
            case 3:
                ((Rva008A9A70 *)v)->set(g_Va01338604);
                break;
            default:
                ((Rva008A9A70 *)v)->set(g_Va01338604);
                break;
            }
            return (Rva00899560Value *)v;
        }
        case 2:
            return pooled((Rva008995E0Value *&)g_rva008D2A80, ((state->field74 >> 2) & 1) != 0);
        case 3:
            return pooled(Rva013387D0, (int)(state->field30 & 0xffffff));
        case 4:
            return pooled((Rva008995E0Value *&)g_rva008D2A80, ((state->field74 >> 1) & 1) != 0);
        case 5:
            return pooled(Rva013387D0, (int)(state->field34 & 0xffffff));
        case 7:
            ((Rva008AD750StringBinding *)state)->refresh((Rva8CD130Value *)owner);
            return pooled(Rva013387D0, (int)state->field18.m_data->m_length);
        case 8:
            goto undefined;
        case 9:
            if (state->field6c & 4)
                owner->refresh();
            return pooled(Rva013387D0, (int)state->field28);
        case 10:
            return pooled((Rva008995E0Value *&)g_rva008D2A80, (*(unsigned *)(state->field0c + 0x2c) & 0xffffff) != 0);
        case 11:
            if (state->field6c & 4)
                owner->refresh();
            return pooled(Rva013387D0, (int)state->field2c);
        case 12: {
            ((Rva008AD750StringBinding *)state)->refresh((Rva8CD130Value *)owner);
            Rva008A9B00 *v = pooledString();
            v->m_string = state->field18;
            return (Rva00899560Value *)v;
        }
        case 13:
            return pooled(Rva013387D0, (int)(state->field24 & 0xffffff));
        case 14:
            if (state->field6c & 4)
                owner->refresh();
            return pooled(Rva008AF330Head, state->field48);
        case 15:
            if (state->field6c & 4)
                owner->refresh();
            return pooled(Rva008AF330Head, state->field44);
        case 16: {
            Rva008A9B00 *v = pooledString();
            ((Rva008B2EA0Node *)v)->append((void *)"dynamic");
            return (Rva00899560Value *)v;
        }
        case 17:
            if (state->field1c.m_data != (BfmeStringData3AF0 *)&g_rva012D5298Empty) {
                Rva008A9B00 *v = pooledString();
                v->m_string = state->field1c;
                return (Rva00899560Value *)v;
            }
            return (Rva00899560Value *)g_bfmeFallbackDB;
        case 18:
            return pooled((Rva008995E0Value *&)g_rva008D2A80, (*(unsigned *)(state->field0c + 0x30) & 0xffffff) != 0);
        case 19: {
            if (state->field6c & 4)
                owner->refresh();
            Rva8BB1A0Bounds b;
            ((BfmeN1235 *)owner)->bfmeInitEmpty1235(&b);
            float v = b.bottom - b.top;
            if (v < 0)
                v = 0;
            return pooled(Rva008AF330Head, v);
        }
        case 20: {
            if (state->field6c & 4)
                owner->refresh();
            Rva8BB1A0Bounds b;
            ((BfmeN1235 *)owner)->bfmeInitEmpty1235(&b);
            float v = b.right - b.left;
            if (v < 0)
                v = 0;
            return pooled(Rva008AF330Head, v);
        }
        case 21:
            return pooled((Rva008995E0Value *&)g_rva008D2A80, ((state->field74 >> 3) & 1) != 0);
        }
    }
    int type = flags & 0x3f;
    if (!(owner && type >= 12 && type <= 19 && !((unsigned char)(~(flags >> 15)) & 1)))
        return 0;
    word = Rva008D48F0((const char *)key.m_data + 8, key.m_data->m_length);
    if (!word)
        return 0;
    Rva008B0EE0State *state = owner->field50;
    switch (word->value) {
    case 1:
        if ((unsigned char)((Rva008A0F20Header *)owner)->isKind0F() && state->field38 != 3 &&
            state->field38 != 0 && (state->field6c & 4))
            owner->refresh();
        number = owner->field10.m[4];
        break;
    case 2:
        number = owner->field10.m[5];
        break;
    case 3:
        number = owner->field48 ? owner->field48[2] : owner->field10.m[0] * 100.0f;
        break;
    case 4:
        number = owner->field48 ? owner->field48[3] : owner->field10.m[3] * 100.0f;
        break;
    case 7:
        number = owner->field48 ? owner->field48[7] : owner->field28 * 100.0f;
        break;
    case 8:
        number = owner->field48 ? owner->field48[11] : 1.0f;
        break;
    case 5:
        number = (float)((int)state->field18.m_data + 1);
        break;
    case 24:
        return (Rva00899560Value *)g_Va013379EC;
    case 25:
        return (Rva00899560Value *)g_Va013379C4;
    case 26:
        return (Rva00899560Value *)g_Va013379C8;
    case 27:
        return (Rva00899560Value *)g_Va013379F8;
    case 28:
        return (Rva00899560Value *)g_Va013379B8;
    case 29:
        return (Rva00899560Value *)g_Va013379B0;
    case 12: {
        BfmeStrVKI text;
        bfmeNormalizeEVF(owner, &text);
        Rva008A9B00 *v = pooledString();
        v->m_string = text;
        result = (Rva00899560Value *)v;
        goto text12;
    }
    case 9: {
        Rva8BB1A0Bounds b;
        ((BfmeN1235 *)owner)->bfmeInitEmpty1235(&b);
        number = b.right - b.left;
        if (number < 0)
            number = 0;
        break;
    }
    case 10: {
        Rva8BB1A0Bounds b;
        ((BfmeN1235 *)owner)->bfmeInitEmpty1235(&b);
        number = b.bottom - b.top;
        if (number < 0)
            number = 0;
        break;
    }
    case 11:
        ((BfmeSlotState1289 *)owner)->rva008AC790();
        number = owner->field48[6];
        break;
    case 6:
        number = (float)*(int *)(state->field0c + 8);
        break;
    case 13:
        number = (float)*(int *)(state->field0c + 8);
        break;
    case 21: {
        BfmeM1208 m = g_bfmeD1206;
        for (Rva008B0EE0Owner *p = owner; p; p = p->field4c)
            bfmeMul1208(&m, &p->field10, &m);
        number = ((float)g_bfmeHolderBU->field1274 - m.m[4]) * m.m[0] -
                  ((float)g_bfmeHolderBU->field1278 - m.m[5]) * m.m[1];
        break;
    }
    case 22: {
        BfmeM1208 m = g_bfmeD1206;
        for (Rva008B0EE0Owner *p = owner; p; p = p->field4c)
            bfmeMul1208(&m, &p->field10, &m);
        number = ((float)g_bfmeHolderBU->field1274 - m.m[4]) * m.m[2] +
                  ((float)g_bfmeHolderBU->field1278 - m.m[5]) * m.m[3];
        break;
    }
    case 118:
        return nativeFunction(g_01338330, (int)&Rva008AEEC0);
    case 126:
        return nativeFunction(g_0133832C, (int)&Rva008AED50Ctor);
    case 106:
        return nativeFunction(g_01338338, (int)&rva008AF210ParseNameCallback);
    case 103:
        return nativeFunction(g_013382FC, (int)&aptHelperSetFlag008AE470);
    case 104:
        return nativeFunction(g_013382F8, (int)&aptHelperClearFlag008AE450);
    case 100:
        return nativeFunction(g_01338300, (int)&rva008AE490);
    case 107:
        return nativeFunction(g_01338340, (int)&bfmeShow);
    case 110:
        return nativeFunction(g_0133833C, (int)&bfmeHide);
    case 108:
        return nativeFunction(g_01338348, (int)&bfmeGoCBD);
    case 113:
        return nativeFunction(g_01338344, (int)&bfmeGoCBC);
    case 112:
        return nativeFunction(g_0133834C, (int)&rva008AF330);
    case 111:
        return nativeFunction(g_01338350, (int)&rva008AF4C0);
    case 101:
        return nativeFunction(g_0133830C, (int)&aptInvokeThree);
    case 109:
        return nativeFunction(g_01338310, (int)&aptConsumeResolved008ACEA0);
    case 105:
        return nativeFunction(g_01338304, (int)&__identifier("?rva008AE600@@YAPAURva8CD130Value@@PAX@Z"));
    case 121:
        return nativeFunction(g_01338308, (int)&rva008ACDC0);
    case 114:
        return nativeFunction(g_01338318, (int)&aptCreateChannels008AE7C0);
    case 119:
        return nativeFunction(g_01338314, (int)&aptConsumeResolved008ACF00);
    case 115:
        return nativeFunction(g_0133831C, (int)&aptPooledIndex);
    case 117:
        return nativeFunction(g_01338328, (int)&aptRelativeRect008B02A0);
    case 116:
        return nativeFunction(g_01338334, (int)&aptCreateNode008AF0B0);
    case 120:
        return nativeFunction(g_01338320, (int)&aptSwapKeys008AEAC0);
    case 122:
        return nativeFunction(g_01338324, (int)&aptSetNextKey008AECC0);
    case 14: {
        Rva008A9B00 *v = pooledString();
        v->m_string = owner->field0c;
        return (Rva00899560Value *)v;
    }
    case 16: {
        Rva008A9B00 *v = pooledString();
        BfmeStrVKI text;
        bfmeResetEVF(owner, &text);
        ((Rva008B2EA0Node *)v)->append((char *)text.m_data + 8);
        return (Rva00899560Value *)v;
    }
    case 124:
        return nativeFunction(g_0133835C, (int)&aptCopyRecord008B0CF0);
    case 123:
        return nativeFunction(g_01338358, (int)&aptCopyRecord008B0B00);
    case 125:
        return nativeFunction(g_01338354, (int)&aptApplyRecord008B09A0);
    default:
        return 0;
    }
    return pooled(Rva008AF330Head, number);
text12:
    return result;
undefined:
    return (Rva00899560Value *)g_bfmeFallbackDB;
}


class Rva008C3E50 {
  public:
    virtual Rva00899560Value *lookup(Rva008B0EE0Owner *owner, const BfmeStrVKI &key);
};

// RVA 008C3E50: virtual member lookup; forwards both arguments to the function above.
Rva00899560Value *Rva008C3E50::lookup(Rva008B0EE0Owner *owner, const BfmeStrVKI &key) {
    return rva008B0EE0(owner, key);
}
