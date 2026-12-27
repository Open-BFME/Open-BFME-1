// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x0089ABC0 (4137 bytes): registers the eleven built-in Apt classes and
// gives each a prototype object. Its only caller is the start-up routine at
// 0x0089BBF0 (Rva0089BBF0InitGlobals.cpp), whose allocator and callback value
// classes are used here. Owner and real name are not recovered, so the function
// keeps its address token.
//
// The 0x1C-byte objects are the constructor at 0x00899CB0
// (Rva89ACB0HolderCtor.cpp) inlined with a null argument. Vtable slot 6 returns
// the state at +8; its words at +8 and +0xC hold object pointers whose low bit is
// the answer of slot 5. The unwind map frees 0x24 bytes through 0x00897670 and
// 0x1C bytes through 0x00897590.

extern "C" void *(*__identifier("?Rva008C5D70Alloc@@3P6APAXI@ZA"))(unsigned int bytes);
#define WideAllocPtr __identifier("?Rva008C5D70Alloc@@3P6APAXI@ZA")
class BfmeItemDX;
void __cdecl bfmePush(BfmeItemDX *item);

class Rva00897590HeaderedDelete { public: static void operator delete(void *storage, unsigned int size); };
class Rva00897670HeaderedDelete { public: static void operator delete(void *storage, unsigned int size); };

template <class Delete>
struct Rva0089ABC0HeaderedNew : public Delete
{
	static void *operator new(unsigned int bytes)
	{
		char *raw = (char *)WideAllocPtr(bytes + 8);
		char *block = raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}
};

class Rva00899F00Base
{
public:
	Rva00899F00Base(unsigned int argument0, int argument1);

	void *m_vfptr;
	unsigned int m_flags;
	char m_body[0x18];
};

extern "C" void *bfmeVft1029A[];

class BfmeA1029 :
	public Rva0089ABC0HeaderedNew<Rva00897670HeaderedDelete>,
	public Rva00899F00Base
{
public:
	BfmeA1029(int callback) : Rva00899F00Base(9, 8)
	{
		m_vfptr = bfmeVft1029A;
		m_callback = callback;
	}
	__forceinline void mark() { m_flags = (m_flags & 0xffffc07f) | 0x40; }

	int m_callback;
};

class AptTaggedValue;

// 0x0089C860 is the one body of this constructor; its row names it initialize().
#pragma comment(linker, "/alternatename:??0Rva0089C860State@@QAE@H@Z=?initialize@Rva0089C860State@@QAEPAV1@H@Z")
class Rva0089C860State
{
public:
	Rva0089C860State(int value);
	~Rva0089C860State();

	int m_value;
	int m_first;
	unsigned int m_left;
	unsigned int m_right;
};

// The state of a value as its links: the prototype and what it inherits from.
typedef Rva0089C860State AptValueLinks;

class __declspec(novtable) AptTaggedValue
{
public:
	__forceinline AptTaggedValue()
	{
		unsigned int flags = m_flags;
		flags &= 0xb000801c;
		flags |= 0x0000801c;
		m_flags = flags;
	}
	virtual void addRef();
	virtual void release();
	virtual void slot2();
	virtual void slot3();
	virtual ~AptTaggedValue();
	virtual bool isTagged();
	virtual AptValueLinks *links();
	__forceinline void mark() { m_flags = (m_flags & 0xffffc07f) | 0x40; }

	unsigned int m_flags;
};

class Rva89ACB0Holder :
	public AptTaggedValue,
	public Rva0089ABC0HeaderedNew<Rva00897590HeaderedDelete>
{
public:
	Rva89ACB0Holder(AptTaggedValue *held) : m_state(8)
	{
		m_held = held;
		if (held)
			held->addRef();
	}
	virtual ~Rva89ACB0Holder();

	Rva0089C860State m_state;
	AptTaggedValue *m_held;
};

typedef Rva89ACB0Holder AptLinkedValue;

static __forceinline AptTaggedValue *untag(unsigned int &slot)
{
	unsigned int bits = slot;
	bits &= ~1u;
	return (AptTaggedValue *)bits;
}

static __forceinline void assignTagged(unsigned int &slot, AptTaggedValue *value)
{
	AptTaggedValue *old = untag(slot);
	if (value)
		value->addRef();
	if (old)
		old->release();
	if (value == 0)
	{
		slot = (unsigned int)value;
	}
	else
	{
		unsigned int bits = (unsigned int)value;
		if (value->isTagged() == true)
			bits |= 1;
		slot = bits;
	}
}

static __forceinline void setLeft(AptValueLinks *links, AptTaggedValue *value)
{
	assignTagged(links->m_left, value);
}

