// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x008AA650: 1,219 bytes; the native split method of Apt string values.
// Cuts the string at a delimiter and returns the pieces as a new array. An empty
// delimiter gives one piece per UTF-8 character. The optional second argument
// limits the number of pieces. The statements follow the BFME 2 donor.

struct BfmeStringPool3AF0
{
	void *(__cdecl *allocate)(unsigned int);
	void (__cdecl *free)(void *);
};
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);

class EAStringC
{
public:
	class StringDataC
	{
	public:
		unsigned short m_refCount;
		unsigned short m_length;
		unsigned short m_capacity;
		unsigned short m_flags;
	};
	EAStringC();
	EAStringC(const EAStringC &source)
	{
		m_pData = source.m_pData;
		++m_pData->m_refCount;
	}
	~EAStringC()
	{
		StringDataC *old = m_pData;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}
	EAStringC &operator=(const EAStringC &source)
	{
		++source.m_pData->m_refCount;
		StringDataC *old = m_pData;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_pData = source.m_pData;
		return *this;
	}
	char *GetInternalBuffer() const { return reinterpret_cast<char *>(m_pData) + sizeof(StringDataC); }
	int GetLength() const { return m_pData->m_length; }
	int Find(const char *text, int start);
	EAStringC &UTF8_Initialize008A0320(int value);

	StringDataC *m_pData;
};
extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298

inline EAStringC::EAStringC()
{
	m_pData = &g_rva012D5298Empty;
	++m_pData->m_refCount;
}

class BfmeE1242;
class BfmeN1242
{
public:
	void rva008B8E10(int index, BfmeE1242 *value);
};
class BfmeItemDX;
void bfmePush(BfmeItemDX *);
class Rva00899F00Base
{
public:
	Rva00899F00Base(unsigned, int);
	virtual ~Rva00899F00Base();
	unsigned flags;
	char field08[0x18];
};
class Rva008A9120HeaderedDelete { public: static void operator delete(void *p, unsigned n); };
class Rva008B9C90HeaderedDeleting : public Rva00899F00Base, public Rva008A9120HeaderedDelete
{
public:
	unsigned *m_elements;
	int m_capacity, m_length;
	virtual ~Rva008B9C90HeaderedDeleting();
	Rva008B9C90HeaderedDeleting();
	static void *operator new(unsigned n)
	{
		void *raw = Rva008C5D70Alloc(n + 8);
		void *p = (char *)raw + 8;
		bfmePush((BfmeItemDX *)p);
		return p;
	}
	void set(int index, void *value)
	{
		((BfmeN1242 *)this)->rva008B8E10(index, (BfmeE1242 *)value);
	}
};

typedef Rva008B9C90HeaderedDeleting ArrayValue008B9C60;

class BfmeBufVKG : public EAStringC
{
public:
	BfmeBufVKG *bfmeAppendVKG(const char *source, unsigned int limit);
};

class Rva8CD130String;
class Rva8CD130Value
{
public:
	void getName(Rva8CD130String *output);
	unsigned getKind() const { return m_flags & 0x3f; }
	Rva8CD130Value *checkedString() { unsigned kind = getKind(); return kind == 1 ? this : m_indirect; }

	void *m_unknown00;
	unsigned int m_flags;
	EAStringC m_string;
	char m_unknown0C[0x14];
	Rva8CD130Value *m_indirect;
};

class AptValue
{
public:
	int toInteger() const;
};

struct Rva008AE770Stack
{
	int field00;
	int m_rva0133874C;
	AptValue **m_rva01338750;
	AptValue *At(int index) { return m_rva01338750[field00 - 1 - index]; }
};
extern Rva008AE770Stack Rva008AE770TheStack;

// String value: header, flags with the kind in the low six bits, text, free list link.
class Rva008A9B00
{
public:
	__declspec(nothrow) Rva008A9B00();
	void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }

	void *m_unknown00;
	unsigned int m_flags;
	EAStringC m_text;
	Rva008A9B00 *m_next;
};

struct Rva00891B80Block { unsigned short m_ref; };
struct Rva008A9A70Str { Rva00891B80Block *m_block; };
class Rva008A9A70
{
public:
	void set(const Rva008A9A70Str &src);
	int m_pad0;
	int m_pad4;
	Rva00891B80Block *m_block;
};

