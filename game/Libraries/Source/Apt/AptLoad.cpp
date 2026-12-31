// Open-BFME: retail 0x00895C50 -- Rva00893030Manager::invoke
//
// Pinned by targets/game/reverse/symbols.csv: "retail 0x00893030 calls the four-argument
// thiscall manager body at 0x00895C50" with mangled name
// ?invoke@Rva00893030Manager@@QAEXVRva00893030Ref@@PAX11@Z.  The sole caller
// is the matched ?Rva00893030@@YAXVRva00893030Ref@@PAX11@Z at 0x00893030
// (Rva00893030RefDispatch.cpp), which already declares
// `void invoke(Rva00893030Ref value, void *first, void *second, void *third);`
// on this same class -- that fixes the parameter order and types.
//
// Body shape (from dis_retail.py 0x00895C50 211):
//   - `first == 0`: just drop `value`'s referenced object (early return).
//   - `first != 0`: populate the object `value` refers to as a deferred-run
//     BfmeDropObjectA (m_kind = 3, matching the m_kind==3||4||5 special case
//     in BfmeDropObjectA::~BfmeDropObjectA(), BfmeDtorVBW.cpp, which reads
//     m_argument/m_object/m_buffer back out and runs
//     `((Rva008A25C0Object *)((char *)m_object + 8))->run(m_argument)`).
//     `second`'s dword at +0x14 is a self-relative cursor that gets
//     temporarily rebased to absolute with `first` as base (add before use,
//     subtract back after) around the pinned
//     ?apply@BfmeFixup2580@@QAEXPAXPAVBfmeFixupChunk2580@@0@Z call -- the
//     same add/use/subtract idiom BfmeFixup2580::apply itself uses on its
//     own m_rel field (AptAnimation.cpp), just applied here to a
//     different field of the same chunk.
//   - `value`'s destructor (its own drop-and-maybe-free of the referenced
//     BfmeDropObjectA) is written out at BOTH return points rather than
//     going through the shared noinline bfmeDropA() helper: retail's callee
//     list for this body has no third call, only the two direct calls to
//     ??1BfmeDropObjectA@@QAE@XZ (0x00895260) followed by the free through
//     the 0x01337830 pointer, so this TU gives Rva00893030Ref its own
//     inline-only destructor instead of routing through bfmeDropA.
//

class Rva008A25C0Object
{
public:
	void run(void *value);
};

struct BfmeString3AF0
{
	void *m_data;
};

extern void (*TheBfmeFree)(void *p, unsigned int bytes);

class BfmeDropObjectA
{
public:
	void operator delete(void *value, unsigned int bytes)
	{
		TheBfmeFree(value, bytes);
	}
	~BfmeDropObjectA();

	int m_refCount;				// +0x00
	BfmeString3AF0 m_string;		// +0x04
	int m_kind;						// +0x08
	void *m_argument;				// +0x0c
	Rva008A25C0Object *m_object;	// +0x10
	void *m_buffer;					// +0x14
};

extern "C" void (__cdecl *__identifier("?g_bfmeSlot09VB@@3P6AXXZA"))(void *value);
#define g_rva01337850 __identifier("?g_bfmeSlot09VB@@3P6AXXZA")

class Rva00893030Ref
{
public:
	Rva00893030Ref(void *value) : m_value(value) {}
	Rva00893030Ref(const Rva00893030Ref &other) : m_value(other.m_value) {}

	~Rva00893030Ref()
	{
		BfmeDropObjectA *obj = (BfmeDropObjectA *)m_value;

		if (obj && --obj->m_refCount == 0)
		{
			obj->~BfmeDropObjectA();
			TheBfmeFree(obj, sizeof(BfmeDropObjectA));
		}
	}

	void *m_value;
};

class BfmeFixupChunk2580;

class BfmeFixup2580
{
public:
	void apply(void *a, BfmeFixupChunk2580 *chunk, void *c);
};

// Address-derived: the dword `second` carries at +0x14, temporarily rebased
// to an absolute pointer with `first` as base around the apply() call.
struct Rva00895C50Cursor
{
	char m_pad[0x14];
	int m_cursor;	// +0x14
};

