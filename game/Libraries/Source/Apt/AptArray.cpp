// cl: /O2 /DNDEBUG /MD

#define _CRTIMP
#include <cstring>
#include "AptArray.h"

class AptValue { public:
 virtual void retain(); virtual void release(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual unsigned char slot14();
 int toInteger() const;
 union {unsigned flags; struct {unsigned kindBits:6; unsigned otherBits:26;};};
 unsigned kind() const { return kindBits; }
 bool invalid() const {return ((unsigned char)~(flags>>15)&1)!=0;}

 bool permanent() const { return ((flags >> 30) & 1) != 0; }
 bool isUndefined() const { return ((unsigned char)~(flags >> 15) & 1) != 0; }
 bool isArray() const { return (flags & 0x3f) == 0x16 && !isUndefined(); }
 AptArray *c_array() { return (AptArray *)this; }
};

class Value008B96A0 {
public:
    virtual void retain();
    virtual void release();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual unsigned char slot14();
    unsigned flags;
    unsigned char isType(unsigned char t) const { unsigned f=flags; return (f & 0x3f)==t && !((unsigned char)(~(f>>15)) & 1); }
};

class AptInteger { public: static AptInteger *Create(int); };

struct Rva008AE770Stack
{
	int m_count;
	int m_rva0133874C;
	AptValue** m_rva01338750;
};

extern Rva008AE770Stack Rva008AE770TheStack;

extern void *(*Rva008C5D70Alloc)(unsigned int bytes);
extern void (*g_bfmeFreeDWF)(void *block);

class BfmeE1242;

class BfmeN1242
{
public:
	void bfmeReserve1242(int n);
	void bfmePut1242(int i, BfmeE1242 *e);
	void rva008B8E10(int i, BfmeE1242 *e);

	unsigned m_bfme00;
	unsigned m_bfme04;
	char m_bfmePad08[0x20 - 0x08];
	unsigned *m_elements;
	int m_bfme24;
	int m_length;

    __forceinline void append(Value008B96A0 *v) {
        int index=m_length;
        if (index>=0) {
            int next=index+1;
            bfmeReserve1242(next);
            Value008B96A0 *old=(Value008B96A0 *)(m_elements[index]&~1u);
            v->retain();
            if (old) old->release();
            unsigned tagged=(unsigned)v;
            if (v->slot14()==1) tagged|=1;
            m_elements[index]=tagged;
            int count=m_length;
            if (next>count) count=next;
            m_length=count;
        }
    }

    __forceinline void set(int index,AptValue *item) {
    if(index>=0) {
     bfmeReserve1242(index+1);
     AptValue *old=(AptValue *)(m_elements[index]&~1);
     item->retain();
     if(old) old->release();
     unsigned tagged=(unsigned)item;
     if(item->slot14()==1) tagged|=1;
     m_elements[index]=tagged;
     m_length=index+1>m_length?index+1:m_length;
    }
 }
};

void BfmeN1242::bfmeReserve1242(int n)
{
	int cap = m_bfme24;
	int bits = 0;
	if (cap >= n)
		return;

	int t = n - 1;
	if (t)
	{
		do
		{
			t >>= 1;
			++bits;
		} while (t);
	}

	int grow = 1 << bits;
	if (grow < 8)
		grow = 8;

	unsigned int bytes = (unsigned int)grow * 4;
	void *block = Rva008C5D70Alloc(bytes);
	memset(block, 0, bytes);

	if (m_elements)
	{
		memcpy(block, m_elements, (unsigned int)m_bfme24 * 4);
		g_bfmeFreeDWF(m_elements);
		m_elements = 0;
	}

	m_bfme24 = grow;
	m_elements = (unsigned *)block;
}

struct BfmeStringData1284
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned int m_capacity;
	char m_text[1];
};

extern "C" char *__cdecl strcpy(char *destination, const char *source);
#pragma intrinsic(strcpy)

// The Apt allocation table at 0x01337A30 is a POINTER to a {allocate, free}
// pair, not the pair itself; only the free slot (+4) is ever called here.
struct BfmeStringPool3AF0
{
	void *(__cdecl *allocate)(unsigned int bytes);
	void (__cdecl *free)(void *storage);
};

// The shared empty EA string block at 0x012D5298 is defined once, as
// EAStringC::StringDataC, in game/GameEngine/Source/Common/Data/Rva012D5298.cpp;
// this TU keeps its own local view of the block and casts at each use.
class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeStrVKI
{
public:
	BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
	~BfmeStrVKI()
	{
		BfmeStringData1284 *data = m_data;
		if (--data->m_refCount == 0)
			g_rva01337A30AllocPair->free(data);
	}
	void bfmeSetVKI(const char *text);

	BfmeStringData1284 *m_data;
};

class BfmeStrVKJ
{
public:
	BfmeStrVKJ *bfmeAssignVKJ(const BfmeStrVKJ &text);
};

