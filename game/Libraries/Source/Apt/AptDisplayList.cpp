extern void *(*Rva008C5D70Alloc)(unsigned int bytes);
// Defining name at 0x00897300: void __cdecl bfmePush(BfmeItemDX *), defined in
// game/GameEngine/Source/Common/Bfme5FiftyFour.cpp.
class BfmeItemDX;
void __cdecl bfmePush(BfmeItemDX *item);

class BfmeNestedBE
{
public:
	BfmeNestedBE(int kind, unsigned int marker, int value);
	virtual void bfmeLinked1284();

	void *operator new(unsigned int bytes)
	{
		char *raw = (char *)Rva008C5D70Alloc(bytes + 8);
		char *block = raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}

	// Unresolved EH reconstruction: this view currently emits an 11-byte
	// cleanup calling global delete, but retail parent RVA 0x008BE5A0 reaches
	// the 15-byte action at 0x00C592E0 through its handler/FuncInfo/unwind map.
	// That action passes size 100 to the 34-byte sized-delete provider at
	// 0x00891650. Its declaring class is not proved; neither a forwarding
	// wrapper nor invented inheritance is an exact repair. Matching the
	// parent body or linking this TU does not verify that cleanup. See
	// targets/game/reverse/identity_evidence/apt_sized_delete_00891650.md.

	unsigned int m_flags;
	int m_bfme08;
	char m_padding0c[0x50 - 0x0c];
	int m_bfme50;
	BfmeNestedBE *m_prev;
	BfmeNestedBE *m_next;
	char m_padding5c[0x64 - 0x5c];
};

struct BfmeQueryNode1279;
class BfmeQuery1279
{
public:
	__declspec(noinline) void bfmeQuery1279(void *key, int name, void **previous, void **found);
	BfmeNestedBE *bfmeCreate1284(void *key, int kind, int record);
	BfmeNestedBE *bfmeInsert1279(int key, BfmeNestedBE *node);

private:
	BfmeQueryNode1279 *m_root;
};

BfmeNestedBE *BfmeQuery1279::bfmeCreate1284(void *value, int kind, int marker)
{
	int originalMarker;
	BfmeNestedBE *node = new BfmeNestedBE(kind, (originalMarker = marker), 0);
	bfmeQuery1279(value, 0, (void **)&marker, (void **)&kind);
	BfmeNestedBE *anchor = (BfmeNestedBE *)marker;
	node->m_bfme50 = originalMarker;
	node->m_bfme08 = (int)value;
	node->m_next = anchor->m_next;
	node->m_prev = anchor;
	node->bfmeLinked1284();
	if (node->m_next)
		node->m_next->m_prev = node;
	node->m_prev->m_next = node;
	return node;
}

struct Rva008BD5B0Key
{
	int unused;
	int value;
};

struct Rva008BD5B0Item
{
	char pad[0x50];
	Rva008BD5B0Key *key;
};

class Rva008BD5B0
{
public:
	__declspec(noinline) void insert(Rva008BD5B0Item *item);

	Rva008BD5B0Item *items[32];
	int count;
};

void Rva008BD5B0::insert(Rva008BD5B0Item *item)
{
	int index = 0;
	if (count > 0)
	{
		int value = item->key->value;
		while (index < count && items[index]->key->value >= value)
			++index;
	}
	for (int i = count; i > index; --i)
		items[i] = items[i - 1];
	items[index] = item;
	++count;
}

// Retail 0x008BDE60 (1117 bytes): merges an incoming Apt display list into this
// one by depth. A matching item is updated in place or replaced, a new item is
// spliced in, and an item that is no longer present is dropped.
// Called from BfmeThingCBC::bfmeStepCBC (0x008D2130).
extern void (__cdecl *TheBfmeFree)(void *storage, unsigned int size);

class EAStringC
{
public:
	class StringDataC
	{
	public:
		unsigned short refCount;
		unsigned short size;
		unsigned short maxSize;
		unsigned short hash;
	};
};
struct BfmeStringPool3AF0
{
	void *unused;
	void (__cdecl *free)(void *);
};
extern EAStringC::StringDataC g_rva012D5298Empty;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8D0D80String
{
public:
	bool isEmpty(void) const { return m_data == &g_rva012D5298Empty; }
	__forceinline Rva8D0D80String &operator=(const Rva8D0D80String &other)
	{
		++other.m_data->refCount;
		EAStringC::StringDataC *old = m_data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_data = other.m_data;
		return *this;
	}
	EAStringC::StringDataC *m_data;
};
class Rva8D0D80Value;
class Rva8D0D80Table { public: void add(Rva8D0D80String *key, Rva8D0D80Value *value); };
struct BfmeKey1279;
class BfmeLookup1279 { public: void bfmeErase1279(BfmeKey1279 &key); };
class BfmeTab1024 { public: int bfmeFind1024(int key); };
class BfmeProvider1279
{
public:
	virtual void v00(); virtual void v04(); virtual void v08();
	virtual void v0C(); virtual void v10(); virtual void v14();
	virtual BfmeLookup1279 *getLookup();
};
class BfmeObj4310 { public: void bfmeDrop(); };
class Rva008C3F10Value { public: void cleanup(char full); };
class BfmeWrapper1279 { public: void bfmeProcess1279(void *value); };
class BfmeNodeDX;
struct BfmeDescriptor1288;
struct BfmeContext1288;
class BfmeSubmitter1283
{
public:
	void bfmeSubmit1283(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
		float *colors, int a9, int a10, int a11, int zero);
	void create008BE760(int, void *, int, int, int, int, BfmeNodeDX **, int *);
	void bfmeRouteNode1282(BfmeNodeDX *, int);
	void bfmeSubmitColors1283(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
		const unsigned int *colors, int a9, int a10, int a11);
	void rva008BEF00(BfmeDescriptor1288 *descriptor, BfmeContext1288 *context);
private:
	BfmeQuery1279 *m_query;
};
class BfmeRingRef0890;
class BfmeRing008A0890 { public: void removeRva008A09D0(BfmeRingRef0890 *ref); };
#include "AptAnimationPoolData.h"
class Gen0089C880 { public: void handle(); };
extern void j_008976e0();