class BfmeStrVKI;
class RefHandle008958D0;
class Rva00893030Manager
{
public:
	RefHandle008958D0 rva00895950(BfmeStrVKI *name);
	struct BfmeResultEVB bfmeBuildEVB(BfmeStrVKI *name);
	void invoke(Rva00893030Ref value, void *first, void *second, void *third);
};

void Rva00893030Manager::invoke(Rva00893030Ref value, void *first, void *second, void *third)
{
	if (!first)
		return;

	BfmeDropObjectA *obj = (BfmeDropObjectA *)value.m_value;
	Rva00895C50Cursor *cursor = (Rva00895C50Cursor *)second;

	obj->m_kind = 3;

	if (cursor->m_cursor)
		cursor->m_cursor += (int)first;

	((BfmeFixup2580 *)((char *)cursor->m_cursor + 8))->apply(first, (BfmeFixupChunk2580 *)second, third);

	Rva008A25C0Object *rebased = (Rva008A25C0Object *)cursor->m_cursor;
	obj->m_argument = first;
	obj->m_object = rebased;
	obj->m_buffer = third;

	if (cursor->m_cursor)
		cursor->m_cursor -= (int)first;

	g_rva01337850(second);
}

// ?rva00896AF0@Rva00896AF0Tracker@@QAEXPAVRva8CD130String@@V2@@Z
// AptLinker::Load in the BFME 2 donor (Libraries/Source/Apt/AptLoad.cpp): finds
// the target clip, loads the named file, replaces an animation clip by a fresh
// one and records the link between the file and the clip. BFME 1 names neither
// the class nor the method, so both stay address-derived.
//
// The inline callee bodies marked noinline are copies of matched bodies. VC7.1
// must see them here: they keep no pointer to the locals passed to them, and
// that decides which of those locals live in registers.
class BfmeItemDX;
extern void __cdecl bfmePush(BfmeItemDX *item);

struct BfmeHdrVKI
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct BfmeStringPoolVKI
{
	void *m_unused;
	void (__cdecl *free)(void *);
};

extern "C" BfmeStringPoolVKI *__identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A");
#define g_bfmeStringPool1284 __identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A")
extern const char g_Rva0107301CEmptyString[];
extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)

class BfmeStrVKI
{
public:
	__forceinline BfmeStrVKI(const char *text)
	{
		bfmeSetVKI(text);
	}

	BfmeStrVKI(const BfmeStrVKI &other)
	{
		m_data = other.m_data;
		++m_data->m_refCount;
	}

	void __declspec(nothrow) bfmeSetVKI(const char *text);

	__forceinline ~BfmeStrVKI()
	{
		BfmeHdrVKI *data = m_data;
		if (--data->m_refCount == 0)
			g_bfmeStringPool1284->free(data);
	}

    __forceinline bool operator==(const BfmeStrVKI &other) const
    {
        BfmeHdrVKI *left = m_data;
        BfmeHdrVKI *right = other.m_data;
        int leftLength = left->m_length;
        int rightLength = right->m_length;
        bool equal;
        if (leftLength != rightLength) equal = false;
        else if (left == right) equal = true;
        else equal = memcmp((char *)left + 8, (char *)right + 8, leftLength) == 0;
        return equal;
    }
	__forceinline BfmeStrVKI &operator=(const BfmeStrVKI &other)
	{
		++other.m_data->m_refCount;
		BfmeHdrVKI *old = m_data;
		if (--old->m_refCount == 0) g_bfmeStringPool1284->free(old);
		m_data = other.m_data;
		return *this;
	}
	BfmeHdrVKI *m_data;
};

class Rva8CD130String : public BfmeStrVKI
{
public:
	Rva8CD130String(const Rva8CD130String &other) : BfmeStrVKI(other) {}
	__forceinline ~Rva8CD130String() {}
};

class Rva00899770
{
};

extern void (*TheBfmeFree)(void *, unsigned int);