struct BfmeStringData3AF0 {
    unsigned short m_refCount, m_length, m_capacity, m_flags;
};

static inline BfmeStringData3AF0 *sharedEmptyString012D5298()
{
	return (BfmeStringData3AF0 *)&g_rva012D5298Empty;
}

class Rva8CD130String {
public:
	Rva8CD130String &rva0089EA60Append(const char *text);
    Rva8CD130String() {
        m_data = sharedEmptyString012D5298();
        ++m_data->m_refCount;
    }
    ~Rva8CD130String() {
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0)
            g_rva01337A30AllocPair->free(old);
    }
    BfmeStringData3AF0 *m_data;
};

class Rva8CD130Value
{
public:
	void getName(Rva8CD130String *name);
};

class BfmeString1284
{
public:
	BfmeString1284()
	{
		m_data = (BfmeStringData1284 *)&g_rva012D5298Empty;
		++((BfmeStringData1284 *)&g_rva012D5298Empty)->m_refCount;
	}

	~BfmeString1284()
	{
		release(m_data);
	}

	static void release(BfmeStringData1284 *data)
	{
		if (--data->m_refCount == 0)
			g_rva01337A30AllocPair->free(data);
	}

	// The three string classes are existing views of the same one-pointer EA
	// string; the casts keep the ledgered names of their methods.
	BfmeString1284 &operator=(const BfmeStrVKI &text)
	{
		++text.m_data->m_refCount;
		release(m_data);
		m_data = text.m_data;
		return *this;
	}
	void append(const BfmeString1284 &text)
	{
		reinterpret_cast<BfmeStrVKJ *>(this)->bfmeAssignVKJ(
			reinterpret_cast<const BfmeStrVKJ &>(text));
	}
	void append(int text)
	{
		reinterpret_cast<Rva8CD130String *>(this)->rva0089EA60Append(
			reinterpret_cast<const char *>(text));
	}

	BfmeStringData1284 *m_data;
};

class BfmeStringWriter1284
{
public:
	void bfmeBuildString1284(BfmeString1284 *result, int value);
	void bfmeWriteString1284(char *destination, int value);

private:
	// The low bit of a stored element is a tag.
	static Rva8CD130Value *untag(unsigned int bits)
	{
		return reinterpret_cast<Rva8CD130Value *>(bits & ~1U);
	}
	unsigned int getElement(int index) const { return m_elements[index]; }

	char m_pad0[0x20];
	unsigned int *m_elements;
	char m_pad24[4];
	int m_size;
};

// 0x008B8E70: joins the names of the elements.  The separator arrives as an
// int in the pinned signature; it is the text pointer the append takes.
void BfmeStringWriter1284::bfmeBuildString1284(BfmeString1284 *result, int value)
{
	*result = BfmeStrVKI("");
	for (int index = 0; index < m_size; ++index)
	{
		Rva8CD130Value *entry = untag(getElement(index));
		if (entry)
		{
			BfmeString1284 element;
			Rva8CD130Value *named = entry;
			named->getName(reinterpret_cast<Rva8CD130String *>(&element));
			result->append(element);
		}
		if (index < m_size - 1)
			result->append(value);
	}
}

void BfmeStringWriter1284::bfmeWriteString1284(char *destination, int value)
{
	BfmeString1284 result;
	bfmeBuildString1284(&result, value);
	strcpy(destination, result.m_data->m_text);
}

// Retail 008B91F0. Existing bfmeHandler1233 comparator callback identity.
// 008B90F0 returns strcmp-style EAX: -1/0/+1 from tagged value arguments.
// The two calls at 0x8B923E and 0x8B9257 reach BfmeTab1024::bfmeFind1024 at
// 0x0089CEF0 (matched in BfmeStringMap0089CA10.cpp).  It is only declared here,
// so this object emits no second body for it.
class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};
extern "C" int __cdecl atoi(const char *);
extern "C" int __cdecl compareValues008B90F0(unsigned *, unsigned *);
struct BfmeBuf1233 { unsigned short refs, length; };
struct BfmeStr1233 { BfmeBuf1233 *block; };
extern BfmeStr1233 g_bfmeStr1233;
class AptValue;
extern AptValue *g_bfmeFallbackDB;
struct Value008B91F0 {
    void *vptr;
    unsigned flags;
    char field08[0x18];
    unsigned *field20;
    unsigned field24;
    int field28;
    unsigned char isType(unsigned char t) const { unsigned f = flags; return (f & 0x3f) == t && !((unsigned char)(~(f >> 15)) & 1); }
    unsigned char undefined() const { return (unsigned char)(~(flags >> 15)) & 1; }
    __forceinline unsigned get(int index) {
        if (index >= 0 && index < field28) {
            unsigned v = field20[index] & ~1u;
            if (v) return v;
        }
        return (unsigned)g_bfmeFallbackDB;
    }
};

extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298

extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)

