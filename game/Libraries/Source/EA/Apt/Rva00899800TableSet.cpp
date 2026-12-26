// ?rva00899800@@YAPAVAptValue@@PAXH@Z
// Retail 0x00899800 (748 B): Apt native (name, value) that erases or stores the name in the lazily built table at 0x01337A28.
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include "../../../../GameEngine/Include/Common/ScalarTypes/UnsignedInt.h"
typedef unsigned char Bool;

struct Rva008D2A30Node
{
	void *m_vtable;
	UnsignedInt m_flags;
	union
	{
		Rva008D2A30Node *m_next;
		Bool m_value;
	};
};

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	Rva008D2A30Node **m_items;

	__forceinline void addPooled(Rva008D2A30Node *node)
	{
		int &count = m_count;
		if (count >= m_capacity)
			node->m_flags &= 0xbfffffff;
		else
		{
			m_items[count] = node;
			count++;
		}
	}
};

// Retail's pooled-node head is the global at 0x013387D4,
// ?g_rva008D2A80@@3PAVRva008D2A80@@A, defined by Rva008D2A80Link.cpp.
class Rva008D2A80;
extern Rva008D2A80 *g_rva008D2A80;
extern Rva00899560Pool *g_rva01337810GcRoots;
extern void *(__cdecl *Rva008C5D70Alloc)(UnsignedInt bytes);

class AptValue
{
public:
	Bool isUndefined() const
	{
		return ((m_flags >> 15) & 1) == 0;
	}
	Bool isString() const
	{
		UnsignedInt type = m_flags & 0x3f;
		return (type == 1 || type == 42) && !isUndefined();
	}

	void *m_vtable;
	union
	{
		UnsignedInt m_flags;
		struct
		{
			UnsignedInt m_type : 6;
			UnsignedInt m_bits : 9;
			UnsignedInt m_pooled : 1;
		};
	};
	void *m_payload08;
	char m_padding0c[0x14];
	AptValue *m_indirect;

};

// Retail's object at 0x01338748 is the Apt stack, defined by Rva00C6DCC0StaticInit.cpp
// as `struct Rva008AE770Stack` and exported as ?Rva008AE770TheStack@@3U....  MSVC 7.1
// mangles a global's class type 3V for `class` but 3U for `struct`; only the leading
// int (the stack depth) is read here, so the rest of the layout stays out of this TU.
struct Rva008AE770Stack
{
	int count;
	int m_rva0133874C;
	AptValue** m_rva01338750;
};
extern struct Rva008AE770Stack Rva008AE770TheStack;
extern void *g_Rva01337A28Index;
class BfmeS1238;
extern int Rva00898D20Get();
extern BfmeS1238 *Rva00898D40At(void *unused, int index);
extern void __cdecl bfmeAppend(int, int, int);
extern "C" void (*TheBfmeFree)(void *, UnsignedInt);
extern "C" const char __identifier("??_7Rva00899560Value@@6B@")[];
// 0x01135D68 is the compiler-emitted vftable COMDAT of Rva00899560Value; the stand-in name resolved nothing.
// 0x011360A8 is Rva008995E0Value's vftable, emitted as a COMDAT by
// Rva008995E0AptBoolValueCtor.cpp; the stand-in name declared here resolved
// nothing.  __identifier spells the compiler-emitted symbol, and the array
// type keeps the decay-to-pointer that retail's `mov dword ptr [eax], imm32`
// needs (a plain int declaration would load the vftable's first slot instead).
extern "C" const char __identifier("??_7Rva008995E0Value@@6B@")[];

struct BfmeStateNode
{
	virtual void retain();
	virtual void release();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual Bool slot05();
};

// Retail unwind state 0 pushes 16 and the allocation, then calls the 0x008976D0 thunk.
struct Gen_uws16_008976d0
{
	static void operator delete(void *object, unsigned int bytes);
};