struct Matrix008BDE60 { float v[6]; };
struct Color008BDE60 { float v[8]; };
struct Inst008BDE60 { int m_00, m_04, m_08, m_0c; };

struct Node008BDE60
{
	virtual void addRef();
	virtual void release();
	virtual void destroy();
	unsigned int m_flags; // bits 0-5 hold the type, bit 15 says it is defined
	int m_depth;
	Rva8D0D80String m_name;
	Matrix008BDE60 m_matrix;
	Color008BDE60 m_color;
	void *m_48;
	BfmeProvider1279 *m_4c;
	Inst008BDE60 *m_50;
	Node008BDE60 *m_prev;
	Node008BDE60 *m_next;
	int m_5c;
	unsigned char m_60[2];
	unsigned char m_62;
	unsigned char m_63;

	int type(void) const { return m_flags & 0x3f; }
	bool isUndefined(void) const { return (static_cast<unsigned char>(~(m_flags >> 15)) & 1) != 0; }
	void setType(int type) { m_flags &= ~0x3fU; m_flags |= type; }
	void setDefined(unsigned int on)
	{
		m_flags &= ~0x8000U;
		if (on)
			m_flags |= 0x8000U;
	}
	bool isA(int kind) const { return type() == kind && !isUndefined(); }
};

struct Pool008BDE60
{
	char m_pad000[0x0c];
	Node008BDE60 **m_new;
	int m_newCount;
	char m_pad014[0x126c - 0x14];
	Node008BDE60 *m_126c;
};
extern "C" char *__identifier("?g_bfmeHolderBU@@3PAUBfmePickWorld1284@@A");
#define Rva008A5380Holder __identifier("?g_bfmeHolderBU@@3PAUBfmePickWorld1284@@A")
#define POOL ((Pool008BDE60 *)Rva008A5380Holder)

class BfmeThingBE
{
public:
	~BfmeThingBE() { m_head->m_50 = 0; m_head->destroy(); }
	static void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }
	Node008BDE60 *m_head;
};
struct Rva0089C860Members
{
	void destroy(void)
	{
		union { void (*raw)(); void (Rva0089C860Members::*member)(); } call;
		call.raw = j_008976e0;
		(this->*call.member)();
	}
};
#include "Rva00899F00Base.h"

#include "Rva008D2130List.h"