class Rva00894D90Accessor { public: static unsigned int decrement(unsigned int *value); };
class Rva00894D80Accessor { public: static unsigned int increment(unsigned int *value); };
static __forceinline unsigned int decrementCount(void *count) { return --*(unsigned int *)count; }
static __forceinline unsigned int incrementCount(void *count) { return ++*(unsigned int *)count; }

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int bytes);
class Gen_00895670
{
public:
    Gen_00895670(class BfmeRefVGO object, void *extra);
    static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
    static void operator delete(void *value, unsigned int bytes) { TheBfmeFree(value, bytes); }
    unsigned m_zero;
    BfmeDropObjectA *m_obj;
    void *m_extra;
    char m_flag;
};
class BfmeRefVGO
{
public:
    BfmeRefVGO() : m_bfmeP(0) {}
    __forceinline BfmeRefVGO(BfmeDropObjectA *p) : m_bfmeP(p) { if (p) ++p->m_refCount; }
    __forceinline BfmeRefVGO(const BfmeRefVGO &other) : m_bfmeP(other.m_bfmeP)
    {
        if (m_bfmeP) incrementCount(m_bfmeP);
    }
    __forceinline ~BfmeRefVGO();
    BfmeRefVGO &bfmeAssignVGO(const BfmeRefVGO &other);
    BfmeDropObjectA *m_bfmeP;
};

// The same counted pointer under the class names its two other users record.
class RefHandle008958D0 : public BfmeRefVGO
{
};
class BfmeRefHolder : public BfmeRefVGO
{
public:
    __forceinline BfmeRefHolder(const BfmeRefVGO &other) : BfmeRefVGO(other) {}
};
class BfmeTracker4310
{
public:
	void rva00896390(BfmeRefHolder value);
};

extern Rva00893030Manager *g_rva00893030Manager;

class BfmeElemCU
{
public:
    ~BfmeElemCU();
};
struct BfmeResultEVB
{
    __forceinline ~BfmeResultEVB() { ((BfmeElemCU *)this)->~BfmeElemCU(); }
    void *m_bfmeAEVB;
};

void __cdecl bfmeDropA(void *p);
__declspec(noinline) inline BfmeRefVGO &BfmeRefVGO::bfmeAssignVGO(const BfmeRefVGO &o)
{
	if (&o != this)
	{
		if (m_bfmeP && Rva00894D90Accessor::decrement((unsigned *)m_bfmeP) == 0)
			bfmeDropA(m_bfmeP);
		m_bfmeP = o.m_bfmeP;
		if (m_bfmeP)
			Rva00894D80Accessor::increment((unsigned *)m_bfmeP);
	}
	return *this;
}

__forceinline BfmeRefVGO::~BfmeRefVGO()
{
    if (m_bfmeP)
    {
        unsigned count = decrementCount(m_bfmeP);
        if (count == 0) delete m_bfmeP;
    }
}

__declspec(noinline) inline Gen_00895670::Gen_00895670(BfmeRefVGO object, void *extra)
{
	m_zero = 0;
	m_obj = object.m_bfmeP;
	if (object.m_bfmeP) ++*(int *)object.m_bfmeP;
	m_extra = extra;
	m_flag = 0;
}

struct BfmeRefDB
{
	int m_bfmeCount;
	char m_gap04[4];
	int m_bfmeKind;
};

class BfmeHolderDB
{
public:
	BfmeHolderDB() : m_bfmeRef(0) {}
	BfmeHolderDB(const BfmeHolderDB &other)
		: m_bfmeRef(other.m_bfmeRef)
	{
		if (m_bfmeRef)
			++m_bfmeRef->m_bfmeCount;
	}
	__forceinline ~BfmeHolderDB()
    {
        if (m_bfmeRef)
        {
            if (decrementCount(m_bfmeRef) == 0) delete (BfmeDropObjectA *)m_bfmeRef;
        }
    }

	BfmeRefDB *m_bfmeRef;
};

class Gen_00895650
{
public:
	BfmeHolderDB bfmeGet() const;
};

class Rva008C3F10Value
{
public:
    void cleanup(char);
};

class BfmeObj4310
{
public:
	virtual void destroy();
	virtual void release();
	void bfmeCleanup(int mode);
	__forceinline int getKind() const { return m_bfmeFlags & 0x3f; }
	__forceinline bool isCIH() const
	{
		return getKind() >= 0xc && getKind() <= 0x13 && !(((unsigned char)~(m_bfmeFlags >> 15)) & 1);
	}