extern "C" int __cdecl compareValues008B90F0(unsigned *left, unsigned *right) {
    unsigned leftTagged = *left;
    unsigned rightTagged = *right;
    Rva8CD130Value *leftValue = (Rva8CD130Value *)(leftTagged & ~1u);
    Rva8CD130Value *rightValue = (Rva8CD130Value *)(rightTagged & ~1u);
    Rva8CD130String leftName;
    Rva8CD130String rightName;
    leftValue->getName(&leftName);
    rightValue->getName(&rightName);
    return strcmp((const char *)leftName.m_data + 8,
                  (const char *)rightName.m_data + 8);
}

extern "C" int bfmeHandler1233(unsigned *a, unsigned *b) {
    Value008B91F0 *left = (Value008B91F0 *)(*a & ~1u);
    Value008B91F0 *right = (Value008B91F0 *)(*b & ~1u);
    if ((left->flags & 0x3f) == 0x1b && !left->undefined() &&
        right->isType(0x1b)) {
        b = (unsigned *)((BfmeTab1024 *)&left->field08)->bfmeFind1024((int)&g_bfmeStr1233);
        if (!b) return 0;
        a = (unsigned *)((BfmeTab1024 *)&right->field08)->bfmeFind1024((int)&g_bfmeStr1233);
        if (!a) return 0;
        return compareValues008B90F0((unsigned *)&b, (unsigned *)&a);
    }
    if ((left->flags & 0x3f) == 0x16 && !left->undefined() &&
        right->isType(0x16)) {
        b = (unsigned *)left->get(atoi((char *)g_bfmeStr1233.block + 8));
        a = (unsigned *)right->get(atoi((char *)g_bfmeStr1233.block + 8));
        return compareValues008B90F0((unsigned *)&b, (unsigned *)&a);
    }
    return 0;
}

// RVA 008B8E10, 53 bytes, thiscall ret 8: grow storage to index+1, store
// the element through bfmePut1242, then raise the +28 count to index+1.
// Caller: Rva008CE1E0StoreMember (integer-keyed store on a kind-22 value).
// The count update is a conditional expression, not an if on a local:
// the local-plus-if spelling swaps this/index+1 between ESI and EDI.

void BfmeN1242::rva008B8E10(int i, BfmeE1242 *e)
{
	if (i >= 0)
	{
		int n = i + 1;
		bfmeReserve1242(n);
		bfmePut1242(i, e);
		m_length = n > m_length ? n : m_length;
	}
}

// Retail 008B96A0..008B9770, independent prologue after INT3 at 008B969F.
// Appends stack arguments to a type-22 array and returns the resulting length.

// 0x01338748: the Apt stack depth global, defined in Rva00C6DCC0StaticInit.cpp.

// 0x013379BC is the fallback value database pointer, defined as AptValue *
// by AptActionInterpreter.cpp (?g_bfmeFallbackDB@@3PAVAptValue@@A).
void *appendStackArray008B96A0(BfmeN1242 *source,int count) {
    if (((Value008B96A0 *)source)->isType(0x16)) {
        for (int i=0;i<count;++i) {
            Value008B96A0 *value=(Value008B96A0 *)Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-i-1];
            source->append(value);
        }
        return AptInteger::Create(source->m_length);
    }
    return g_bfmeFallbackDB;
}

// AptArray::sMethod_shift (0x008B9080): the script method that takes the first
// element off an array and moves the others down one place. An array without
// elements, or a value that is no array, gives the undefined value.
//
// The name and the shape come from the matched BFME 2 function of the same name
// (AptArrayConstructor.cpp); the member layout is the one that the matched pop
// at 0x008B9020 uses.
#include <string.h>

AptValue *AptArray::sMethod_shift(AptValue *pThis, int nParams)
{
	AptValue *result = g_bfmeFallbackDB;
	if (pThis->isArray())
	{
		AptArray *array = pThis->c_array();
		if (array->mnLength > 0)
		{
			result = array->get(0);
			--array->mnLength;
			if (array->mnLength)
				memmove(&array->mpValues[0], &array->mpValues[1], sizeof(AptValue *) * array->mnLength);
			array->mpValues[array->mnLength] = 0;
		}
	}
	return result;
}

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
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

// RVA 008BA0B0: array property dispatch, callbacks, numeric indexing and table fallback.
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
const R4Word *Rva008B8AD0(const char *, unsigned);
// Drop the unused prototype here to retain the original numbered EH anchors.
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
class Rva008B8B80Releasable {
public:
    virtual void slot00();
    virtual void slot04();
    unsigned flags;
};
struct StringBuffer008BA0B0 { unsigned short field00, field02; char field04[4]; };
struct String008BA0B0 { StringBuffer008BA0B0 *field00; };