static __forceinline void setRight(AptValueLinks *links, AptTaggedValue *value)
{
	assignTagged(links->m_right, value);
}

class BfmeTab1024
{
public:
	void bfmeAdd1024(int key, int value);
	int bfmeFind1024(int key);
};

struct Rva00899C20Registry
{
	char m_pad[8];
	BfmeTab1024 m_table;
};
extern Rva00899C20Registry *g_Va013387D8;

extern "C" void __identifier("?rva008A30C0@Rva00899560Pool@@QAEXXZ")() throw(...);

class Rva8CD130IdleHook { public:
 __forceinline void run()
 {
 	union { void (*symbol)(); void (Rva8CD130IdleHook::*member)(); } call;
 	call.symbol = &__identifier("?rva008A30C0@Rva00899560Pool@@QAEXXZ");
 	(this->*call.member)();
 } };
struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

class AptValue;
AptValue *Rva00898D10Get();
AptValue *rva00899800(void *, int);

// Names the built-in classes are registered under; only their addresses are
// passed on. The spellings already recorded for three of them are kept.
extern char g_rva8D0D80CreateTag;
extern unsigned char g_Va01338504;
extern unsigned char g_Va013386E4;
extern unsigned char g_Va01338530;
extern unsigned char g_Va01338544;
extern unsigned char g_Va0133870C;
extern unsigned char g_Va013385F8;
extern unsigned char g_Va0133873C;
extern unsigned char g_Va013385E8;
extern unsigned char g_Va01338548;
extern char *g_rva008C8350Builtin86F4;
// VA 0x013379F4: the root prototype object, written here and compared by
// AptSetVariable008CC690.cpp, which spells it as the holder type.
class Rva89ACB0Holder;
Rva89ACB0Holder *g_Va013379F4;
extern AptLinkedValue *g_Va013379C0;
extern int g_bfmeRegisterClass1015;

static __forceinline void addBuiltin(const void *key)
{
	g_Va013387D8->m_table.bfmeAdd1024((int)key, (int)new BfmeA1029((int)&Rva00898D10Get));
}

static __forceinline AptTaggedValue *findBuiltin(const void *key)
{
	return (AptTaggedValue *)g_Va013387D8->m_table.bfmeFind1024((int)key);
}

// Gives the class registered under this name a new prototype object that
// inherits from the root one.
static __forceinline void linkBuiltin(const void *key, AptTaggedValue *root)
{
	AptTaggedValue *owner = findBuiltin(key);
	AptLinkedValue *value = new AptLinkedValue(0);
	setRight(owner->links(), value);
	setLeft(owner->links(), root);
	owner->mark();
	value->mark();
}

void Rva0089ABC0RegisterBuiltins()
{
	((Rva8CD130IdleHook *)g_rva01337810GcRoots)->run();

	addBuiltin(&g_rva8D0D80CreateTag);
	addBuiltin(&g_Va01338504);
	addBuiltin(&g_Va013386E4);
	addBuiltin(&g_Va01338530);
	addBuiltin(&g_Va01338544);
	addBuiltin(&g_Va0133870C);
	addBuiltin(&g_Va013385F8);
	addBuiltin(&g_Va0133873C);
	addBuiltin(&g_Va013385E8);
	addBuiltin(&g_Va01338548);
	addBuiltin(&g_rva008C8350Builtin86F4);

	AptTaggedValue *owner = findBuiltin(&g_rva8D0D80CreateTag);
	AptLinkedValue *root = new AptLinkedValue(0);
	setRight(owner->links(), root);
	g_Va013379F4 = (Rva89ACB0Holder *)root;
	owner->mark();
	root->mark();

	linkBuiltin(&g_Va01338504, root);
	linkBuiltin(&g_Va013386E4, root);
	linkBuiltin(&g_Va01338530, root);
	linkBuiltin(&g_Va01338544, root);
	linkBuiltin(&g_Va0133870C, root);

	owner = findBuiltin(&g_Va013385F8);
	AptLinkedValue *value = new AptLinkedValue(0);
	g_Va013379C0 = value;
	owner->mark();
	value->mark();
	setRight(owner->links(), value);
	setLeft(owner->links(), root);

	linkBuiltin(&g_Va0133873C, root);
	linkBuiltin(&g_Va013385E8, root);
	linkBuiltin(&g_Va01338548, root);
	linkBuiltin(&g_rva008C8350Builtin86F4, root);

	BfmeA1029 *last = new BfmeA1029((int)&rva00899800);
	g_bfmeRegisterClass1015 = (int)last;
	last->mark();
	((AptTaggedValue *)g_bfmeRegisterClass1015)->addRef();

	((Rva8CD130IdleHook *)g_rva01337810GcRoots)->run();
}
