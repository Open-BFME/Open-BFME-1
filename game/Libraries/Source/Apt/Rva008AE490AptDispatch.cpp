// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

struct Rva008AE600StringData
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct Rva008AE600StringPool
{
	void *m_unused;
	void (__cdecl *free)(void *);
};

struct BfmeStringPool3AF0;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

// 0x012D5298: the shared empty EA string block, defined once in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp.  This TU keeps its own
// view of the block above and casts to it at the use, so the emitted reference
// is that one symbol.
class EAStringC
{
public:
	class StringDataC;
};

extern EAStringC::StringDataC g_rva012D5298Empty;

class Rva8CD130String
{
public:
	Rva8CD130String()
	{
		Rva008AE600StringData *block = (Rva008AE600StringData *)&g_rva012D5298Empty;
		++block->m_refCount;
		m_data = block;
	}

	Rva8CD130String(const Rva8CD130String &other)
	{
		m_data = other.m_data;
		++m_data->m_refCount;
	}

	~Rva8CD130String()
	{
		Rva008AE600StringData *data = m_data;
		if (--data->m_refCount == 0)
			(*(Rva008AE600StringPool **)&g_rva01337A30AllocPair)->free(data);
	}

	Rva8CD130String &operator=(const Rva8CD130String &other)
	{
		++other.m_data->m_refCount;
		Rva008AE600StringData *old = m_data;
		if (--old->m_refCount == 0)
			(*(Rva008AE600StringPool **)&g_rva01337A30AllocPair)->free(old);
		m_data = other.m_data;
		return *this;
	}

	Rva008AE600StringData *m_data;
};

class AptValue
{
public:
	int toInteger() const;
};

class Rva8CD130Value : public AptValue
{
	public:
	void getName(Rva8CD130String *name);
};

class BfmeSubmitter1283
{
	public:
	void bfmeSubmit1283(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
		float *colors, int a9, int a10, int a11, int zero);
};

struct Rva008AE490SubmitContainer
{
	char m_padding00[0x24];
	BfmeSubmitter1283 m_submitter;
};

struct Rva008AE490Context
{
	char m_padding00[0x50];
	Rva008AE490SubmitContainer *m_submitContainer;
};

class BfmeNode1220
{
public:
	int bfmeTest1220(int *value, int zero);
};

// retail global 0x013377D8 (defined in BfmePicker1284.cpp); this TU sees it
// through the members it touches.
struct BfmePickWorld1284
{
	void rva008A18C0();
};

struct BfmeLookupString008ACCF0;
struct BfmeLookupObject008ACCF0;
// Root scratch: typed calls through existing generated ILT/body rows; no
// helper identity or new pin is claimed.
// Retail 0x008ACCF0 (BfmeLookup008ACCF0.cpp), called directly.
int bfmeLookup008ACCF0(BfmeLookupObject008ACCF0 *object, BfmeLookupString008ACCF0 *key, unsigned char include);
extern void d_008a18c0(void);

struct Rva008AE770Stack
{
	int m_count;
	int m_rva0133874C;
	Rva8CD130Value** m_rva01338750;
};
extern Rva008AE770Stack Rva008AE770TheStack;
extern AptValue *g_bfmeFallbackDB;
extern BfmePickWorld1284 *g_bfmeHolderBU;

int rva008AE490(void *context, int value)
{
	Rva8CD130Value *top = Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 1];
	Rva8CD130Value *third = Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 3];
	Rva8CD130Value *fourth;
	Rva8CD130Value *second = Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 2];
	if (value >= 4)
		fourth = Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 4];
	else
		fourth = 0;
	Rva8CD130String name;
	top->getName(&name);
	int lookup;
	lookup = bfmeLookup008ACCF0((BfmeLookupObject008ACCF0 *)context,
		(BfmeLookupString008ACCF0 *)&name, 1);
	if (lookup != 0)
	{
		Rva8CD130String secondName;
		second->getName(&secondName);
		Rva008AE490SubmitContainer *submitContainer =
			reinterpret_cast<Rva008AE490Context *>(context)->m_submitContainer;
		submitContainer->m_submitter.bfmeSubmit1283(
			0, third->toInteger() + 0x4000, lookup,
			reinterpret_cast<int>(&secondName), reinterpret_cast<int>(context), 1, -1,
			0, 0, 0, 0, reinterpret_cast<int>(fourth));
		{
			typedef void (BfmePickWorld1284::*HolderThunk)();
			union
			{
				void (*raw)(void);
				HolderThunk member;
			} thunk;
			thunk.raw = d_008a18c0;
			(g_bfmeHolderBU->*thunk.member)();
		}
		int result = reinterpret_cast<BfmeNode1220 *>(context)->bfmeTest1220(
			reinterpret_cast<int *>(&secondName), 0);
		return result;
	}
	return reinterpret_cast<int>(g_bfmeFallbackDB);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_008a18c0@@YAXXZ=?clear@Rva008A18C0Holder@@QAEXXZ")
