// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// RVA 0x008B06C0, class setup for a freshly created Apt node. Retail offsets;
// the literal "associateInstToClass" names the operation.
//
// The node gets a new, empty hash and the default prototype. When its export
// record names a class registered in the class table, the class prototype takes
// over, the node is activated and the class constructor runs on it. Then the
// prototype chain is searched for one of the eight event handler names; a node
// that has one goes into the listener ring.
//
// KEEP_USE leaves no code. It adds one use of its argument, which decides the
// register the compiler gives it.
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

// 0x01337A30: the Apt string pool; slot 1 releases a block.
struct BfmeStringPool3AF0 { void *m_alloc; void (__cdecl *m_free)(void *); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

struct Rva00891B80Block;
class EAStringC
{
	Rva00891B80Block *m_block;
public:
	EAStringC();
	~EAStringC();
};
extern "C" EAStringC bfmeObjDAE[178];

struct StringBlock008B06C0 { unsigned short refs, length, capacity, flags; char text[1]; };
class BfmeStrVKI
{
public:
	BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
	~BfmeStrVKI()
	{
		StringBlock008B06C0 *data = m_block;
		if (--data->refs == 0)
			g_rva01337A30AllocPair->m_free(data);
	}
	void bfmeSetVKI(const char *text);
	StringBlock008B06C0 *m_block;
};

class Rva008CF740Value;
struct BfmeKey1279;
class BfmeNode1279;
class BfmeLookup1279
{
public:
	BfmeNode1279 *bfmeLookup1279(BfmeKey1279 &key);
	unsigned m_00, m_04;
	unsigned m_link08;		// tagged pointers, bit 0 marks a counted link
	unsigned m_link0C;
};

class Rva008CF740Value
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual BfmeLookup1279 *slot18();
	virtual void slot1c();
	virtual void slot20(int);
	unsigned m_flags;		// bits 0 to 5 type, bit 15 defined, bit 30 uncounted
	unsigned m_link08, m_link0C;
};

class BfmeItemDX;
void bfmePush(BfmeItemDX *);
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned);
class BfmeHeld99CB0;
class Rva00897590HeaderedDelete
{
public:
	static void operator delete(void *storage, unsigned int size);
};

class Rva89ACB0Holder : public Rva00897590HeaderedDelete
{
public:
	Rva89ACB0Holder(BfmeHeld99CB0 *);
	static void *operator new(unsigned size)
	{
		char *raw = (char *)Rva008C5D70Alloc(size + 8);
		char *block = raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}
	char m_00[0x1c];
};

class BfmeTaggedItem;
class Gen_00899320 { public: void bfmeSet(BfmeTaggedItem *); };
class Gen_008992C0 { public: void bfmeSet(BfmeTaggedItem *); };
class Gen_008C41D0 { public: int bfmeValue() const; };
class BfmeNode1236 { public: void bfmeActivate1236(); };
class BfmeR1226 { public: void bfmeLine1226(char *); };
class Rva008CF740 { public: void run(Rva008CF740Value *, Rva008CF740Value *, int); };

// The interpreter's value stack.
class Rva008AE770Stack
{
public:
	__forceinline void pop()
	{
		Rva008CF740Value *top = m_values[m_count - 1];
		if (!((unsigned char)(top->m_flags >> 30) & 1))
			top->slot04();
		--m_count;
	}
	int m_count;
	unsigned m_04;
	Rva008CF740Value **m_values;
};
extern Rva008AE770Stack Rva008AE770TheStack;

struct Rva00899C20Registry;
extern Rva00899C20Registry *g_Va013387D8;
extern void *g_Rva01337A28Index;		// class name to class function

// Event handler slots; the first eight are looked up here.
struct BfmeSlot1220 { unsigned int m_flags; int m_index; };
extern volatile BfmeSlot1220 g_bfmeSlots1220[14];

// The listener ring at +0xA28 of the Apt manager.
struct ListenerRing008B06C0
{
	int m_last;
	Rva008CF740Value *m_items[512];
	__forceinline void add(Rva008CF740Value *item)
	{
		int index = ++m_last;
		while (m_items[index])
		{
			if (index < 511)
				++index;
			else
				index = 0;
		}
		m_items[index] = item;
		item->slot00();
	}
};
struct BfmeManager1282
{
	char m_00[0xa28];
	ListenerRing008B06C0 m_listeners;
	__forceinline void add(Rva008CF740Value *item)
	{
		_ReadWriteBarrier();
		for (int i = 0; i < 512; ++i)
		{
			KEEP_USE(this)
			Rva008CF740Value *other = m_listeners.m_items[i];
			if (other == item)
				return;
			KEEP_USE(this)
		}
		KEEP_USE(&m_listeners)
		ListenerRing008B06C0 *ring = (ListenerRing008B06C0 *)((char *)this + 0xa28);
		ring->add(item);
	}
};
// retail 0x013377D8 is EA's gpPool; its one definition is ?gpPool@@3PAUBfmePickWorld1284@@A
// (AptInput.cpp), so it is declared under that type and cast to this file's view.
struct BfmePickWorld1284;
extern BfmePickWorld1284 *gpPool;