class ArrayProperties008BA0B0 {
public:
    char field00[0x20];
    unsigned *field20;
    int field24, field28;
    void *lookup(ArrayProperties008BA0B0 *, String008BA0B0 *);
};
extern "C" long __cdecl strtol(const char *, char **, int);
// Retail 0x013379BC: use the existing data owner; retain the local pointee view.
// The native function constructor stores each callback address at +0x20.
class BfmeN1233;
class BfmeN1234;
class BfmeN1242;
class Value008B94F0;
class Value008B9CC0;
struct Rva008B9020Owner;
struct Rva008B9930Value;

extern Rva008B8B80Releasable *g_rva008B8B80_0;
void *aptArrayConcat(Value008B9CC0 *, int);
extern Rva008B8B80Releasable *g_rva008B8B80_1;
void *joinArray008B94F0(Value008B94F0 *, int);
extern Rva008B8B80Releasable *g_rva008B8B80_2;
void *rva008B9020PopCache(Rva008B9020Owner *);
extern Rva008B8B80Releasable *g_rva008B8B80_3;
void *appendStackArray008B96A0(BfmeN1242 *, int);
extern Rva008B8B80Releasable *g_rva008B8B80_4;
extern Rva008B8B80Releasable *g_rva008B8B80_5;
void *bfmeInsert1242(BfmeN1242 *, int);
extern Rva008B8B80Releasable *g_rva008B8B80_6;
void *bfmeReverse1234(BfmeN1234 *);
extern Rva008B8B80Releasable *g_rva008B8B80_7;
AptValue *rva008B9930(Rva008B9930Value *, int);
extern Rva008B8B80Releasable *g_rva008B8B80_8;
AptValue *splice008B9A40(AptValue *, int);
extern Rva008B8B80Releasable *g_rva008B8B80_9;
AptValue *slice008B9F30(AptValue *, int);
extern Rva008B8B80Releasable *g_rva008B8B80_10;
void *bfmeVisit1233(BfmeN1233 *, int);
void *ArrayProperties008BA0B0::lookup(ArrayProperties008BA0B0 *owner, String008BA0B0 *key) {
    if (owner) {
        const R4Word *word = Rva008B8AD0((char *)key->field00 + 8, key->field00->field02);
        if (word) {
            switch (word->id) {
            case 1: return pooledInteger(field28);
            case 2:
                if (!g_rva008B8B80_0) {
                    g_rva008B8B80_0 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&aptArrayConcat);
                    g_rva008B8B80_0->flags = (g_rva008B8B80_0->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_0->slot00();
                }
                return g_rva008B8B80_0;
            case 3:
                if (!g_rva008B8B80_1) {
                    g_rva008B8B80_1 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&joinArray008B94F0);
                    g_rva008B8B80_1->flags = (g_rva008B8B80_1->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_1->slot00();
                }
                return g_rva008B8B80_1;
            case 13:
                if (!g_rva008B8B80_1) {
                    g_rva008B8B80_1 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&joinArray008B94F0);
                    g_rva008B8B80_1->flags = (g_rva008B8B80_1->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_1->slot00();
                }
                return g_rva008B8B80_1;
            case 4:
                if (!g_rva008B8B80_2) {
                    g_rva008B8B80_2 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&rva008B9020PopCache);
                    g_rva008B8B80_2->flags = (g_rva008B8B80_2->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_2->slot00();
                }
                return g_rva008B8B80_2;
            case 5:
                if (!g_rva008B8B80_3) {
                    g_rva008B8B80_3 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&appendStackArray008B96A0);
                    g_rva008B8B80_3->flags = (g_rva008B8B80_3->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_3->slot00();
                }
                return g_rva008B8B80_3;
            case 6:
                if (!g_rva008B8B80_4) {
                    g_rva008B8B80_4 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&AptArray::sMethod_shift);
                    g_rva008B8B80_4->flags = (g_rva008B8B80_4->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_4->slot00();
                }
                return g_rva008B8B80_4;
            case 7:
                if (!g_rva008B8B80_5) {
                    g_rva008B8B80_5 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&bfmeInsert1242);
                    g_rva008B8B80_5->flags = (g_rva008B8B80_5->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_5->slot00();
                }
                return g_rva008B8B80_5;
            case 8:
                if (!g_rva008B8B80_6) {
                    g_rva008B8B80_6 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&bfmeReverse1234);
                    g_rva008B8B80_6->flags = (g_rva008B8B80_6->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_6->slot00();
                }
                return g_rva008B8B80_6;
            case 9:
                if (!g_rva008B8B80_7) {
                    g_rva008B8B80_7 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&rva008B9930);
                    g_rva008B8B80_7->flags = (g_rva008B8B80_7->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_7->slot00();
                }
                return g_rva008B8B80_7;
            case 10:
                if (!g_rva008B8B80_8) {
                    g_rva008B8B80_8 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&splice008B9A40);
                    g_rva008B8B80_8->flags = (g_rva008B8B80_8->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_8->slot00();
                }
                return g_rva008B8B80_8;
            case 11:
                if (!g_rva008B8B80_9) {
                    g_rva008B8B80_9 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&slice008B9F30);
                    g_rva008B8B80_9->flags = (g_rva008B8B80_9->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_9->slot00();
                }
                return g_rva008B8B80_9;
            case 12:
                if (!g_rva008B8B80_10) {
                    g_rva008B8B80_10 = (Rva008B8B80Releasable *)new Rva00899FC0((int)&bfmeVisit1233);
                    g_rva008B8B80_10->flags = (g_rva008B8B80_10->flags & 0xffffc07f) | 0x40;
                    g_rva008B8B80_10->slot00();
                }
                return g_rva008B8B80_10;
            }
        }
    }
    char *end = 0;
    int index = strtol((char *)key->field00 + 8, &end, 10);
    int length = key->field00->field02;
    if (length > 0 && end == (char *)key->field00 + length + 8) {
        if (index >= 0 && index < owner->field28) {
            void *value = (void *)(owner->field20[index] & ~1u);
            if (value) return value;
        }
        return reinterpret_cast<void *>(g_bfmeFallbackDB);
    }
    return (void *)((BfmeTab1024 *)(field00 + 8))->bfmeFind1024((int)key);
}

