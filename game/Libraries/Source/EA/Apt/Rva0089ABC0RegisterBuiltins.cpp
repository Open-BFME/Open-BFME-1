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

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GRva00899E80HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899FE0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1035B@BfmeB1035@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00899D50True@@QBE_NXZ")() throw(...);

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

class AptTaggedValueBodyView {};
extern "C" void __identifier( "?m@Gen_00891800@@QAEXXZ" )() throw( ... );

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
	// The matched body this destructor reaches, still filed under another name.
	virtual __forceinline ~AptTaggedValue()
	{
		union { void ( *symbol )(); void ( AptTaggedValueBodyView::*member )(); } call;
		call.symbol = &__identifier( "?m@Gen_00891800@@QAEXXZ" );
		( ( ( AptTaggedValueBodyView * )( void * )this )->*call.member )();
	}
	virtual bool isTagged();
	virtual AptValueLinks *links();
	__forceinline void mark() { m_flags = (m_flags & 0xffffc07f) | 0x40; }

	unsigned int m_flags;
	BFME_TABLE_BASE
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
	virtual void tableSlot17() = 0;
	virtual void tableSlot18() = 0;
	virtual void tableSlot19() = 0;
	virtual void tableSlot20() = 0;
	virtual void tableSlot21() = 0;
	virtual void tableSlot22() = 0;
	virtual void tableSlot23() = 0;
	virtual void tableSlot24() = 0;
	virtual void tableSlot25() = 0;
	virtual void tableSlot26() = 0;
	virtual void tableSlot27() = 0;
	virtual void tableSlot28() = 0;
	virtual void tableSlot29() = 0;
	virtual void tableSlot30() = 0;
	virtual void tableSlot31() = 0;
	virtual void tableSlot32() = 0;
	virtual void tableSlot33() = 0;
	virtual void tableSlot34() = 0;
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
	BFME_TABLE_SLOT( tableSlot07, AptTaggedValue, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, AptTaggedValue, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, AptTaggedValue, "?value@Rva00899D50True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, AptTaggedValue, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, AptTaggedValue, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, AptTaggedValue, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, AptTaggedValue, "??_GRva00899E80HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, AptTaggedValue, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, AptTaggedValue, "?bfmeGo1035B@BfmeB1035@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, AptTaggedValue, "?bfmeBump@Gen_008991B0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot17, AptTaggedValue, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot18, AptTaggedValue, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot19, AptTaggedValue, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot20, AptTaggedValue, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( tableSlot21, AptTaggedValue, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot22, AptTaggedValue, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot23, AptTaggedValue, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot24, AptTaggedValue, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot25, AptTaggedValue, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot26, AptTaggedValue, "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )
	BFME_TABLE_SLOT( tableSlot27, AptTaggedValue, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot28, AptTaggedValue, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot29, AptTaggedValue, "??_GRva00899FE0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot30, AptTaggedValue, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot31, AptTaggedValue, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot32, AptTaggedValue, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot33, AptTaggedValue, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( tableSlot34, AptTaggedValue, "?contains@Rva008994D0@@QAE_NPAI@Z" )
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
char g_rva8D0D80CreateTag;
unsigned char g_Va01338504;
unsigned char g_Va013386E4;
unsigned char g_Va01338530;
unsigned char g_Va01338544;
unsigned char g_Va0133870C;
unsigned char g_Va013385F8;
unsigned char g_Va0133873C;
unsigned char g_Va013385E8;
unsigned char g_Va01338548;
char *g_rva008C8350Builtin86F4;
// VA 0x013379F4: the root prototype object, written here and compared by
// AptSetVariable008CC690.cpp, which spells it as the holder type.
class Rva89ACB0Holder;
Rva89ACB0Holder *g_Va013379F4;
AptLinkedValue *g_Va013379C0;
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
