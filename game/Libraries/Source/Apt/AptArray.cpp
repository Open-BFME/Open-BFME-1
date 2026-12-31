// cl: /O2 /DNDEBUG /MD

#include <cstring>

extern void *(*Rva008C5D70Alloc)(unsigned int bytes);
extern void (*g_bfmeFreeDWF)(void *block);

class BfmeE1242;

class BfmeN1242
{
public:
	void bfmeReserve1242(int n);
	void bfmePut1242(int i, BfmeE1242 *e);
	void rva008B8E10(int i, BfmeE1242 *e);

	char m_bfmePad00[0x20];
	void **m_bfme20;
	int m_bfme24;
	int m_bfme28;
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

	if (m_bfme20)
	{
		memcpy(block, m_bfme20, (unsigned int)m_bfme24 * 4);
		g_bfmeFreeDWF(m_bfme20);
		m_bfme20 = 0;
	}

	m_bfme24 = grow;
	m_bfme20 = (void **)block;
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
		m_bfme28 = n > m_bfme28 ? n : m_bfme28;
	}
}
