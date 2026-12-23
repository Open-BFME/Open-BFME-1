struct BfmeStringData1284
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned int m_capacity;
	char m_text[1];
};

extern "C" char *__cdecl strcpy(char *destination, const char *source);
#pragma intrinsic(strcpy)

// The Apt allocation table at 0x01337A30 is a POINTER to a {allocate, free}
// pair, not the pair itself; only the free slot (+4) is ever called here.
struct BfmeStringPool3AF0
{
	void *(__cdecl *allocate)(unsigned int bytes);
	void (__cdecl *free)(void *storage);
};

// The shared empty EA string block at 0x012D5298 is defined once, as
// EAStringC::StringDataC, in game/GameEngine/Source/Common/Data/Rva012D5298.cpp;
// this TU keeps its own local view of the block and casts at each use.
class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeStrVKI
{
public:
	BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
	~BfmeStrVKI()
	{
		BfmeStringData1284 *data = m_data;
		if (--data->m_refCount == 0)
			g_rva01337A30AllocPair->free(data);
	}
	void bfmeSetVKI(const char *text);

	BfmeStringData1284 *m_data;
};

class BfmeStrVKJ
{
public:
	BfmeStrVKJ *bfmeAssignVKJ(const BfmeStrVKJ &text);
};

class Rva8CD130String
{
public:
	Rva8CD130String &rva0089EA60Append(const char *text);
};

class Rva8CD130Value
{
public:
	void getName(Rva8CD130String *name);
};

class BfmeString1284
{
public:
	BfmeString1284()
	{
		m_data = (BfmeStringData1284 *)&g_rva012D5298Empty;
		++((BfmeStringData1284 *)&g_rva012D5298Empty)->m_refCount;
	}

	~BfmeString1284()
	{
		release(m_data);
	}

	static void release(BfmeStringData1284 *data)
	{
		if (--data->m_refCount == 0)
			g_rva01337A30AllocPair->free(data);
	}

	// The three string classes are existing views of the same one-pointer EA
	// string; the casts keep the ledgered names of their methods.
	BfmeString1284 &operator=(const BfmeStrVKI &text)
	{
		++text.m_data->m_refCount;
		release(m_data);
		m_data = text.m_data;
		return *this;
	}
	void append(const BfmeString1284 &text)
	{
		reinterpret_cast<BfmeStrVKJ *>(this)->bfmeAssignVKJ(
			reinterpret_cast<const BfmeStrVKJ &>(text));
	}
	void append(int text)
	{
		reinterpret_cast<Rva8CD130String *>(this)->rva0089EA60Append(
			reinterpret_cast<const char *>(text));
	}

	BfmeStringData1284 *m_data;
};

class BfmeStringWriter1284
{
public:
	void bfmeBuildString1284(BfmeString1284 *result, int value);
	void bfmeWriteString1284(char *destination, int value);

private:
	// The low bit of a stored element is a tag.
	static Rva8CD130Value *untag(unsigned int bits)
	{
		return reinterpret_cast<Rva8CD130Value *>(bits & ~1U);
	}
	unsigned int getElement(int index) const { return m_elements[index]; }

	char m_pad0[0x20];
	unsigned int *m_elements;
	char m_pad24[4];
	int m_size;
};

// 0x008B8E70: joins the names of the elements.  The separator arrives as an
// int in the pinned signature; it is the text pointer the append takes.
void BfmeStringWriter1284::bfmeBuildString1284(BfmeString1284 *result, int value)
{
	*result = BfmeStrVKI("");
	for (int index = 0; index < m_size; ++index)
	{
		Rva8CD130Value *entry = untag(getElement(index));
		if (entry)
		{
			BfmeString1284 element;
			Rva8CD130Value *named = entry;
			named->getName(reinterpret_cast<Rva8CD130String *>(&element));
			result->append(element);
		}
		if (index < m_size - 1)
			result->append(value);
	}
}

void BfmeStringWriter1284::bfmeWriteString1284(char *destination, int value)
{
	BfmeString1284 result;
	bfmeBuildString1284(&result, value);
	strcpy(destination, result.m_data->m_text);
}
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