void Rva008D2130List::rva008BDE60(BfmeThingBE *incoming, Rva0089C860State *temporary, Rva0089C860State *names)
{
	Node008BDE60 *in = incoming->m_head->m_next;
	Node008BDE60 *inPrev = incoming->m_head;
	Node008BDE60 *cur = m_state->m_head->m_next;
	Node008BDE60 *prev = m_state->m_head;
	while (cur)
	{
		if (cur->m_depth >= 0x4000)
		{
			while (in && in->m_depth < cur->m_depth)
			{
				Node008BDE60 *next = in->m_next;
				inPrev->m_next = next;
				if (next)
					next->m_prev = inPrev;
				prev->m_next = in;
				in->m_prev = prev;
				in->m_next = cur;
				cur->m_prev = in;
				if (!in->m_name.isEmpty())
					((Rva8D0D80Table *)names)->add(&in->m_name, (Rva8D0D80Value *)in);
				prev = in;
				in = inPrev->m_next;
			}
			break;
		}
		if (in && in->m_depth == cur->m_depth && (in->m_5c == cur->m_5c || cur->type() == 18))
		{
			if (((in->isA(13) || in->isA(18) || in->isA(14) || in->isA(15)) && cur->type() == in->type()
				&& in->m_50->m_0c == cur->m_50->m_0c && in->m_50->m_08 == cur->m_50->m_08) || cur->type() == 18)
			{
				Node008BDE60 *next = in->m_next;
				if (!(cur->m_62 & 1))
				{
					cur->m_matrix = in->m_matrix;
					cur->m_color = in->m_color;
				}
				((BfmeWrapper1279 *)this)->bfmeProcess1279(in);
				in = next;
				if (in)
					inPrev = in->m_prev;
			}
			else
			{
				((Rva008C3F10Value *)cur)->cleanup(1);
				((BfmeRing008A0890 *)Rva008A5380Holder)->removeRva008A09D0((BfmeRingRef0890 *)cur);
				((AptAnimationPoolData *)Rva008A5380Holder)->removeFromBIL((BfmeItemHH *)cur);
				((Rva008A0E00Owner *)(Rva008A5380Holder + 0x14))->remove(cur);
				((Rva008A0E00Owner *)(Rva008A5380Holder + 0xa28))->remove(cur);
				if (POOL->m_126c == cur)
				{
					POOL->m_126c->release();
					POOL->m_126c = 0;
				}
				cur->m_50 = in->m_50;
				cur->setType(in->m_flags & 0x3f);
				cur->setDefined(in->m_flags & 0x8000);
				cur->m_matrix = in->m_matrix;
				cur->m_color = in->m_color;
				cur->m_48 = in->m_48;
				in->m_48 = 0;
				if (!cur->m_name.isEmpty())
					((BfmeLookup1279 *)names)->bfmeErase1279(*(BfmeKey1279 *)&cur->m_name);
				cur->m_name = in->m_name;
				if (!in->m_name.isEmpty())
					((Rva8D0D80Table *)names)->add(&in->m_name, (Rva8D0D80Value *)cur);
				POOL->m_new[POOL->m_newCount] = cur;
				POOL->m_new[POOL->m_newCount]->addRef();
				++POOL->m_newCount;
				((BfmeSubmitter1283 *)this)->bfmeRouteNode1282((BfmeNodeDX *)cur, 0);
				Node008BDE60 *old = in;
				in = in->m_next;
				inPrev->m_next = in;
				if (in)
					in->m_prev = inPrev;
				old->m_next = 0;
				old->m_prev = 0;
				old->m_50 = 0;
				((BfmeObj4310 *)old)->bfmeDrop();
			}
			prev = cur;
			cur = cur->m_next;
		}
		else if (in && in->m_depth < cur->m_depth)
		{
			while (in && in->m_depth < cur->m_depth)
			{
				Node008BDE60 *next = in->m_next;
				inPrev->m_next = next;
				if (next)
					next->m_prev = inPrev;
				prev->m_next = in;
				in->m_prev = prev;
				in->m_next = cur;
				cur->m_prev = in;
				if (!in->m_name.isEmpty())
					((Rva8D0D80Table *)names)->add(&in->m_name, (Rva8D0D80Value *)in);
				prev = in;
				in = inPrev->m_next;
			}
		}
		else
		{
			Node008BDE60 *next = cur->m_next;
			if (!cur->isUndefined())
			{
				if (cur->m_4c)
				{
					BfmeLookup1279 *lookup = cur->m_4c->getLookup();
					Rva8D0D80String &key = cur->m_name;
					if (!key.isEmpty() && lookup && (Node008BDE60 *)((BfmeTab1024 *)lookup)->bfmeFind1024((int)&key) == cur)
						lookup->bfmeErase1279(*(BfmeKey1279 *)&key);
				}
				((BfmeObj4310 *)cur)->bfmeDrop();
			}
			cur = next;
		}
	}
	if (in)
	{
		inPrev->m_next = 0;
		prev->m_next = in;
		in->m_prev = prev;
		while (in)
		{
			if (!in->m_name.isEmpty())
				((Rva8D0D80Table *)names)->add(&in->m_name, (Rva8D0D80Value *)in);
			in = in->m_next;
		}
	}
	if (temporary) {
		((Gen0089C880 *)temporary)->handle();
		((Rva0089C860Members *)temporary)->destroy();
		TheBfmeFree(temporary, sizeof(*temporary));
	}
	delete incoming;
}

BfmeThingBE *Rva008D2130List::getState008BD690()
{
	return m_state;
}

void Rva008D2130List::setState008BD6A0(BfmeThingBE *state)
{
	m_state = state;
}

class Rva008BDBB0Child
{
public:
	int m_00;
	int m_04;
};

class Rva008BDBB0Node
{
public:
	void *m_00;
	unsigned int m_04;
	int m_08;
	char m_0c[0x44];
	Rva008BDBB0Child *m_50;
	int m_54;
	Rva008BDBB0Node *m_58;
};

class Rva008BDBB0List
{
public:
	Rva008BDBB0Node *m_00;
};

class BfmeSubF1038
{
public:
	void bfmeAdd1038(int a, int b);

	Rva008BDBB0List *m_00;
};

class BfmeA1236;
class BfmeB1236;

void bfmeGo1236(BfmeA1236 *a, BfmeB1236 *b, void *c);
void bfmeTransform1236(void *a, BfmeB1236 *b, void *c);

class BfmeZero1236
{
public:
	BfmeZero1236();

	void *items[32];
	int count;
};

extern unsigned char g_bfmeExtra1282Flags;

class Rva008BDBB0Pending
{
public:
	void *volatile items[32];
	int count;
};

void BfmeSubF1038::bfmeAdd1038(int a, int b)
{
	void *context = (void *)a;
	Rva008BDBB0Node *node = m_00->m_00->m_58;
	BfmeZero1236 storage;
	Rva008BDBB0Pending &pending = (Rva008BDBB0Pending &)storage;
	void (__cdecl *emit)(void *, BfmeB1236 *, void *);

	if (g_bfmeExtra1282Flags & 4)
		emit = bfmeTransform1236;
	else
		emit = (void (__cdecl *)(void *, BfmeB1236 *, void *))bfmeGo1236;
	while (node)
	{
		if (!((unsigned char)(~(node->m_04 >> 15)) & 1) && (node->m_04 & 0x3f) != 0x13)
		{
			if (node->m_50->m_04 >= 0)
			{
				((Rva008BD5B0 *)&pending)->insert((Rva008BD5B0Item *)node);
				emit(context, (BfmeB1236 *)node, (void *)1);
			}
			else
			{
				while (pending.count > 0 && ((Rva008BDBB0Node *)pending.items[pending.count - 1])->m_50->m_04 < node->m_08)
				{
					emit(context, (BfmeB1236 *)pending.items[pending.count - 1], (void *)-1);
					--pending.count;
				}
				emit(context, (BfmeB1236 *)node, (void *)b);
			}
		}
		node = node->m_58;
	}
	while (pending.count > 0)
	{
		emit(context, (BfmeB1236 *)pending.items[0], (void *)-1);
		for (int i = 0; i < pending.count - 1; ++i)
			pending.items[i] = pending.items[i + 1];
		--pending.count;
	}
}