// Retail 008B9850: arraySortScriptFunction literal; two tagged arguments.
// AptValue +04 flags and virtual slots 00/04 witnessed by this body.

class Rva008CF740Value;
// The run call reaches retail 0x008CF740, whose ledger row is the matched gen
// dump ?d_008cf740@@YAXXZ (game/gen_asm/d_008cb600.asm), as tools/callees.py
// 0x8b9850 213 prints.  Nothing defines the pinned
// ?run@Rva008CF740@@QAEXPAVRva008CF740Value@@0H@Z, so the call names the dump
// through a raw pointer bridge that keeps the thiscall shape.
void d_008cf740();
class Rva008CF740 {};
class BfmeR1226 { public: void bfmeLine1226(char *); };
// 0x01338748: the Apt stack depth global, defined in Rva00C6DCC0StaticInit.cpp.
// Its address is also what this body passes as the interpreter receiver.

static Rva008CF740Value *Rva01338450SortFunction;
static Rva008CF740Value *Rva01338454SortReceiver;
static void push(AptValue *v) {
    Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count++] = v;
    if (!v->permanent()) v->retain();
}
int arraySortScriptFunction008B9850(unsigned *a, unsigned *b) {
    if (!Rva01338450SortFunction) return 0;
    AptValue *left = (AptValue *)(*a & ~1u);
    AptValue *right = (AptValue *)(*b & ~1u);
    push(right);
    push(left);
    union
    {
        void (*raw)(void);
        void (Rva008CF740::*typed)(Rva008CF740Value *, Rva008CF740Value *, int);
    } run;
    run.raw = &d_008cf740;
    (((Rva008CF740 *)&Rva008AE770TheStack)->*run.typed)(Rva01338454SortReceiver, Rva01338450SortFunction, 2);
    ((BfmeR1226 *)&Rva008AE770TheStack)->bfmeLine1226("arraySortScriptFunction");
    int result = Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 1]->toInteger();
    AptValue *top = Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 1];
    if (!top->permanent()) top->release();
    --Rva008AE770TheStack.m_count;
    return result;
}

// Retail 008B9930: sort a tagged array value in place; with no arguments by
// value (comparator 008B90F0), else through the script function on top of the
// Apt stack, which this TU's comparator above reads from the two callbacks.
struct Rva008B9930Value {
    void *vptr;
    union { unsigned flags; struct { unsigned kindBits:6; unsigned remaining:26; }; };
    char field08[0x18];
    unsigned *field20;
    unsigned field24;
    unsigned field28;
    unsigned kind() const { return kindBits; }
    unsigned char invalid() const { return (unsigned char)~(flags >> 15) & 1; }
};
struct Rva008B9930Callback { char head[0x28]; Rva008CF740Value *receiver; };
typedef int (__cdecl *Rva008B9930Compare)(unsigned *, unsigned *);
extern "C" void __cdecl qsort(void *, unsigned, unsigned, Rva008B9930Compare);
AptValue *rva008B9930(Rva008B9930Value *value, int argc) {
    if(value->kind()==22 && !value->invalid()) {
        if(argc==0) {
            qsort(value->field20, (unsigned)value->field28, 4, compareValues008B90F0);
            return g_bfmeFallbackDB;
        }
        int count=Rva008AE770TheStack.m_count;
        Rva008B9930Callback *top=(Rva008B9930Callback*)Rva008AE770TheStack.m_rva01338750[count-1];
        unsigned n=value->field28;
        Rva01338450SortFunction=(Rva008CF740Value*)top;
        Rva01338454SortReceiver=top->receiver;
        qsort(value->field20, n, 4, arraySortScriptFunction008B9850);
    }
    return g_bfmeFallbackDB;
}

struct BfmeAlloc1233
{
	void *m_bfme00;
	void (__cdecl *m_bfme04)(BfmeBuf1233 *a);
};

