// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// RVA 0x008B0B00 and 0x008B0CF0. Retail offsets; no semantic class identity asserted.
//
// The getters that go with aptApplyRecord008B09A0 (0x008B09A0): each hands out a
// new Apt value holding a copy of the owner's text record, and first creates the
// record with default settings when the owner has none.

// 0x013379BC: the Apt undefined-value sentinel, defined as AptValue* in
// Bfme5AppendFallback8CAFF0.cpp.
class AptValue;
extern AptValue *g_bfmeFallbackDB;

// 0x01337A30: the Apt string pool; slot 1 releases a block.
struct BfmeStringPool3AF0 { void *m_unused; void (__cdecl *free)(void *); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);
class BfmeItemDX;
void __cdecl bfmePush(BfmeItemDX *);

struct BfmeHdrVKI
{
	unsigned short m_bfme00;
	unsigned short m_bfme02;
	unsigned short m_bfme04;
	unsigned short m_bfme06;
};

class BfmeStrVKI
{
public:
	void bfmeSetVKI(const char *text);
	BfmeHdrVKI *m_bfme00;
};

class EAStringC
{
public:
	EAStringC(const char *text) { ((BfmeStrVKI *)this)->bfmeSetVKI(text); }
	~EAStringC()
	{
		BfmeHdrVKI *data = m_block;
		if (--data->m_bfme00 == 0)
			g_rva01337A30AllocPair->free(data);
	}
	__forceinline EAStringC &operator=(const EAStringC &other)
	{
		++other.m_block->m_bfme00;
		BfmeHdrVKI *old = m_block;
		if (--old->m_bfme00 == 0)
			g_rva01337A30AllocPair->free(old);
		m_block = other.m_block;
		return *this;
	}
	BfmeHdrVKI *m_block;
};

// The text record.
class Rva008AD2C0
{
public:
	Rva008AD2C0(const Rva008AD2C0 &);
	~Rva008AD2C0();
	EAStringC m_str;
	float m_f4;
	int m_f8;
	int m_fC;
	int m_f10;
	int m_f14;
	int m_f18;
	int m_f1C;
};

// The same record under the name its 13-argument constructor (0x008AD100) has.
class Rva8CB820Payload
{
public:
	Rva8CB820Payload(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
		int a8, int a9, int a10, int a11, int a12, int a13);
	~Rva8CB820Payload();
	char m_storage[0x20];
};

class Rva00899F00Base
{
public:
	virtual ~Rva00899F00Base();
	static void *operator new(unsigned int bytes)
	{
		char *raw = (char *)Rva008C5D70Alloc(bytes + 8);
		char *item = raw + 8;
		bfmePush((BfmeItemDX *)item);
		return item;
	}
	char m_pad04[0x1c];
};

// Retail's unwind funclet 0x00C587DB frees the new value with this headered
// sized delete (push 0x40, call 0x008AB870).
class Rva008AB870HeaderedDelete
{
public:
	static void operator delete(void *, unsigned int);
};

// The Apt value that carries a text record.
class Rva008B0170 : public Rva00899F00Base
{
public:
	Rva008B0170(const Rva008AD2C0 &source);
	static __forceinline void operator delete(void *p, unsigned int bytes)
	{
		Rva008AB870HeaderedDelete::operator delete(p, bytes);
	}
	Rva008AD2C0 m_record;
};

struct Entry008B0B32
{
	int m_type;
	int m_f4;
	const char *m_name;
};

struct Range008B0B32
{
	Entry008B0B32 *&at(int index) { return m_entries[index]; }
	char m_pad00[0x0c];
	int m_count;
	Entry008B0B32 **m_entries;
};

struct Table008B0B32
{
	char m_pad00[8];
	Range008B0B32 m_f8;
};

struct Cursor008B0B32
{
	Range008B0B32 &range() const { return m_f4->m_f8; }
	bool isSet() const { return m_index != -1; }
	int m_f0;
	Table008B0B32 *m_f4;
	char m_pad08[0x10];
	int m_index;
};

struct State008B09A0
{
	bool cursorBelow(int count) const { return m_f0C->m_index < count; }
	char pad00[0x0c];
	Cursor008B0B32 *m_f0C;
	char pad10[0x14];
	int m_f24;
	char pad28[0x14];
	int m_f3C;
	char pad40[0x20];
	float m_f60;
	int m_f64;
	Rva8CB820Payload *m_f68;
	unsigned m_f6C;
};

struct Owner008B09A0
{
	State008B09A0 *state() const { return m_f50; }
	char pad00[0x50];
	State008B09A0 *m_f50;
};

// RVA 0x008B0B00. Takes no script arguments.
void *aptCopyRecord008B0B00(Owner008B09A0 *self, int argc)
{
	if (argc > 0)
		return g_bfmeFallbackDB;
	if (!self->state()->m_f68)
		self->state()->m_f68 = new Rva8CB820Payload((int)g_bfmeFallbackDB,
			0xbf800000, -1, -1, -1, -1, 0, 0, (int)g_bfmeFallbackDB,
			-1, -1, -1, -1);

	Rva008B0170 *result = new Rva008B0170(*(Rva008AD2C0 *)self->state()->m_f68);
	if (-1 == result->m_record.m_f8)
		result->m_record.m_f8 = self->state()->m_f24;

	Range008B0B32 &names = self->state()->m_f0C->range();
	Range008B0B32 *range = &names;
	if (self->m_f50->cursorBelow(range->m_count) &&
		self->m_f50->m_f0C->isSet() &&
		range->at(self->state()->m_f0C->m_index)->m_type == 3)
	{
		EAStringC name(range->m_entries[self->state()->m_f0C->m_index]->m_name);
		result->m_record.m_str = name;
	}
	else
	{
		EAStringC name("");
		result->m_record.m_str = name;
	}
	result->m_record.m_fC = self->m_f50->m_f3C;
	result->m_record.m_f4 = self->m_f50->m_f60;
	return result;
}

// RVA 0x008B0CF0. The same with up to two script arguments, which are ignored.
void *aptCopyRecord008B0CF0(Owner008B09A0 *self, int argc)
{
	if (argc > 2)
		return g_bfmeFallbackDB;
	if (!self->state()->m_f68)
		self->state()->m_f68 = new Rva8CB820Payload((int)g_bfmeFallbackDB,
			0xbf800000, -1, -1, -1, -1, 0, 0, (int)g_bfmeFallbackDB,
			-1, -1, -1, -1);

	Rva008B0170 *result = new Rva008B0170(*(Rva008AD2C0 *)self->state()->m_f68);
	if (-1 == result->m_record.m_f8)
		result->m_record.m_f8 = self->state()->m_f24;

	Range008B0B32 &names = self->state()->m_f0C->range();
	Range008B0B32 *range = &names;
	if (self->m_f50->cursorBelow(range->m_count) &&
		self->m_f50->m_f0C->isSet() &&
		range->at(self->state()->m_f0C->m_index)->m_type == 3)
	{
		EAStringC name(range->m_entries[self->state()->m_f0C->m_index]->m_name);
		result->m_record.m_str = name;
	}
	else
	{
		EAStringC name("");
		result->m_record.m_str = name;
	}
	result->m_record.m_fC = self->m_f50->m_f3C;
	result->m_record.m_f4 = self->m_f50->m_f60;
	return result;
}