inline __declspec(noinline) BfmeZero1236::BfmeZero1236() { count = 0; for (int i = 0; i < 32; ++i) items[i] = 0; }

// ?create008BE760@BfmeSubmitter1283@@QAEXHPAXHHHHPAPAVBfmeNodeDX@@PAH@Z
// Retail 0x008BE760, 1162 bytes (ret 0x20). Conversion EXACT modulo the 35
// relocation slots.
//
// Identity: the only caller is BfmeSubmitter1283::bfmeSubmit1283
// in this file. The class
// declaration names this member and fixes the eight-argument thiscall
// signature. Retail returns with ret 0x20 at +0x487 and INT3 padding starts
// at +0x48A.
//
// Apt display-list placement: looks the key/name up (bfmeQuery1279), reuses or
// replaces the existing character, allocates the per-kind record (descriptor
// kinds 5/4/2/10/1/8 -> node kinds 13/14/15/16/12/17), links the node under
// its parent and returns it.
//
// Shape notes the byte gate required:
//  - the real 185-byte BfmeQuery1279::bfmeQuery1279 body must be visible
//    (noinline) so the local frame is 8 bytes;
//  - kind 5 reads the flags word into a local before OR-ing 0x3000000;
//  - kind 2 stores through the typed record local;
//  - `kind = 15;` materialises before the final descriptor store;
//  - the isContainer()/depth pair needs the container pointer in a named
//    local, matching retail's register rotation.
#include "../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?invoke@Rva008AC6B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?go@Rva008A2C60@@QAEXXZ")() throw(...);

extern "C" int memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)

extern void *(*Rva008C5D70Alloc)(unsigned int);
extern void (*TheBfmeFree)(void *, unsigned int);

// EAStringC's shared data block (see game/Libraries/Source/Apt/string/EAString.cpp).
struct BfmeStringData3AF0
{
	unsigned short refCount;
	unsigned short size;
	unsigned short maxSize;
	unsigned short hash;
};

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;	// VA 0x01337A30, defined by Apt.cpp
// Retail 0x012D5298 is ?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A
// (data_rows.csv, Common/Data/Rva012D5298.cpp); g_bfmeDefaultString1284 was only a pin.

#define g_bfmeDefaultString1284 ( *(BfmeStringData3AF0 *)&g_rva012D5298Empty )

// Refcounted Apt string; its const char * setter is the matched 0x0089E680.
class BfmeStrVKI
{
public:
	__forceinline BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
	__forceinline ~BfmeStrVKI()
	{
		BfmeStringData3AF0 *old = m_data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}
	__forceinline BfmeStrVKI &operator=(const BfmeStrVKI &other)
	{
		++other.m_data->refCount;
		BfmeStringData3AF0 *old = m_data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_data = other.m_data;
		return *this;
	}
	__forceinline Bool operator==(const BfmeStrVKI &other) const
	{
		unsigned int size = m_data->size;
		return size == other.m_data->size &&
			(m_data == other.m_data || memcmp((char *)m_data + 8, (char *)other.m_data + 8, size) == 0);
	}
	void __declspec(nothrow) bfmeSetVKI(const char *text);
	BfmeStrVKI(const BfmeStrVKI &other)
	{
		BfmeStringData3AF0 *data = other.m_data;
		m_data = data;
		++data->refCount;
	}

	BfmeStrVKI() : m_data(&g_bfmeDefaultString1284)
	{
		++m_data->refCount;
	}

	BfmeStringData3AF0 *m_data;
};

struct Alloc008BE760
{
	static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }
};

// The per-character record every arm allocates; the fields below are the ones
// this body touches.
struct BfmeNestedBlock1286;
class __declspec(novtable) Rva008BE760Record : public Alloc008BE760
{
public:
	BFME_TABLE_BASE
	virtual void slot0();
	int m_04;
	int m_08;
	union { int *m_descriptor; BfmeNestedBlock1286 *m_nested; };
};

class Gen_008AC620 : public Rva008BE760Record
{
public:
	Gen_008AC620();
	virtual void tableSlot01();
	int m_10;
	int m_14;
	int m_18;
	unsigned int m_1c;
	int m_unmodelled20[4];
};