class Rva008B2EA0Node { public: void append(void *text); };

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline void add(Rva008A9B00 *object)
	{
		int index = m_count;
		if (index >= m_capacity)
		{
			object->m_flags &= ~0x40000000u;
			return;
		}
		m_entries[index] = object;
		++m_count;
	}
};
extern Rva00899560Pool *g_rva01337810GcRoots;
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;

class BfmeStrVKK { public: void bfmeTruncVKK(unsigned int length); };

static __forceinline Rva008A9B00 *createString008AA650()
{
	Rva008A9B00 *result;
	Rva008A9B00 *object = *(Rva008A9B00 **)&g_rva01338478NodeHead;
	if (object)
	{
		*(Rva008A9B00 **)&g_rva01338478NodeHead = object->m_next;
		g_rva01337810GcRoots->add(object);
		if (object->m_text.m_pData != &g_rva012D5298Empty)
			((BfmeStrVKK *)&object->m_text)->bfmeTruncVKK(0);
		result = object;
	}
	else
	{
		Rva008A9B00 *fresh = new Rva008A9B00;
		result = fresh;
	}
	return result;
}

static __forceinline const char *decodeUtf8Rva008AA650(const char *text, int *unicode)
{
	const unsigned char *scan = (const unsigned char *)text;
	unsigned char c = *scan;
	int value;
	if (c <= 0x7f)
	{
		value = c;
		++scan;
	}
	else if ((c & 0xe0) == 0xc0)
	{
		unsigned char c1 = scan[1];
		value = ((c & 0x1f) << 6) | (c1 & 0x3f);
		scan += 2;
	}
	else if ((c & 0xf0) == 0xe0)
	{
		unsigned char c1 = scan[1];
		unsigned char c2 = scan[2];
		value = ((((c & 0x0f) << 6) | (c1 & 0x3f)) << 6) | (c2 & 0x3f);
		scan += 3;
	}
	else
	{
		unsigned char c1 = scan[1];
		unsigned char c2 = scan[2];
		unsigned char c3 = scan[3];
		value = ((((((c & 7) << 6) | (c1 & 0x3f)) << 6) | (c2 & 0x3f)) << 6) | (c3 & 0x3f);
		scan += 4;
	}
	*unicode = value;
	return (const char *)scan;
}

void *rva008AA650StringSplit(Rva8CD130Value *self, int argc)
{
	ArrayValue008B9C60 *result = new ArrayValue008B9C60;
	if (argc == 0)
	{
		result->set(0, self);
		return result;
	}
	if (argc >= 1)
	{
		EAStringC delimiter;
		Rva8CD130Value *first = (Rva8CD130Value *)Rva008AE770TheStack.At(0);
		int limit = 999999;
		first->getName((Rva8CD130String *)&delimiter);
		if (argc >= 2)
			limit = Rva008AE770TheStack.At(1)->toInteger();
		EAStringC source(self->checkedString()->m_string);
		int delimiterLength = delimiter.GetLength();
		if (delimiterLength == 0)
		{
			const char *p = source.GetInternalBuffer();
			for (int i = 0; i < limit; ++i)
			{
				int codepoint;
				p = decodeUtf8Rva008AA650(p, &codepoint);
				if (codepoint == 0)
					break;
				EAStringC character;
				character.UTF8_Initialize008A0320(codepoint);
				Rva008A9B00 *piece = createString008AA650();
				((Rva008B2EA0Node *)piece)->append(character.GetInternalBuffer());
				result->set(i, piece);
			}
		}
		else
		{
			int position = 0;
			const char *text = source.GetInternalBuffer();
			for (int i = 0; i < limit;)
			{
				int found = source.Find(delimiter.GetInternalBuffer(), position);
				if (found == -1)
				{
					Rva008A9B00 *piece = createString008AA650();
					EAStringC rest;
					if (position != -1)
						((BfmeBufVKG &)rest).bfmeAppendVKG(source.GetInternalBuffer() + position, -1 - position);
					((Rva008A9A70 *)piece)->set((const Rva008A9A70Str &)rest);
					result->set(i, piece);
					break;
				}
				Rva008A9B00 *piece = createString008AA650();
				EAStringC part;
				((BfmeBufVKG &)part).bfmeAppendVKG(text + position, found - position);
				piece->m_text = part;
				result->set(i, piece);
				++i;
				position = found + delimiterLength;
			}
		}
	}
	return result;
}
