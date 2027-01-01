// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

struct Rva00891B80Block
{
	unsigned short m_ref;
};

// The shared empty EA string block at 0x012D5298 is defined once, with its
// proven type, in game/GameEngine/Source/Common/Data/Rva012D5298.cpp.  It is
// named here through a file-local view cast at each use so the DIR32 target is
// the one retail address.
class EAStringC
{
public:
	class StringDataC;
};

extern EAStringC::StringDataC g_rva012D5298Empty;

static inline Rva00891B80Block *rva012D5298Block()
{
	return (Rva00891B80Block *)&g_rva012D5298Empty;
}

struct Rva00891B80Pool
{
	void *m_unused;
	void (__cdecl *free)(void *);
};

struct BfmeStringPool3AF0;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
extern void *(*Rva008C5D70Alloc)(unsigned int bytes);

class BfmeUtf8String008A01F0
{
public:
	BfmeUtf8String008A01F0()
	{
		m_block = rva012D5298Block();
		++rva012D5298Block()->m_ref;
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

class BfmeE1233;

class Rva8CD130String;

class Rva8CD130Value
{
public:
	void getName(Rva8CD130String *a);
};

class AptString
{
public:
	__declspec(nothrow) AptString();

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
	AptString *m_next;
};

struct BfmeRegistryKind1
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline void addOrClear(AptString *obj)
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
extern Rva00899560Pool *g_rva01337810GcRoots;

struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;

AptString *rva008AAFD0Make(BfmeE1233 *src)
{
	BfmeUtf8String008A01F0 local;
	((Rva8CD130Value *)src)->getName((Rva8CD130String *)&local);
	local.map();

	AptString *obj = (*(AptString **)&g_rva01338478NodeHead);
	if (obj)
	{
		(*(AptString **)&g_rva01338478NodeHead) = obj->m_next;
		((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(obj);
		if (obj->m_block != rva012D5298Block())
			((BfmeStrVKK *)&obj->m_block)->bfmeTruncVKK(0);
	}
	else
	{
		AptString *fresh = new AptString();
		obj = fresh;
	}

	++local.m_block->m_ref;
	Rva00891B80Block *outgoing = obj->m_block;
	if (--outgoing->m_ref == 0)
		(*(Rva00891B80Pool **)&g_rva01337A30AllocPair)->free(outgoing);
	obj->m_block = local.m_block;
	return obj;
}