// The kind-13 record has a 48-byte allocation and a three-entry table at
// VA 01136DD0. Slot 1 uses the 008BD7B0 deleting destructor. The same
// constructor at 008BD2B0 is inlined into the kind-5 descriptor branch.
extern "C" void __identifier("??_GRva008BD7B0SizedDeleting@@UAEPAXI@Z")() throw(...);
class Rva008BD2B0 : public Gen_008AC620
{
public:
	Rva008BD2B0() {}
	BFME_TABLE_SLOT( slot0, Rva008BE760Record, "?invoke@Rva008AC6B0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot01, Rva008BE760Record, "??_GRva008BD7B0SizedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( handle, Rva008BE760Record, "?go@Rva008A2C60@@QAEXXZ" )
};

class BfmeDerived1283 : public Rva008BE760Record
{
public:
	BfmeDerived1283();
	int m_10[3];
	int m_1c;
	int m_20;
};

extern unsigned char flag0133781D;

extern char g_bfmeSpecialBlock1286;
// VA 0x01337874 is the handler slot g_bfmeSlot15VB that bfmeInstallHandlersVB
// fills (data_rows.csv); retail calls it here as free(storage, count).
extern void (*g_bfmeSlot15VB)(void);
extern void (__cdecl *g_bfmeFreeDWF)(void *storage);

struct Rva00891B80Block;
class Rva008AD330
{
    Rva00891B80Block *m_block;
public:
    void release();
};

struct BfmeNestedBlock1286
{
	char m_padding00[0x34];
	void *m_owned34;
	void *m_owned38;
};

extern "C" void __identifier( "?rva008ab8d0@Rva008AB8B0Base@@QAEXXZ" )() throw( ... );

// The base table has one owner. Its deleting slot calls the child
// through 008976E0. The inlined teardown below calls 0089CC70 directly.
extern "C" const char __identifier("??_7Gen_008AB930@@6B@")[];
class __declspec(novtable) BfmeBase1286 : public Rva008BE760Record
{
public:
    BfmeBase1286()
    {
        m_04 = -1;
        m_08 = 0;
        m_descriptor = 0;
        m_child = 0;
        m_padding14 = 0;
    }
    BFME_TABLE_SLOT( slot0, Rva008BE760Record, "?rva008ab8d0@Rva008AB8B0Base@@QAEXXZ" )
    virtual ~BfmeBase1286()
    {
        *(const void **)this = __identifier("??_7Gen_008AB930@@6B@");
        Q4Sub00C9CC70 *child = m_child;
        if (child) {
            child->~Q4Sub00C9CC70();
            TheBfmeFree(child, sizeof(*child));
        }
    }
    BFME_TABLE_SLOT( bfmeBase1286Slot02, Rva008BE760Record, "?go@Rva008A2C60@@QAEXXZ" )
private:
    Q4Sub00C9CC70 *m_child;
    unsigned char m_padding14;
};

class Rva008BE450SizedDeleting : public BfmeBase1286
{
public:
	__declspec(noinline) Rva008BE450SizedDeleting() throw();
	virtual ~Rva008BE450SizedDeleting();

	BfmeStrVKI m_name;
	BfmeStrVKI m_target;
	void *m_special20;
	int m_24;
	int m_bfme28;
	int m_bfme2c;
	int m_bfme30;
	unsigned int m_bfme34;
	int m_bfme38;
	int m_3c;
	int m_bfme40;
	int m_bfme44;
	int m_bfme48;
	int m_bfme4c;
	int m_50;
	int m_54;
	int m_58;
	int m_5c;
	int m_60;
	int m_64;
	Rva008AD330 *volatile m_heapString68;
	int m_6c;
	int m_bfme70;
	unsigned int m_lowBits : 3;
	unsigned int m_globalBit : 1;
	unsigned int m_remainingBits : 28;

};

Rva008BE450SizedDeleting::Rva008BE450SizedDeleting() throw()
{
	m_24 = -1;
	m_bfme28 = 1;
	m_bfme2c = 1;
	m_bfme30 = -1;
	m_bfme38 = 3;
	m_3c = 3;
	m_lowBits = 0;
	m_special20 = 0;
	m_bfme34 = 0xff000000;
	m_bfme40 = 0;
	m_bfme44 = 0;
	m_bfme48 = 0;
	m_bfme4c = 0;
	m_60 = 0;
	m_64 = 0;
	m_heapString68 = 0;
	m_6c = 0;
	m_bfme70 = 0;
	m_globalBit = flag0133781D;
	m_50 = 0;
	m_54 = 0;
	m_58 = 0;
	m_5c = 0;
}

Rva008BE450SizedDeleting::~Rva008BE450SizedDeleting()
{
	Rva008AD330 *heapString = m_heapString68;
	m_24 = 0;
	m_64 = 0;
	m_60 = 0;
	if (heapString != 0) {
		heapString->release();
		::operator delete(heapString);
		m_heapString68 = 0;
	}
	if (m_special20 != 0 && m_special20 != &g_bfmeSpecialBlock1286) {
		((void (__cdecl *)(void *, int))g_bfmeSlot15VB)(m_special20, 2);
		m_special20 = 0;
	}
	if ((m_lowBits & 1) != 0) {
		if (m_nested->m_owned34 != 0)
			g_bfmeFreeDWF(m_nested->m_owned34);
		if (m_nested->m_owned38 != 0)
			g_bfmeFreeDWF(m_nested->m_owned38);
		if (m_nested != 0)
			g_bfmeFreeDWF(m_nested);
	}
}

class Rva008BD2D0 : public Rva008BE760Record
{
public:
	Rva008BD2D0() throw();
	int m_10[2];
};

class Rva008BD2F0 : public Rva008BE760Record
{
public:
	Rva008BD2F0() throw();
	int m_10[2];
};

class Rva008BD310 : public Rva008BE760Record
{
public:
	Rva008BD310() throw();
	int m_10[3];
};

// The descriptor the caller passes: kind word, then the placement values.
struct Rva008BE760Descriptor
{
	int kind;
	int m_04;
	int m_08;
	int m_0c;
	int m_10;
	int m_14;
	int m_18;
	int m_1c;
	int m_20;
	int m_24;
};

class Rva8CD130Value;
class Rva008AD530StringBinding
{
public:
	void resolve(Rva8CD130Value *value);
};

// 0x0089D890 is the landed ledger row ?add@Rva8D0D80Table@@QAEXPAVRva8D0D80String@@PAVRva8D0D80Value@@@Z.
class Rva8D0D80String;
class Rva8D0D80Value;

class BfmeNode1285
{
public:
	// Pinned spelling: ?bfmeSetState1285@BfmeNode1285@@QAEXH@Z at 0x008D3050.
	void bfmeSetState1285(int state);
};

struct Words008BEBF0Six { unsigned words[6]; };
struct Words008BEBF0Eight { unsigned words[8]; };
class BfmeNodeDX
{
public:
	virtual void retain();
	virtual void release();