	unsigned m_bfmeFlags;
	void *m_bfme08;
	BfmeStrVKI m_bfme0c;
	char m_gap10[0x4c - 0x10];
	void *m_bfme4c;
	void *m_bfme50;
	void *m_bfme54;
	void *m_bfme58;
	char m_gap5c[4];
	unsigned m_bfmeState;
};

class BfmeSubmitter1283
{
public:
    void bfmeSubmit1283(int, int, int, int, int, int, int, float *, int, int, int, int);
};
class BfmeWrapper1279
{
public:
	void bfmeProcess1279(void *value);
};
struct Rva00896AF0Sprite
{
	char m_gap00[0x24];
	BfmeWrapper1279 m_displayList;
};
class Rva00896AF0Provider
{
public:
	virtual void reserved0();
	virtual void reserved1();
	virtual void reserved2();
	virtual void reserved3();
	virtual void reserved4();
	virtual void reserved5();
	virtual void *getTable();

	char m_gap1c[0x50 - 4];
	Rva00896AF0Sprite *m_bfme50;
	__forceinline Rva00896AF0Sprite *getSprite() const { return m_bfme50; }
};

class Rva00891650HeaderedDelete
{
public:
    static void operator delete(void *, unsigned int);
};
class BfmeNestedBE : public Rva00891650HeaderedDelete
{
public:
    BfmeNestedBE(int kind, unsigned int marker, int value);
    virtual void destroy();
    virtual void release();
    static void *operator new(unsigned int bytes)
    {
        char *block = (char *)Rva008C5D70Alloc(bytes + 8);
        BfmeItemDX *node = (BfmeItemDX *)(block + 8);
        bfmePush(node);
        return node;
    }
    unsigned m_bfmeFlags;
    void *m_bfme08;
    BfmeHdrVKI *m_bfme0c;
    char m_gap10[0x4c - 0x10];
    void *m_bfme4c;
    void *m_bfme50;
    void *m_bfme54;
    void *m_bfme58;
    char m_gap5c[8];
};

class Rva008951B0Entry
{
public:
	unsigned char m_bfmePad000[8];
	void *m_bfmeKey;
};
class BfmeNodeVMU
{
public:
	Rva008951B0Entry *m_bfmePayload;
	BfmeNodeVMU *m_bfmeNext;
};
class Rva008951B0Handle
{
public:
	Rva008951B0Handle(BfmeNodeVMU *node) : m_bfmeNode(node) {}
	Rva008951B0Handle(const Rva008951B0Handle &other) : m_bfmeNode(other.m_bfmeNode) {}
	BfmeNodeVMU *m_bfmeNode;
};
class Rva008951B0Owner
{
public:
	Rva008951B0Handle find(void *key);
	BfmeNodeVMU *m_bfmeHead;
};
__declspec(noinline) inline Rva008951B0Handle Rva008951B0Owner::find(void *key)
{
	BfmeNodeVMU *node = m_bfmeHead;
	while (node)
	{
		if (node->m_bfmePayload->m_bfmeKey == key)
			return Rva008951B0Handle(node);
		node = node->m_bfmeNext;
	}
	return Rva008951B0Handle(0);
}

class BfmeListVMU
{
public:
	void bfmeEraseVMU(BfmeNodeVMU **it);
	BfmeNodeVMU *m_bfme00;
};
class Gen_00893990 { public: void bfmeCleanup(); };
extern void (__cdecl *g_bfmeFreeDWF)(void *p);
__declspec(noinline) inline void BfmeListVMU::bfmeEraseVMU(BfmeNodeVMU **it)
{
	BfmeNodeVMU *t = *it;
	BfmeNodeVMU *p = m_bfme00;
	BfmeNodeVMU *q;
	BfmeNodeVMU *n;
	if (t == p)
	{
		if (p != 0)
		{
			n = p->m_bfmeNext;
			reinterpret_cast<Gen_00893990 *>(p)->bfmeCleanup();
			g_bfmeFreeDWF(p);
			m_bfme00 = n;
		}
		return;
	}
	q = m_bfme00;
	while (q != 0)
	{
		if (q->m_bfmeNext == t)
			break;
		q = q->m_bfmeNext;
	}
	n = q->m_bfmeNext;
	if (n != 0)
	{
		q->m_bfmeNext = n->m_bfmeNext;
		reinterpret_cast<Gen_00893990 *>(n)->bfmeCleanup();
		g_bfmeFreeDWF(n);
	}
}