struct Character008B06C0;
struct Export008B06C0 { const char *m_name; int m_character; };
struct Movie008B06C0
{
	__forceinline int count() const { const int n = m_exportCount; return n; }
	const char *name(int i) const { return m_exports[i].m_name; }
	char m_00[0x10];
	Character008B06C0 **m_characters;
	char m_14[0x14];
	int m_exportCount;
	Export008B06C0 *m_exports;
};
struct MovieOwner008B06C0 { int m_00, m_04; Movie008B06C0 m_movie; };
struct Character008B06C0 { unsigned m_00; MovieOwner008B06C0 *m_owner; };
struct NodeData008B06C0
{
	char m_00[0x0c];
	Character008B06C0 *m_character;
	void *m_hash;
	char m_14[0x18];
	unsigned m_noClass;
};

class BfmeNodeDX : public Rva008CF740Value
{
public:
	void finish008B06C0();
	__forceinline int type() const { int t = m_flags & 0x3f; return t; }
	static __forceinline bool isUndefined(const unsigned &flags) { return (~(flags >> 15) & 1) != 0; }
	static __forceinline unsigned char undefinedBit(const unsigned &flags) { return (unsigned char)~(flags >> 15) & 1; }

	char m_10[0x40];
	NodeData008B06C0 *m_data;
};

static __forceinline void setPrototype(NodeData008B06C0 *data, Rva008CF740Value *value)
{
	((Gen_008992C0 *)data->m_hash)->bfmeSet((BfmeTaggedItem *)value);
}

// ?finish008B06C0@BfmeNodeDX@@QAEXXZ
void BfmeNodeDX::finish008B06C0()
{
	NodeData008B06C0 *data = m_data;
	unsigned flags = m_flags;
	const unsigned &flagsRef = m_flags;
	if (!(type() == 13 && !isUndefined(flagsRef)))
	{
		if (!((flags & 0x3f) == 18 && !undefinedBit(flags)))
			return;
	}
	{
		const unsigned &noClass = data->m_noClass;
		if (noClass)
			return;
	}
	KEEP_USE(data)

	Character008B06C0 *character = data->m_character;
	const Movie008B06C0 *movie = (Movie008B06C0 *)((char *)character->m_owner + 8);
	{
		Rva89ACB0Holder *hash = new Rva89ACB0Holder(0);
		((Gen_00899320 *)data->m_hash)->bfmeSet((BfmeTaggedItem *)hash);
	}
	// StringPoolInitialize assigns "movieclip" to entry 94.
	EAStringC (&g_bfmeRouteKeys1282)[178] = bfmeObjDAE;
	setPrototype(data, (Rva008CF740Value *)(((Rva008CF740Value *)((BfmeLookup1279 *)((char *)g_Va013387D8 + 8))->bfmeLookup1279(
		*(BfmeKey1279 *)&g_bfmeRouteKeys1282[94]))->slot18()->m_link0C & ~1));

	if (movie->count() > 0)
	{
		for (int i = 0; i < movie->count(); ++i)
		{
			if (character == movie->m_characters[movie->m_exports[i].m_character])
			{
				if (g_Rva01337A28Index)
				{
					Rva008CF740Value *function;
					{
						BfmeStrVKI name(movie->name(i));
						function = (Rva008CF740Value *)((BfmeLookup1279 *)g_Rva01337A28Index)->bfmeLookup1279(
							*(BfmeKey1279 *)&name);
					}
					if (function && (function->m_flags & 0x8000))
					{
						Rva008CF740Value *prototype = (Rva008CF740Value *)(function->slot18()->m_link0C & ~1);
						if (prototype && (prototype->m_flags & 0x8000))
							setPrototype(data, prototype);
						((BfmeNode1236 *)this)->bfmeActivate1236();
						slot20(1);
						((Rva008CF740 *)&Rva008AE770TheStack)->run(this, function, 0);
						((BfmeR1226 *)&Rva008AE770TheStack)->bfmeLine1226("associateInstToClass");
						Rva008AE770TheStack.pop();
					}
				}
				break;
			}
		}
	}

	Rva008CF740Value *parent = (Rva008CF740Value *)(
		((Rva008CF740Value *)((Gen_008C41D0 *)this)->bfmeValue())->m_link08 & ~1);
	if (!parent)
		return;
	BfmeLookup1279 *table = parent->slot18();
	while (table)
	{
		for (const int *index = (const int *)&g_bfmeSlots1220[0].m_index;
			(int)index < (int)&g_bfmeSlots1220[8].m_index; index += 2)
		{
			if (table->bfmeLookup1279(*(BfmeKey1279 *)&g_bfmeRouteKeys1282[*index]))
			{
				BfmeManager1282 &manager = *(BfmeManager1282 *)gpPool;
				manager.add(this);
				return;
			}
		}
		parent = (Rva008CF740Value *)(table->m_link08 & ~1);
		if (!parent)
			return;
		table = parent->slot18();
	}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeLookup1279@BfmeLookup1279@@QAEPAVBfmeNode1279@@AAUBfmeKey1279@@@Z=?bfmeFind1024@BfmeTab1024@@QAEHH@Z")

// Same address as the defined data row (dir32_addresses.csv).

// The stack object is defined as a struct in Rva00C6DCC0StaticInit.cpp.
#pragma comment(linker, "/alternatename:?Rva008AE770TheStack@@3VRva008AE770Stack@@A=?Rva008AE770TheStack@@3URva008AE770Stack@@A")