	Bool isContainer() const
	{
		return ((m_flags & 63) == 13 && !((unsigned char)~(m_flags >> 15) & 1)) ||
			((m_flags & 63) == 18 && !((unsigned char)~(m_flags >> 15) & 1));
	}
		union
	{
		unsigned m_flags;
		struct { unsigned kindBits:6; unsigned spareBits:9; unsigned validBit:1; unsigned highBits:16; };
	};
	int m_key;
	BfmeStrVKI m_name;
		Words008BEBF0Six field10;
	Words008BEBF0Eight field28;
	unsigned field48;
	void finish008B06C0();
	BfmeNodeDX *m_parent;
	Rva008BE760Record *m_record;
	int m_54;
	int m_58;
	int m_depth;
};

struct BfmeContainer1024
{
	int m_00[4];
	Rva8D0D80Table *m_names;
	int m_14;
	int m_depth;
};

class BfmeNestedBE;
class BfmeNodeEA;
struct BfmeQueryData1279
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned int m_capacity;
	char m_text[1];
};

struct BfmeQueryNode1279
{
	void *m_vtable;
	unsigned int m_flags;
	int m_key;
	BfmeQueryData1279 *m_name;
	char m_padding10[0x58 - 0x10];
	BfmeQueryNode1279 *m_next;
};

void bfmeUnlink(BfmeNodeEA *node);

struct Rva008A5380List
{
	int m_00[3];
	BfmeNodeDX **m_items;
	int m_count;
};
// retail 0x013377D8; its one definition is ?g_bfmeHolderBU@@3PAUBfmePickWorld1284@@A
struct BfmePickWorld1284;
extern BfmePickWorld1284 *g_bfmeHolderBU;