class BfmeE1233
{
public:
	void bfmeName1233(BfmeStr1233 *a);
};

class BfmeN1233
{
public:
	unsigned m_bfme00;
	unsigned m_bfme04;
	char m_bfmePad08[0x20 - 0x08];
	void *m_bfme20;
	char m_bfmePad24[4];
	void *m_bfme28;
};

// The shared empty EA string block at 0x012D5298 is defined once, as
// EAStringC::StringDataC, in game/GameEngine/Source/Common/Data/Rva012D5298.cpp;
// this TU keeps its own local view of the block and casts at each use.

BfmeStr1233 g_bfmeStr1233 = { (BfmeBuf1233 *)&g_rva012D5298Empty };
// Retail 0x01337A30: use the existing data owner; retain the local pointee view.
extern struct BfmeStringPool3AF0 *g_rva01337A30AllocPair;

// 0x013379BC is the fallback value database pointer, defined as AptValue *
// by AptActionInterpreter.cpp (?g_bfmeFallbackDB@@3PAVAptValue@@A).

extern "C" void bfmeReport1233(void *a, void *b, int c, int (*d)(unsigned *, unsigned *));

void *bfmeVisit1233(BfmeN1233 *a, int n)
{
	BfmeE1233 *e;
	BfmeBuf1233 *buf;

	if ((a->m_bfme04 & 0x3f) == 0x16 && !((unsigned char)(~(a->m_bfme04 >> 15)) & 1) && n > 0) {
		Rva008AE770Stack& stk = Rva008AE770TheStack;
		BfmeE1233** args = (BfmeE1233 **)stk.m_rva01338750;
		e = args[stk.m_count - 1];
		e->bfmeName1233(&g_bfmeStr1233);
		bfmeReport1233(a->m_bfme20, a->m_bfme28, 4, bfmeHandler1233);
		buf = g_bfmeStr1233.block;
		--buf->refs;
		if (buf->refs == 0)
			reinterpret_cast<BfmeAlloc1233 *>(g_rva01337A30AllocPair)->m_bfme04(buf);
		++((BfmeBuf1233 *)&g_rva012D5298Empty)->refs;
		g_bfmeStr1233.block = (BfmeBuf1233 *)&g_rva012D5298Empty;
	}
	return g_bfmeFallbackDB;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeName1233@BfmeE1233@@QAEXPAUBfmeStr1233@@@Z=?getName@Rva8CD130Value@@QAEXPAVRva8CD130String@@@Z")
#pragma comment(linker, "/alternatename:_bfmeReport1233=?ji_009f7d80@@YAXXZ")

class BfmeN1234
{
public:
	unsigned m_bfme00;
	unsigned m_bfme04;
	char m_bfmePad08[0x20 - 0x08];
	void **m_bfme20;
	char m_bfmePad24[4];
	int m_bfme28;
};

void *bfmeReverse1234(BfmeN1234 *a)
{
	int i;
	void *t;

	if ((a->m_bfme04 & 0x3f) == 0x16 && !((unsigned char)(~(a->m_bfme04 >> 15)) & 1)) {
		for (i = 0; i < a->m_bfme28 / 2; ++i) {
			t = a->m_bfme20[i];
			a->m_bfme20[i] = a->m_bfme20[a->m_bfme28 - i - 1];
			a->m_bfme20[a->m_bfme28 - i - 1] = t;
		}
		return a;
	}
	return g_bfmeFallbackDB;
}

// Rva00C6DCC0StaticInit.cpp owns the 88-byte stack at VA 0x01338748;
// the argument array at VA 0x01338750 is its member at +8.

// Retail's memmove import thunk, with its ledger spelling.
void ji_009f6ec6();

void *bfmeInsert1242(BfmeN1242 *array, int k)
{
	int i;
	int n;
	BfmeE1242 *element;

	if ((array->m_bfme04 & 0x3f) == 0x16 && !((unsigned char)(~(array->m_bfme04 >> 15)) & 1)) {
		array->bfmeReserve1242(array->m_length + k);
		if (k) {
			((void *(__cdecl *)(void *, const void *, unsigned int))ji_009f6ec6)(
				array->m_elements + k, array->m_elements, array->m_length * 4);
			array->m_length += k;
			for (i = 0; i < k; ++i) {
				array->m_elements[i] = 0;
				element = (BfmeE1242 *)Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - i - 1];
				if (i >= 0) {
					array->bfmeReserve1242(i + 1);
					array->bfmePut1242(i, element);
					n = array->m_length;
					if (i + 1 > n)
						n = i + 1;
					array->m_length = n;
				}
			}
		}
		return AptInteger::Create(array->m_length);
	}
	return g_bfmeFallbackDB;
}