// The sized delete at 0x008976D0 is the import jump that imports_000.cpp owns.
#pragma comment(linker, "/alternatename:??3Gen_uws16_008976d0@@SAXPAXI@Z=?ji_008976d0@@YAXXZ")
class Rva0089C860State : public Gen_uws16_008976d0
{
public:
	Rva0089C860State *initialize(int value);
	~Rva0089C860State();
	static void *operator new(unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}
	int m_value;
	int m_flags;
	BfmeStateNode *m_node;
	int m_tail;
};
// Retail calls initialize() from an inlined constructor. That wrapper gets a name
// of its own, so that its copy does not claim ??0Rva0089C860State (0x0089C860).
// ??0Rva0089C860StateNew@@QAE@H@Z absent-from-retail
class Rva0089C860StateNew : public Gen_uws16_008976d0
{
public:
	Rva0089C860StateNew(int value) { reinterpret_cast<Rva0089C860State *>(this)->initialize(value); }
	static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	int m_words[4];
};

struct BfmeKey1279;
class BfmeLookup1279
{
public:
	void bfmeErase1279(BfmeKey1279 &key);
};

class Rva8D0D80String;
class Rva8D0D80Value;
class Rva8D0D80Table
{
public:
	void add(Rva8D0D80String *name, Rva8D0D80Value *value);
};

struct Rva00899800Boolean
{
	void *m_vtable;
	UnsignedInt m_flags;
	union
	{
		Rva00899800Boolean *m_next;
		Bool m_value;
	};

	__forceinline static Rva00899800Boolean *createFalse()
	{
		Rva00899800Boolean *object =
			(Rva00899800Boolean *)g_rva008D2A80;
		if (object != 0)
		{
			g_rva008D2A80 = (Rva008D2A80 *)object->m_next;
			g_rva01337810GcRoots->addPooled((Rva008D2A30Node *)object);
			object->m_value = 0;
			return object;
		}

		object = (Rva00899800Boolean *)Rva008C5D70Alloc(12);
		if (object != 0)
		{
			object->m_vtable = (void *)__identifier("??_7Rva00899560Value@@6B@");
			object->m_flags = (object->m_flags & 0xf0008005) | 0x40008005;
			g_rva01337810GcRoots->addPooled((Rva008D2A30Node *)object);
			object->m_vtable = (void *)__identifier("??_7Rva008995E0Value@@6B@");
			object->m_value = 0;
			return object;
		}

		return 0;
	}

	__forceinline static Rva00899800Boolean *createTrue()
	{
		Rva00899800Boolean *object =
			(Rva00899800Boolean *)g_rva008D2A80;
		if (object != 0)
		{
			g_rva008D2A80 = (Rva008D2A80 *)object->m_next;
			g_rva01337810GcRoots->addPooled((Rva008D2A30Node *)object);
			object->m_value = 1;
			return object;
		}

		object = (Rva00899800Boolean *)Rva008C5D70Alloc(12);
		if (object != 0)
		{
			UnsignedInt flags =
				(object->m_flags & 0xf0008005) | 0x40008005;
			object->m_vtable = (void *)__identifier("??_7Rva00899560Value@@6B@");
			object->m_flags = flags;
			g_rva01337810GcRoots->addPooled((Rva008D2A30Node *)object);
			object->m_vtable = (void *)__identifier("??_7Rva008995E0Value@@6B@");
			object->m_value = 1;
			return object;
		}

		return 0;
	}
};

AptValue *rva00899800(void *, int argc)
{
	if (argc != 2)
		return (AptValue *)Rva00899800Boolean::createFalse();

	AptValue *top = Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.count - 1];
	if (!(top->m_flags & 0x8000) || !top->isString())
		return (AptValue *)Rva00899800Boolean::createFalse();

	Rva0089C860State *table = (Rva0089C860State *)g_Rva01337A28Index;
	AptValue *under = Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.count - 2];
	if (table == 0)
	{
		g_Rva01337A28Index = (Rva0089C860State *)new Rva0089C860StateNew(8);
		bfmeAppend((int)g_Rva01337A28Index, (int)&Rva00898D20Get,
			(int)&Rva00898D40At);
		table = (Rva0089C860State *)g_Rva01337A28Index;
	}

	if (under->m_type == 3)
	{
		AptValue *key = top;
		if (key->m_type != 1)
			key = key->m_indirect;
		((BfmeLookup1279 *)table)->bfmeErase1279(
			*(BfmeKey1279 *)&key->m_payload08);
	}
	else
	{
		AptValue *key = top;
		if (key->m_type != 1)
			key = key->m_indirect;
		((Rva8D0D80Table *)table)->add(
			(Rva8D0D80String *)&key->m_payload08,
			(Rva8D0D80Value *)under);
	}

	return (AptValue *)Rva00899800Boolean::createTrue();
}