void BfmeSubmitter1283::create008BE760(int key, void *descriptorArg, int nameArg, int parentArg,
	int replace, int value, BfmeNodeDX **output, int *created)
{
	BfmeStrVKI *name = (BfmeStrVKI *)nameArg;
	BfmeNodeDX *parent = (BfmeNodeDX *)parentArg;
	BfmeNodeDX *node = 0;
	Bool isNew;

	{
	BfmeNodeDX *found;
	void *previous;
	m_query->bfmeQuery1279((void *)key, nameArg, &previous, (void **)&found);
	if (found)
	{
		if (replace)
			((BfmeWrapper1279 *)this)->bfmeProcess1279(found);
		else if ((unsigned char)~(found->m_flags >> 15) & 1)
		{
			if (name && *name == found->m_name)
			{
				found->m_flags |= 0x8000;
				node = found;
			}
		}
		else
		{
			node = found;
			isNew = false;
			goto done;
		}
	}
	}

	{
		Rva008BE760Record *record = 0;
		isNew = true;
		int kind = 13;
		if (((Rva008BE760Descriptor *)descriptorArg)->kind == 5)
		{
			Rva008BD2B0 *r = new Rva008BD2B0;
			r->m_18 = -1;
			int f = r->m_1c;
			f |= 0x3000000;
			kind = 13;
			r->m_1c = f;
			record = r;
		}
		else if (((Rva008BE760Descriptor *)descriptorArg)->kind == 4)
		{
			BfmeDerived1283 *r = new BfmeDerived1283;
			kind = 14;
			r->m_1c = 0;
			record = r;
		}
		else if (((Rva008BE760Descriptor *)descriptorArg)->kind == 2)
		{
			Rva008BE450SizedDeleting *r = new Rva008BE450SizedDeleting;
			r->m_descriptor = (int *)descriptorArg;
			r->m_24 = ((Rva008BE760Descriptor *)descriptorArg)->m_20;
			r->m_60 = ((Rva008BE760Descriptor *)descriptorArg)->m_24;
			r->m_3c = ((Rva008BE760Descriptor *)descriptorArg)->m_1c;
			r->m_64 = ((Rva008BE760Descriptor *)descriptorArg)->m_18;
			r->m_5c = ((Rva008BE760Descriptor *)descriptorArg)->m_14;
			r->m_50 = ((Rva008BE760Descriptor *)descriptorArg)->m_08;
			r->m_58 = ((Rva008BE760Descriptor *)descriptorArg)->m_10;
			kind = 15;
			r->m_54 = ((Rva008BE760Descriptor *)descriptorArg)->m_0c;
			record = r;
		}
		else if (((Rva008BE760Descriptor *)descriptorArg)->kind == 10)
		{
			Rva008BD2D0 *r = new Rva008BD2D0;
			kind = 16;
			record = r;
		}
		else if (((Rva008BE760Descriptor *)descriptorArg)->kind == 1)
		{
			Rva008BD2F0 *r = new Rva008BD2F0;
			kind = 12;
			record = r;
		}
		else if (((Rva008BE760Descriptor *)descriptorArg)->kind == 8)
		{
			Rva008BD310 *r = new Rva008BD310;
			kind = 17;
			record = r;
		}
		if (parent->isContainer())
		{
			BfmeContainer1024 *container = (BfmeContainer1024 *)parent->m_record;
			record->m_08 = container->m_depth;
		}
		else
			record->m_08 = -1;

		if (!node)
			node = (BfmeNodeDX *)m_query->bfmeCreate1284((void *)key, kind, (int)record);
		else
		{
			if (key != node->m_key)
			{
				bfmeUnlink((BfmeNodeEA *)node);
				m_query->bfmeInsert1279(key, (BfmeNestedBE *)node);
				node->release();
			}
			node->m_record = record;
		}

		if (parent->isContainer())
			node->m_depth = record->m_08;
		else
			node->m_depth = -1;

		if (kind == 13 || kind == 14)
		{
			Rva008A5380List *list = (Rva008A5380List *)((char *)g_bfmeHolderBU);
			list->m_items[list->m_count] = node;
			++((Rva008A5380List *)((char *)g_bfmeHolderBU))->m_count;
			node->retain();
		}
		else if (kind == 15)
		{
			Rva008BE450SizedDeleting *r = (Rva008BE450SizedDeleting *)node->m_record;
			r->m_name = BfmeStrVKI(*(const char **)((char *)r->m_descriptor + 0x34));
			r->m_target = BfmeStrVKI(*(const char **)((char *)r->m_descriptor + 0x38));
			((Rva008AD530StringBinding *)r)->resolve((Rva8CD130Value *)parent);
			r->m_6c = 6;
		}

		if (name)
		{
			node->m_name = *name;
			if (name->m_data != &g_bfmeDefaultString1284)
				((BfmeContainer1024 *)parent->m_record)->m_names->add((Rva8D0D80String *)name, (Rva8D0D80Value *)node);
		}
	}

done:
	parent->retain();
	if (node->m_parent)
		node->m_parent->release();
	node->m_parent = parent;
	node->m_record->m_descriptor = (int *)descriptorArg;
	node->m_record->m_04 = value;
	if (((Rva008BE760Descriptor *)descriptorArg)->kind == 4)
		((BfmeNode1285 *)node)->bfmeSetState1285(1);
	*output = node;
	*created = isNew;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva008BD760UnlinkAfterQuery.cpp.
inline __declspec(noinline) void BfmeQuery1279::bfmeQuery1279(void *key, int name, void **previousResult, void **nodeResult)
{
	BfmeQuery1279 *self = this;
	BfmeQueryNode1279 *node = self->m_root->m_next;
	BfmeQueryNode1279 *namePrevious = self->m_root;

	if (name != 0 && node != 0) {
		do {
			if (((unsigned char)(~(node->m_flags >> 15)) & 1) != 0) {
				BfmeQueryData1279 *wanted = *(BfmeQueryData1279 **)name;
				unsigned int wantedLength = *(const unsigned short *)((const char *)wanted + 2);
				unsigned int nodeLength = *(const unsigned short *)((const char *)node->m_name + 2);
				if (wantedLength == nodeLength &&
					(wanted == node->m_name || memcmp(wanted->m_text, node->m_name->m_text, wantedLength) == 0)) {
					*nodeResult = node;
					*previousResult = namePrevious;
					return;
				}
			}
			namePrevious = node;
			node = node->m_next;
		} while (node != 0);
	}

	node = self->m_root->m_next;
	BfmeQueryNode1279 *keyPrevious = self->m_root;
	while (node != 0 && node->m_key < (int)key) {
		keyPrevious = node;
		node = node->m_next;
	}
	if (node != 0 && node->m_key == (int)key)
		*nodeResult = node;
	else
		*nodeResult = 0;
	*previousResult = keyPrevious;
}

// ?forceBfmeQuery1279BfmeQuery1279@@YAPAXXZ absent-from-retail
void *forceBfmeQuery1279BfmeQuery1279()
{
	void (BfmeQuery1279::*function)(void *key, int name, void **previousResult, void **nodeResult) = &BfmeQuery1279::bfmeQuery1279;
	return *(void **)&function;
}

#include <string.h>

void bfmeUnpackTwoColors1280(float *output, const unsigned int *colors);

// Retail reached these bodies through incremental-link thunks; call the
// thunks directly instead of aliasing a misspelled member name onto them.
extern void d_008cc690();

struct BfmeIterator1285 { void *m_data; unsigned m_extra; };
class BfmeIteratorList1285
{
public:
	BfmeIterator1285 *bfmeFirst1285();
	BfmeIterator1285 *bfmeNext1285(BfmeIterator1285 *);
};

class Rva008CF3C0String;
class Rva008A9B00;
class Rva008CF3C0State
{
public:
	void append(void *, void *, Rva008CF3C0String *, Rva008A9B00 *, int, int, int);
};

struct Rva008AE770Stack {};
extern Rva008AE770Stack Rva008AE770TheStack;

class Value008BEBF0
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual BfmeIteratorList1285 *list();
	union
	{
		unsigned flags;
		struct { unsigned lowBits:15; unsigned validBit:1; unsigned highBits:16; };
	};
};