// 008B9CC0: concatenate a type-22 array and stack values, flattening array operands.
// Base size 20h and array fields 20h/24h/28h are witnessed by constructor and reserve.
class BfmeItemDX;
void bfmePush(BfmeItemDX *);
extern void *(*Rva008C5D70Alloc)(unsigned);
extern "C" void *bfmeVft1030C[];
class Rva00899F00Base {
public:
    Rva00899F00Base(unsigned, int);
    virtual ~Rva00899F00Base();
    unsigned flags;
    char field08[0x18];
};
class Value008B9CC0 {
public:
    virtual void retain();
    virtual void release();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual unsigned char slot14();
    unsigned flags;
    unsigned char isType(unsigned char t) const { unsigned f=flags; return (f & 0x3f)==t && !((unsigned char)(~(f>>15)) & 1); }
};

class Rva008B9C90HeaderedDeleting : public Rva00899F00Base {
public:
    unsigned *m_elements;
    int m_capacity, m_length;
    virtual ~Rva008B9C90HeaderedDeleting();
    Rva008B9C90HeaderedDeleting() : Rva00899F00Base(0x16,8) {
        m_capacity=0; m_elements=0; m_length=0;
    }
    static void *operator new(unsigned n) {
        void *raw=Rva008C5D70Alloc(n+8); void *p=(char *)raw+8;
        bfmePush((BfmeItemDX *)p);
        return p;
    }
    __forceinline void put(int index, Value008B9CC0 *element) {
        Value008B9CC0 *old=(Value008B9CC0 *)(m_elements[index]&~1u);
        element->retain();
        if (old) old->release();
        unsigned tagged=(unsigned)element;
        if (element->slot14()==1) tagged|=1;
        m_elements[index]=tagged;
    }
    __forceinline void set(int index, Value008B9CC0 *element) {
        if (index>=0) {
            int next=index+1;
            ((BfmeN1242 *)this)->bfmeReserve1242(next);
            put(index,element);
            m_length = next > m_length ? next : m_length;
        }
    }
};

void *aptArrayConcat(Value008B9CC0 *self,int count) {
    if (self->isType(0x16)) {
        Rva008B9C90HeaderedDeleting *source=(Rva008B9C90HeaderedDeleting *)self;
        Rva008B9C90HeaderedDeleting *out=new Rva008B9C90HeaderedDeleting;
        for (int i=0;i<source->m_length;++i)
            out->set(out->m_length,(Value008B9CC0 *)(source->m_elements[i]&~1u));
        for (int j=0;j<count;++j) {
            Value008B9CC0 *v=reinterpret_cast<Value008B9CC0 *>(
                Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-j-1]);
            if (v->isType(0x16)) {
                Rva008B9C90HeaderedDeleting *array=(Rva008B9C90HeaderedDeleting *)v;
                for (int k=0;k<array->m_length;++k)
                    out->set(out->m_length,(Value008B9CC0 *)(array->m_elements[k]&~1u));
            } else out->set(out->m_length,v);
        }
        return out;
    }
    return g_bfmeFallbackDB;
}

struct Rva00891B80Block
{
	unsigned short m_ref;
};

extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298

struct Rva00891B80Pool
{
	void *m_unused;
	void (__cdecl *free)(void *);
};

struct BfmeStringPool3AF0;

class BfmeUtf8String008A01F0
{
public:
	BfmeUtf8String008A01F0()
	{
		m_block = (Rva00891B80Block *)&g_rva012D5298Empty;
		++(*(Rva00891B80Block *)&g_rva012D5298Empty).m_ref;
	}

	~BfmeUtf8String008A01F0()
	{
		Rva00891B80Block *block = m_block;
		if (--block->m_ref == 0)
			(*(Rva00891B80Pool **)&g_rva01337A30AllocPair)->free(block);
	}

	BfmeUtf8String008A01F0 &map();

	Rva00891B80Block *m_block;
};

class BfmeStrVKK
{
public:
	void bfmeTruncVKK(unsigned n);
};

class Rva008A9B00
{
public:
	Rva008A9B00();
    static void operator delete(void *, unsigned);

	void *operator new(unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

	void *m_vptr;
	unsigned m_flags;
	Rva00891B80Block *m_block;
	Rva008A9B00 *m_next;
};

struct BfmeRegistryKind1
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline void addOrClear(Rva008A9B00 *obj)
	{
		int index = m_count;
		int *pcount = &m_count;
		int cap = m_capacity;
		if (index >= cap)
		{
			obj->clearRegistered();
			return;
		}

		m_entries[index] = obj;
		++*pcount;
	}
};

struct Rva00899560Pool;

// The Apt global node free list at 0x01338478, defined once by
// game/GameEngine/Source/Common/Data/Rva01338478.cpp.  This body keeps its own
// view of a node (Rva008A9B00) and reaches the next link through it.
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;
static __forceinline Rva008A9B00 *&rva01338478FreeHead() {
    return *(Rva008A9B00 **)&g_rva01338478NodeHead;
}

class Rva8CD130String;

class BfmeString1284;

