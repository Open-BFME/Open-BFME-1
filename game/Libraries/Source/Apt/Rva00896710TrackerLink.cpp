// cl: /O2 /DNDEBUG /DWIN32 /MD /EHsc
// Body at 0x00896710 (871 bytes, __thiscall) on the tracker at 0x013377F8. For
// every loaded movie waiting in the tracker's vector it looks for the values in
// the chain that wait for that movie, creates the movie's instance in each one,
// reports it, and in the end empties the vector.
// Structure after AptLinker::rva006D17F0 in Open-BFME-2 (Bfme5ThirtyFour.cpp).
// As in Rva00893020KeyPairChecks.cpp, begin() and end() take raw pointers from a
// two-pointer range that every call builds again.

extern "C" char *strcpy(char *destination, const char *source);
#pragma intrinsic(strcpy)

extern void(__cdecl *TheBfmeFree)(void *p, unsigned int bytes);
extern void *(*Rva008C5D70Alloc)(unsigned int bytes);
extern int g_bfme1017I;
extern int g_rva00891FA0Ready;
extern int g_rva00891FA0Value;
unsigned int AptGetSwfVersion();

struct BfmeStringData3AF0
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
	char m_data[1];
};

// The loaded movie; its matched destructor is at 0x00895260.
class BfmeDropObjectA
{
public:
	~BfmeDropObjectA(void);
	static void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }
	int increment(void) { return ++m_refCount; }
	int decrement(void) { return --m_refCount; }

	int m_refCount;
	BfmeStringData3AF0 *m_name; // +0x04
	int m_kind;
	void *m_argument;
	void *m_object;
	void *m_buffer;
};

// The two counted handles have the same shape; retail reaches them through
// different matched bodies.
class BfmeHolderDB
{
public:
	BfmeHolderDB(const BfmeHolderDB &other) : m_ptr(other.m_ptr)
	{
		if (m_ptr)
			m_ptr->increment();
	}
	~BfmeHolderDB(void)
	{
		if (m_ptr && m_ptr->decrement() == 0)
			delete m_ptr;
	}

	BfmeDropObjectA *m_ptr;
};

class Rva008A2BA0Handle
{
public:
	Rva008A2BA0Handle(BfmeDropObjectA *object) : m_ptr(object)
	{
		if (m_ptr)
			m_ptr->increment();
	}
	Rva008A2BA0Handle(const Rva008A2BA0Handle &other) : m_ptr(other.m_ptr)
	{
		if (m_ptr)
			m_ptr->increment();
	}
	~Rva008A2BA0Handle(void)
	{
		if (m_ptr && m_ptr->decrement() == 0)
			delete m_ptr;
	}

	BfmeDropObjectA *m_ptr;
};

// The movie's instance (constructor 0x008A2BA0).
class Rva008A2C80
{
public:
	Rva008A2C80(Rva008A2BA0Handle movie);
	static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }

	char m_unmodelled00[0x18];
	int m_field18;
	unsigned int m_field1C;
	char m_unmodelled20[0x18];
};

class Gen_008A12A0
{
public:
	int bfmeDigit(void) const;
};

class Rva00892360
{
public:
	static void store(int value);
};

class BfmeNode1236
{
public:
	void bfmeActivate1236(void);
};

// The character instance a waiting value belongs to.
class Rva008C3F10Value
{
public:
	void cleanup(char mode);
	void setKind(int kind) { m_flags = (m_flags & ~0x3F) | kind; }
	void setDefined(void) { m_flags |= 0x8000; }

	int m_field00;
	unsigned int m_flags; // +0x04: kind in the low six bits, 0x8000 = defined
	int m_field08;
	char *m_name; // +0x0C
	char m_unmodelled10[0x40];
	Rva008A2C80 *m_instance; // +0x50
};

// A value that waits for a movie; its matched getter is at 0x00895650.
class Gen_00895650
{
public:
	BfmeHolderDB bfmeGet(void) const;
	static void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }
	int increment(void) { return ++m_refCount; }
	int decrement(void) { return --m_refCount; }

	int m_refCount;
	Rva008A2BA0Handle m_movie;     // +0x04
	Rva008C3F10Value *m_character; // +0x08
	unsigned char m_state;         // +0x0C
};

class Rva00896710ValueHandle
{
public:
	Rva00896710ValueHandle(Gen_00895650 *value) : m_ptr(value)
	{
		if (m_ptr)
			m_ptr->increment();
	}
	~Rva00896710ValueHandle(void)
	{
		if (m_ptr && m_ptr->decrement() == 0)
			delete m_ptr;
	}

	Gen_00895650 *m_ptr;
};

struct Rva00896710Node
{
	Gen_00895650 *m_value;
	Rva00896710Node *m_next;
};