void BfmeSubmitter1283::bfmeSubmit1283(int nodeArg, int a2, int a3, int a4, int a5, int a6, int a7,
	float *a8, int a9, int a10, int a11, int a12)
{
	typedef void (Rva008CF3C0State::*AppendFn)(void *, void *, Rva008CF3C0String *, Rva008A9B00 *, int, int, int);
	union { void (*fn)(); AppendFn call; } append = { d_008cc690 };
	BfmeNodeDX *a1 = (BfmeNodeDX *)nodeArg;
	float *colors = a8;
	int created = 0;
	void *input = (void *)a3;
	BfmeNodeDX *node = (BfmeNodeDX *)a1;
	if (input) {
		if (!node) {
			BfmeNodeDX *createdNode;
			create008BE760(a2, input, a4, a5, a6, a7, &createdNode, &created);
			node = createdNode;
		}
	}
	if (!node) return;
	if (!node->field48) {
		if (colors) node->field28 = *(Words008BEBF0Eight *)colors;
		if (a9) node->field10 = *(Words008BEBF0Six *)a9;
	}
	if (a10) *(int *)((char *)node->m_record + 0x20) = a10;
	if (node->kindBits == 17 && !((unsigned char)~(node->m_flags >> 15) & 1))
		*(int *)((char *)node->m_record + 0x18) = a11;
	if (created) bfmeRouteNode1282(node, 1);
	if (((node->m_flags & 63) == 13 && !((unsigned char)~(node->m_flags >> 15) & 1)) ||
		((node->m_flags & 63) == 18 && !((unsigned char)~(node->m_flags >> 15) & 1))) {
		Value008BEBF0 *value = (Value008BEBF0 *)a12;
		if (value && value->validBit) {
			a1 = (BfmeNodeDX *)value->list();
			for (BfmeIterator1285 *it = ((BfmeIteratorList1285 *)a1)->bfmeFirst1285();
				it; it = ((BfmeIteratorList1285 *)a1)->bfmeNext1285(it)) {
				if (strcmp((char *)it->m_data + 8, "__proto__") &&
					strcmp((char *)it->m_data + 8, "prototype"))
					(((Rva008CF3C0State *)&Rva008AE770TheStack)->*append.call)(node, 0,
						(Rva008CF3C0String *)it, (Rva008A9B00 *)(it->m_extra & ~1), 1, 1, 0);
			}
		}
		node->finish008B06C0();
	}
}

void BfmeSubmitter1283::bfmeSubmitColors1283(int a1, int a2, int a3, int a4, int a5,
	int a6, int a7, const unsigned int *colors, int a9, int a10, int a11)
{
	float unpacked[8];
	if (colors != 0) {
		bfmeUnpackTwoColors1280(unpacked, colors);
		bfmeSubmit1283(a1, a2, a3, a4, a5, a6, a7, unpacked, a9, a10, a11, 0);
	} else {
		bfmeSubmit1283(a1, a2, a3, a4, a5, a6, a7, 0, a9, a10, a11, 0);
	}
}

struct BfmeLookupLevel1288
{
	char m_padding00[0x18];
	void **m_entries;
};

struct BfmeLookupMiddle1288
{
	char m_padding00[0x04];
	BfmeLookupLevel1288 *m_level;
};

struct BfmeLookupOuter1288
{
	char m_padding00[0x0c];
	BfmeLookupMiddle1288 *m_middle;
};

struct BfmeContext1288
{
	char m_padding00[0x50];
	BfmeLookupOuter1288 *m_lookup;
};

struct BfmeDescriptor1288
{
	unsigned int m_flags;
	int m_value04;
	int m_index08;
	char m_values0c[0x18];
	unsigned int m_colors24[2];
	int m_value2c;
	const char *m_string30;
	int m_value34;
	void *m_value38;
};

void BfmeSubmitter1283::rva008BEF00(BfmeDescriptor1288 *descriptor,
	BfmeContext1288 *context)
{
	unsigned int flags = descriptor->m_flags;
	if ((flags & 2) != 0) {
		void *selected = context->m_lookup->m_middle->m_level->m_entries[descriptor->m_index08];
		BfmeStrVKI name;
		BfmeStrVKI *nameArgument = 0;
		if ((descriptor->m_flags & 0x20) != 0) {
			name = BfmeStrVKI(descriptor->m_string30);
			nameArgument = &name;
		}

		bfmeSubmitColors1283(0, descriptor->m_value04, (int)selected, (int)nameArgument,
			(int)context, 0, descriptor->m_value34,
			(descriptor->m_flags & 8) != 0 ? descriptor->m_colors24 : 0,
			(descriptor->m_flags & 4) != 0 ? (int)descriptor->m_values0c : 0,
			(int)(descriptor->m_flags & 0x80 ? descriptor->m_value38 : 0), descriptor->m_value2c);
		return;
	}

	if ((flags & 1) != 0) {
		void *previousResult;
		void *nodeResult;
		m_query->bfmeQuery1279((void *)descriptor->m_value04, 0, &previousResult, &nodeResult);
		bfmeSubmitColors1283((int)nodeResult, 0, 0, 0, (int)context, 0, -1,
			(flags & 8) != 0 ? descriptor->m_colors24 : 0,
			(flags & 4) != 0 ? (int)descriptor->m_values0c : 0,
			(int)(flags & 0x80 ? descriptor->m_value38 : 0), descriptor->m_value2c);
	}
}

BfmeNestedBE *BfmeQuery1279::bfmeInsert1279(int value, BfmeNestedBE *node)
{
	void *previousValue;
	void *other;
	bfmeQuery1279((void *)value, 0, &previousValue, &other);
	BfmeNestedBE *previous = (BfmeNestedBE *)previousValue;
	node->m_next = previous->m_next;
	node->m_prev = previous;
	node->bfmeLinked1284();
	if (node->m_next)
		node->m_next->m_prev = node;
	node->m_prev->m_next = node;
	node->m_bfme08 = value;
	return node;
}
