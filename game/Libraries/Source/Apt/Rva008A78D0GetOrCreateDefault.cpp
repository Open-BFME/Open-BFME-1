// ?bfmeGetOrCreateDefault@Rva008A78D0Owner@@QAEPAXHPAPAX@Z
// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Address-derived owner; constructor and sized-delete identities are pinned independently.

void *Rva00897640(unsigned int bytes);
extern void *(*Rva008C5D70Alloc)(unsigned int bytes);

class Rva008A78D0VBase
{
public:
	virtual void bfmeNotify();
};

class Rva00897670HeaderedDelete
{
public:
	static void operator delete(void *memory, unsigned int bytes);
};

class Rva00899FC0 : public Rva00897670HeaderedDelete
{
public:
	// Retail 0x00897640 is ??2Rva00899FC0@@SAPAXI@Z; the retail-exact copy is emitted by
	// Rva008B4DA0CandidateLookup.cpp, so this unit only declares it (a thin wrapper here
	// was a non-retail 5-byte COMDAT).
	static void *operator new(unsigned int n);

	__declspec(noinline) Rva00899FC0(int callback);

	void *m_bfmeVfptr;
	unsigned m_bfmeFlags;
	char m_bfmePad[0x18];
	int m_bfmeCallback;
};

extern "C" int __cdecl strcmp(const char *a, const char *b);
#pragma intrinsic(strcmp)

extern Rva00899FC0 *g_rva01337abc;
extern void d_008a62a0();
// d_008a62a0 is retail 0x008A62A0, matched as aptCallbackString008A62A0.
#pragma comment(linker, "/alternatename:?d_008a62a0@@YAXXZ=?aptCallbackString008A62A0@@YAPAVRva008A9B00@@PAVKeyValuePairs00898D80@@H@Z")

struct Rva00891B80Block
{
	unsigned short m_ref;
};

// Retail 0x012D5298 is ?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A
// (data_rows.csv, Common/Data/Rva012D5298.cpp); g_default012D5298 was only a pin.
class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
#define g_default012D5298 ( *(Rva00891B80Block *)&g_rva012D5298Empty )

class BfmeStrVKK
{
public:
	void bfmeTruncVKK(unsigned n);
};

class Rva008A9B00
{
public:
	Rva008A9B00();

	void *operator new(unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}
	static void operator delete(void *memory, unsigned int bytes);

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

	void *m_vptr;
	unsigned m_flags;
	Rva00891B80Block *m_block;
	Rva008A9B00 *m_next;
};

struct Rva00899560Pool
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

extern Rva00899560Pool *g_rva01337810GcRoots;
// The Apt global node free list at 0x01338478, defined once by
// game/GameEngine/Source/Common/Data/Rva01338478.cpp.  This body keeps its own
// view of a node (Rva008A9B00) and reaches the next link through it.
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;
static __forceinline Rva008A9B00 *&rva01338478FreeHead() {
	return *(Rva008A9B00 **)&g_rva01338478NodeHead;
}

class Rva008B2EA0Node
{
public:
	void append(void *node);
};

class Rva008A78D0Owner
{
public:
	void *bfmeGetOrCreateDefault(int unused, void **arg2);

	char m_pad0[0x20];
	void *m_slot20;
	void *m_slot24;
};

void *Rva008A78D0Owner::bfmeGetOrCreateDefault(int unused, void **arg2)
{
	if (strcmp((const char *)*arg2 + 8, "message") == 0)
	{
		Rva008A9B00 *obj = rva01338478FreeHead();

		if (obj != 0)
		{
			rva01338478FreeHead() = obj->m_next;
			g_rva01337810GcRoots->addOrClear(obj);

			if (obj->m_block != &g_default012D5298)
				((BfmeStrVKK *)&obj->m_block)->bfmeTruncVKK(0);
		}
		else
		{
			obj = new Rva008A9B00();
		}

		void *arg = (char *)m_slot20 + 8;
		((Rva008B2EA0Node *)obj)->append(arg);

		return obj;
	}

	if (strcmp((const char *)*arg2 + 8, "name") == 0)
	{
		Rva008A9B00 *obj = rva01338478FreeHead();

		if (obj != 0)
		{
			rva01338478FreeHead() = obj->m_next;
			g_rva01337810GcRoots->addOrClear(obj);

			if (obj->m_block != &g_default012D5298)
				((BfmeStrVKK *)&obj->m_block)->bfmeTruncVKK(0);
		}
		else
		{
			obj = new Rva008A9B00();
		}

		void *arg = (char *)m_slot24 + 8;
		((Rva008B2EA0Node *)obj)->append(arg);

		return obj;
	}

	if (strcmp((const char *)*arg2 + 8, "toString") == 0)
	{
		if (g_rva01337abc == 0)
		{
			g_rva01337abc = new Rva00899FC0((int)d_008a62a0);
			g_rva01337abc->m_bfmeFlags = (g_rva01337abc->m_bfmeFlags & 0xffffc07f) | 0x40;
			((Rva008A78D0VBase *)g_rva01337abc)->bfmeNotify();
		}

		return g_rva01337abc;
	}

	return 0;
}