class BfmeRefBC
{
public:
	int m_bfmeRefs;
};

class Gen_00896500
{
public:
	void bfmePush(BfmeRefBC **value);
	class BfmeNodeBC *m_head;
};
class BfmeNodeBC
{
public:
	void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	BfmeNodeBC(BfmeRefBC *value)
	{
		m_obj = value;
		if (value) ++value->m_bfmeRefs;
		m_next = 0;
	}
	BfmeRefBC *m_obj;
	BfmeNodeBC *m_next;
};
__declspec(noinline) inline void Gen_00896500::bfmePush(BfmeRefBC **value)
{
	BfmeNodeBC *node = new BfmeNodeBC(*value);
	node->m_next = m_head;
	m_head = node;
}

class BfmeNodeEA
{
};

extern void __cdecl bfmeUnlink(BfmeNodeEA *node);

class Rva8D0D80String
{
};

class Rva8D0D80Value
{
};

class Rva8D0D80Table
{
public:
	void add(Rva8D0D80String *name, Rva8D0D80Value *value);
};

extern BfmeNestedBE *Rva008930C0AptLookup(int value);

struct Rva008AE770Stack
{
public:
	Rva00899770 *createString(void *value, int unused, BfmeStrVKI *name,
		int one, int another, int zero);
};

extern Rva008AE770Stack Rva008AE770TheStack;

class Rva00894DB0Accessor
{
public:
	static unsigned int decrement(unsigned int *value);
};
void __cdecl bfmeDropB(void *p);
class Gen_00892CA0
{
public:
    void bfmeCleanup();
    void *m_bfmeItem;
};
// 00896AF0 retains the pending allocation in the argument slot when this
// cleanup is visible. The decrement and drop calls use the shared providers.
__declspec(noinline) void Gen_00892CA0::bfmeCleanup()
{
	if (m_bfmeItem && Rva00894DB0Accessor::decrement((unsigned int *)m_bfmeItem) == 0)
		bfmeDropB(m_bfmeItem);
}

class Rva00896AF0EntryRef
{
public:
    Rva00896AF0EntryRef(Gen_00895670 *value) : m_bfmeNode(value)
    {
        if (m_bfmeNode) ++m_bfmeNode->m_zero;
    }
    __forceinline ~Rva00896AF0EntryRef()
    {
        if (m_bfmeNode)
        {
            unsigned count = decrementCount(m_bfmeNode);
            if (count == 0)
            {
                BfmeDropObjectA *object = m_bfmeNode->m_obj;
                if (object)
                {
                    unsigned refs = decrementCount(object);
                    if (refs == 0) delete m_bfmeNode->m_obj;
                }
                TheBfmeFree(m_bfmeNode, 0x10);
            }
        }
    }
    Gen_00895670 *m_bfmeNode;
};

class Rva00896AF0TailRef
{
public:
    Rva00896AF0TailRef(Gen_00895670 *value) : m_bfmeNode(value)
    {
        if (m_bfmeNode) ++m_bfmeNode->m_zero;
    }
    __forceinline ~Rva00896AF0TailRef() { ((Gen_00892CA0 *)this)->bfmeCleanup(); }
    Gen_00895670 *m_bfmeNode;
};

class Rva00896AF0Tracker
{
public:
	void rva00896AF0(Rva8CD130String *input, Rva8CD130String text);
	__forceinline void add(const BfmeRefVGO &file, void *target)
	{
		Rva00896AF0TailRef link(new Gen_00895670(BfmeRefVGO(file.m_bfmeP), target));
		((Gen_00896500 *)this)->bfmePush((BfmeRefBC **)&link.m_bfmeNode);
	}
};

static __forceinline void relink(BfmeObj4310 *cih)
{
	if (cih->m_bfme54) ((BfmeObj4310 *)cih->m_bfme54)->m_bfme58 = cih;
	if (cih->m_bfme58) ((BfmeObj4310 *)cih->m_bfme58)->m_bfme54 = cih;
}