class Rva00893030Manager
{
public:
	void Rva008965B0(void);
};
extern Rva00893030Manager *g_rva00893030Manager;

class Gen_uw_00893e70
{
public:
	bool Rva00892FD0(int first, int second);
	void Rva00895340(void);
};
extern Gen_uw_00893e70 *g_rva013377F0;

class Rva008A1940Queue
{
public:
	void flush(void);
};
extern struct BfmePickWorld1284 *g_bfmeHolderBU;

class Rva008947A0Elem
{
public:
	Rva008947A0Elem(void);
	~Rva008947A0Elem(void);
	int m_value;
};

// The same 20-byte vector under the names of its matched destructor
// (0x00893E00) and swap (0x00895F30).
class Gen_t_00894a10_p12cd
{
public:
	Gen_t_00894a10_p12cd(void) : m_count(0), m_capacity(0), m_data(m_inline) {}
	~Gen_t_00894a10_p12cd(void);

	int m_count;
	int m_capacity;
	Rva008947A0Elem *m_data;
	Rva008947A0Elem m_inline[2];
};

struct Rva00896710Range
{
	Rva00896710Range(BfmeDropObjectA **first, BfmeDropObjectA **last) : m_first(first), m_last(last) {}
	BfmeDropObjectA **begin(void) const { return m_first; }
	BfmeDropObjectA **end(void) const { return m_last; }

	BfmeDropObjectA **m_first;
	BfmeDropObjectA **m_last;
};

class BfmeDropObjectAVector
{
public:
	void swap(BfmeDropObjectAVector &other);
	int size(void) const { return m_count; }
	BfmeDropObjectA **begin(void) { return range().begin(); }
	BfmeDropObjectA **end(void) { return range().end(); }

private:
	Rva00896710Range range(void) { return Rva00896710Range(m_data, m_data + m_count); }

	int m_count;
	int m_capacity;
	BfmeDropObjectA **m_data;
	BfmeDropObjectA *m_inline[2];
};

struct Rva00891FA0Record
{
	int m_value;
	char m_kind;
	char m_text[255];
};
extern void (__cdecl *g_bfmeSlot05VB)(void);

// Host callback at 0x01337854: movie name, character name.
extern void(__cdecl *g_Va01337854)(char *movie, char *character);

class BfmeTracker4310
{
public:
	void rva00896710(void);

private:
	Rva00896710Node *m_chain;        // +0x00
	BfmeDropObjectAVector m_pending; // +0x04
};

void BfmeTracker4310::rva00896710(void)
{
	g_rva00893030Manager->Rva008965B0();
	if (g_bfme1017I && !g_rva013377F0->Rva00892FD0(3, 2))
		return;

	int pendingCount = m_pending.size();
	for (BfmeDropObjectA **it = m_pending.begin(); it != m_pending.end(); ++it)
	{
		Rva008A2BA0Handle movie(*it);
		for (Rva00896710Node *node = m_chain; node; node = node->m_next)
		{
			Rva00896710ValueHandle owner(node->m_value);
			Gen_00895650 *value = owner.m_ptr;
			if (value->bfmeGet().m_ptr == movie.m_ptr && value->m_state == 0)
			{
				Rva008A2C80 *instance = new Rva008A2C80(movie);
				Rva008C3F10Value *character = value->m_character;
				if (AptGetSwfVersion() == 0)
					Rva00892360::store(((Gen_008A12A0 *)instance)->bfmeDigit());
				character->cleanup(1);
				character->setKind(0x12);
				character->m_instance = instance;
				character->setDefined();
				character->m_instance->m_field18 = -1;
				character->m_instance->m_field1C |= 0x1000000;
				((BfmeNode1236 *)character)->bfmeActivate1236();
				value->m_state = 1;
				if (g_Va01337854)
					g_Va01337854(movie.m_ptr->m_name->m_data, character->m_name + 8);
				if (g_rva00891FA0Ready)
				{
					int length = movie.m_ptr->m_name->m_length;
					Rva00891FA0Record record;
					record.m_value = g_rva00891FA0Value;
					record.m_kind = 6;
					strcpy(record.m_text, movie.m_ptr->m_name->m_data);
					((void (__cdecl *)(const void *, int))g_bfmeSlot05VB)(&record, length + 6);
				}
			}
		}
	}

	if (g_bfme1017I)
		g_rva013377F0->Rva00895340();
	if (pendingCount > 0)
	{
		Gen_t_00894a10_p12cd finished;
		m_pending.swap((BfmeDropObjectAVector &)finished);
		((Rva008A1940Queue *)g_bfmeHolderBU)->flush();
	}
}

// Globals this unit owns, read from the retail image.
// retail 0x01337854: callback pointer in zero-initialised data
extern "C" unsigned int __identifier("?g_Va01337854@@3P6AXPAD0@ZA") = 0;