class Value008B94F0 {
public:
    void *vptr;
    unsigned flags;
    unsigned char isType(unsigned char t) const { unsigned f=flags; return (f & 0x3f)==t && !((unsigned char)(~(f>>15)) & 1); }
};

void *joinArray008B94F0(Value008B94F0 *src, int count)
{
    if (src->isType(0x16)) {
        BfmeUtf8String008A01F0 output;
        BfmeUtf8String008A01F0 separator;
        if (count>0) {
            // Retail reads the stack pointer before the count here and in splice.
            Rva8CD130Value *arg=(*(Rva8CD130Value **volatile *)&Rva008AE770TheStack.m_rva01338750)[Rva008AE770TheStack.m_count-1]; arg->getName((Rva8CD130String *)&separator);
            ((BfmeStringWriter1284 *)src)->bfmeBuildString1284((BfmeString1284 *)&output,(int)((char *)separator.m_block+8));
        } else {
            ((BfmeStringWriter1284 *)src)->bfmeBuildString1284((BfmeString1284 *)&output,(int)",");
        }
        Rva008A9B00 *obj = rva01338478FreeHead();
        if (obj) {
            rva01338478FreeHead() = obj->m_next;
            ((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(obj);
            if (obj->m_block != (Rva00891B80Block *)&g_rva012D5298Empty)
                ((BfmeStrVKK *)&obj->m_block)->bfmeTruncVKK(0);
        } else {
            Rva008A9B00 *fresh = new Rva008A9B00();
            obj = fresh;
        }
        ++output.m_block->m_ref;
        Rva00891B80Block *old=obj->m_block;
        if (--old->m_ref==0) (*(Rva00891B80Pool **)&g_rva01337A30AllocPair)->free(old);
        obj->m_block=output.m_block;
        return obj;
    }
    return (*(void **)&g_bfmeFallbackDB);
}

// 0x008B9020: pop a tagged cache entry, falling back to the Apt null value.

struct Rva008B9020Owner
{
	unsigned char m_pad0[4];
	unsigned int m_flags;
	unsigned char m_pad1[0x20 - 8];
	void **m_arr;
	unsigned char m_pad2[4];
	int m_count;
};

void *rva008B9020PopCache(Rva008B9020Owner *obj)
{
	void *result = g_bfmeFallbackDB;
	unsigned int flags = obj->m_flags;
	if ((flags & 0x3f) == 0x16)
	{
		unsigned char bit = (unsigned char)(flags >> 15);
		bit = ~bit;
		if (bit & 1)
			return result;

		int count = obj->m_count;
		if (count <= 0)
			return result;

		int lastIndex = count - 1;
		if (lastIndex >= 0 && lastIndex < count)
		{
			void *elem = obj->m_arr[lastIndex];
			unsigned int masked = (unsigned int)elem & ~1u;
			if (masked == 0)
				masked = (unsigned int)result;
			result = (void *)masked;
		}

		obj->m_count = lastIndex;
		obj->m_arr[lastIndex] = 0;
	}
	return result;
}

// Retail 0x008B9A40: type-22 array native that deletes a range and inserts stack arguments.
// Registered as callback slot 8 by the array property dispatcher at 0x008BA0B0.

extern "C" void *memmove(void *,const void *,unsigned);
AptValue *splice008B9A40(AptValue *value,int argc)
{
 if(value->kind()==22 && !value->invalid()) {
  if(argc>0) {
  BfmeN1242 *array=(BfmeN1242 *)value;
  int i;
  int start=(*(AptValue **volatile *)&Rva008AE770TheStack.m_rva01338750)[Rva008AE770TheStack.m_count-1]->toInteger();
  if(start<0) start+=array->m_length;
  int count=array->m_length-start;
  if(argc>1) count=(*(AptValue **volatile *)&Rva008AE770TheStack.m_rva01338750)[Rva008AE770TheStack.m_count-2]->toInteger();
  if(count>array->m_length-start) count=array->m_length-start;
  if(start>=array->m_length) count=0;
  for(i=0;i<count;++i) {
   AptValue *old=(AptValue *)(array->m_elements[start+i]&~1);
   if(old) old->release();
  }
  memmove(array->m_elements+start,array->m_elements+start+count,(array->m_length-count-start)*4);
  for(i=0;i<count;++i) array->m_elements[i-count+array->m_length]=0;
  array->m_length-=count;
  if(argc>2) {
   int add=argc-2;
   array->bfmeReserve1242(array->m_length+add);
   memmove(array->m_elements+start+add,array->m_elements+start,(array->m_length-start)*4);
   array->m_length+=add;
   for(int k=0;k<add;++k) {
    array->m_elements[start+k]=0;
    AptValue *item=(*(AptValue **volatile *)&Rva008AE770TheStack.m_rva01338750)[Rva008AE770TheStack.m_count-3-k];
    array->set(start+k,item);
   }
  }
  return value;
  }
  return g_bfmeFallbackDB;
 }
 return g_bfmeFallbackDB;
}