void Rva00896AF0Tracker::rva00896AF0(Rva8CD130String *input, Rva8CD130String text)
{
    BfmeObj4310 *created = (BfmeObj4310 *)Rva008AE770TheStack.createString(
        Rva008930C0AptLookup(0), 0, &text, 1, 1, 0);
    if (!created || !created->isCIH()) return;
    BfmeRefVGO loaded;
    bool empty = *input == BfmeStrVKI(g_Rva0107301CEmptyString);
    if (!empty)
    {
        loaded.bfmeAssignVGO(g_rva00893030Manager->rva00895950(input));
        if (!loaded.m_bfmeP)
            loaded.bfmeAssignVGO((const BfmeRefVGO &)g_rva00893030Manager->bfmeBuildEVB(input));
        else
            ((BfmeTracker4310 *)this)->rva00896390(loaded);
    }

    BfmeObj4310 *cih = created;
    ((Rva008C3F10Value *)cih)->cleanup(1);
    if ((cih->m_bfmeState & 0xc0000) == 0x40000)
    {
        Rva008951B0Handle it = ((Rva008951B0Owner *)this)->find(cih);
        Rva00896AF0EntryRef link(*(Gen_00895670 **)it.m_bfmeNode);
        BfmeRefDB *owner = ((Gen_00895650 *)link.m_bfmeNode)->bfmeGet().m_bfmeRef;
        if (owner->m_bfmeKind != 5)
        {
            ((BfmeListVMU *)this)->bfmeEraseVMU((BfmeNodeVMU **)&it.m_bfmeNode);
            owner->m_bfmeKind = 5;
        }
        BfmeObj4310 *copy = (BfmeObj4310 *)new BfmeNestedBE(0x13, 0, (int)cih->m_bfme4c);
        copy->m_bfme08 = cih->m_bfme08;
        copy->m_bfme0c = cih->m_bfme0c;
        if (cih->m_bfme4c)
        {
            copy->m_bfme54 = cih->m_bfme54;
            copy->m_bfme58 = cih->m_bfme58;
            ((Rva8D0D80Table *)((Rva00896AF0Provider *)cih->m_bfme4c)->getTable())->add(
                (Rva8D0D80String *)&cih->m_bfme0c, (Rva8D0D80Value *)copy);
            ((Rva00896AF0Provider *)cih->m_bfme4c)->getSprite()->m_displayList.bfmeProcess1279(cih);
            relink(copy);
            cih->destroy();
            ((BfmeSubmitter1283 *)&((Rva00896AF0Provider *)copy->m_bfme4c)->getSprite()->m_displayList)->bfmeSubmit1283(
                (int)copy, (int)copy->m_bfme08, 0, (int)&copy->m_bfme0c, (int)copy->m_bfme4c,
                1, -1, (float *)((char *)copy + 0x28), (int)((char *)copy + 0x10), 0, 0, 0);
            cih->m_bfmeFlags |= 0x8000;
            ((BfmeObj4310 *)copy->m_bfme4c)->release();
            cih->m_bfme4c = 0;
        }
        else
        {
            copy->m_bfme54 = cih->m_bfme54;
            copy->m_bfme58 = cih->m_bfme58;
            bfmeUnlink((BfmeNodeEA *)cih);
            relink(copy);
        }
        copy->destroy();
        cih->m_bfmeFlags = (cih->m_bfmeFlags & 0xffffc07f) | 0x40;
        cih = copy;
    }

    cih->m_bfmeFlags = (cih->m_bfmeFlags & ~0x2c) | 0x8013;
    cih->m_bfme50 = 0;
    Rva008951B0Handle it = ((Rva008951B0Owner *)this)->find(cih);
    if (it.m_bfmeNode == 0)
    {
        if (loaded.m_bfmeP) add(loaded, cih);
    }
    else
    {
        ((BfmeListVMU *)this)->bfmeEraseVMU((BfmeNodeVMU **)&it.m_bfmeNode);
        if (loaded.m_bfmeP) add(loaded, cih);
    }
}
