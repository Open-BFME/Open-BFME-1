// ?createString@Rva008AE770Stack@@QAEPAVRva00899770@@PAXHPAVBfmeStrVKI@@HHH@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// RVA 008CC940: Apt variable lookup. A name starting with '$' gives a new string
// value. Any other name goes through the target-path parser; the result is then
// looked up in the found context, in the locals of the current call frame, and
// through the context's own member lookup. A miss is retried once without the
// `with` object. Structure from the BFME 2 AptActionInterpreter::getVariable.
// The two path parser bodies are copies of the matched ones in Rva008C6320.cpp.
// They must be visible here: only then can `found` use the slot of `value`.
struct BfmeStringData3AF0
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
	char m_text[1];
};

struct BfmeStringPool3AF0
{
	void *m_unused;
	void (__cdecl *free)(void *);
};

class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	void **m_items;

	__forceinline void addPooled(void *value)
	{
		int &count = m_count;
		if (count >= m_capacity)
		{
			*(unsigned int *)((char *)value + 4) &= 0xbfffffff;
			return;
		}
		m_items[count] = value;
		++count;
	}
};

extern Rva00899560Pool *g_rva01337810GcRoots;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int bytes);

struct Rva008C3B60Node
{
	void *m_vptr;
	unsigned int m_flags;
	BfmeStringData3AF0 *m_data;
	Rva008C3B60Node *m_next;
};
extern Rva008C3B60Node *g_rva01338478NodeHead;

class BfmeStrVKI
{
public:
	BfmeStrVKI()
	{
		m_data = (BfmeStringData3AF0 *)&g_rva012D5298Empty;
		++m_data->m_refCount;
	}
	BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
	void bfmeSetVKI(const char *text);

	__forceinline BfmeStrVKI &operator=(const BfmeStrVKI &other)
	{
		++other.m_data->m_refCount;
		BfmeStringData3AF0 *old = m_data;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_data = other.m_data;
		return *this;
	}

	__forceinline ~BfmeStrVKI()
	{
		BfmeStringData3AF0 *data = m_data;
		if (--data->m_refCount == 0)
			g_rva01337A30AllocPair->free(data);
	}

	const char *str() const { return m_data->m_text; }
	bool isEmpty() const { return m_data == (BfmeStringData3AF0 *)&g_rva012D5298Empty; }

	BfmeStringData3AF0 *m_data;
};

class BfmeStrVKK
{
public:
	void bfmeTruncVKK(unsigned int length);
};

class Rva00899770
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual Rva00899770 *slot10(Rva00899770 *receiver, BfmeStrVKI *name);

	bool isUndefined() const { return (unsigned char)(~(m_flags >> 15)) & 1; }

	unsigned int m_flags;
	BfmeStrVKI m_string;
	Rva00899770 *m_next;
};

class Rva008A9B00
{
public:
	static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *, unsigned int);
	Rva008A9B00();

	void *m_vptr;
	unsigned int m_flags;
	BfmeStringData3AF0 *m_data;
	Rva008A9B00 *m_next;
};

class AptValue;
extern AptValue *g_bfmeFallbackDB;

// Child lookup 0x0089C290 of a value.
class BfmeNode1220
{
public:
	int bfmeTest1220(int *name, int with);
};

// Name lookup 0x0089CEF0 of a hash table; a call frame has one at +8.
class BfmeTab1024
{
public:
	int bfmeFind1024(int name);
};
struct CallFrame008CC940
{
	char m_unmodelled00[8];
	BfmeTab1024 m_locals;
};

struct CallFrames008CC940
{
	int m_count;
	char m_unmodelled04[4];
	CallFrame008CC940 **m_values;

	int size() const { return m_count; }
	CallFrame008CC940 *top() const { return m_values[m_count - 1]; }
};

class Rva008AE770Stack
{
public:
	Rva00899770 *createString(void *value, int with, BfmeStrVKI *name, int one, int locals, int noContext);

private:
	char m_gap00[0x0c];
	CallFrames008CC940 m_frames;
};

extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
struct Root8C4DA0 { char pad[0x58]; BfmeNode1220 *root; };
struct Owner8C4DA0 { Root8C4DA0 *root; };
struct State8C4DA0 { char pad[0x122c]; Owner8C4DA0 *owner; };
extern struct BfmePickWorld1284 *g_bfmeHolderBU;

inline __declspec(noinline) bool ParsePath8C4DA0(BfmeNode1220 *inputScope, BfmeNode1220 *context,
	const BfmeStrVKI *path, BfmeNode1220 **out, char *name)
{
	BfmeNode1220 *scope = inputScope;
	const char *src = path->str();
	*name = 0;
	bool absolute = false;
	if (*src == '/')
	{
		scope = reinterpret_cast<State8C4DA0 *>(g_bfmeHolderBU)->owner->root->root;
		++src;
		*out = scope;
		absolute = true;
	}
	else
		*out = scope;
	char buffer[256];
	char *dest = buffer;
	while (*src)
	{
		switch (*src)
		{
		case '.':
			if (src[1] == '.')
			{
				*dest++ = *src;
				*dest++ = *++src;
			}
			else
			{
				*dest = 0;
				BfmeNode1220 *next =
					(BfmeNode1220 *)scope->bfmeTest1220((int *)&BfmeStrVKI(buffer), (int)context);
				context = 0;
				if (!next)
				{
					*out = 0;
					return absolute;
				}
				scope = next;
				dest = buffer;
			}
			break;
		case ':':
		{
			*dest = 0;
			BfmeNode1220 *found =
				(BfmeNode1220 *)scope->bfmeTest1220((int *)&BfmeStrVKI(buffer), (int)context);
			context = 0;
			if (found)
			{
				*out = found;
				strcpy(name, src + 1);
				return absolute;
			}
			dest = buffer;
			break;
		}
		default:
			*dest++ = *src;
			break;
		}
		++src;
	}
	*dest = 0;
	if (context)
		scope = context;
	*out = scope;
	strcpy(name, buffer);
	return absolute;
}

inline __declspec(noinline) bool rva008C6320(BfmeNode1220 *context, BfmeNode1220 *scope,
	const BfmeStrVKI *path, BfmeNode1220 **targetOut, BfmeStrVKI *nameOut)
{
	BfmeNode1220 *scopePointer = scope;
	const BfmeStrVKI &input = *path;
	BfmeStringData3AF0 *inputBlock = input.m_data;
	const char *cursor = inputBlock->m_text;
	char name[256];
	char character = *cursor++;
	while (character != 0)
	{
		if (character < '0' || character == ':')
			goto parse;
		character = *cursor++;
	}
	if (scopePointer == 0)
	{
		++inputBlock->m_refCount;
		BfmeStringData3AF0 *oldBlock = nameOut->m_data;
		if (--oldBlock->m_refCount == 0)
			g_rva01337A30AllocPair->free(oldBlock);
		nameOut->m_data = input.m_data;
		*targetOut = context;
		return false;
	}

parse:
	bool absolute = ParsePath8C4DA0(context, scopePointer, &input, targetOut, name);
	BfmeStrVKI parsedName(name);
	++parsedName.m_data->m_refCount;
	BfmeStringData3AF0 *oldBlock = nameOut->m_data;
	if (--oldBlock->m_refCount == 0)
		g_rva01337A30AllocPair->free(oldBlock);
	nameOut->m_data = parsedName.m_data;
	return absolute;
}

// Takes a string value from the free list, or allocates one.
static __forceinline Rva00899770 *pooledString()
{
	Rva008C3B60Node *node = g_rva01338478NodeHead;
	if (node)
	{
		g_rva01338478NodeHead = node->m_next;
		g_rva01337810GcRoots->addPooled(node);
		if (node->m_data != (BfmeStringData3AF0 *)&g_rva012D5298Empty)
			((BfmeStrVKK *)&node->m_data)->bfmeTruncVKK(0);
		return (Rva00899770 *)node;
	}
	return (Rva00899770 *)new Rva008A9B00;
}

typedef void (__cdecl *NotifyString)(const char *);
NotifyString undefinedVariableNotify = 0;

Rva00899770 *Rva008AE770Stack::createString(void *value, int with,
	BfmeStrVKI *name, int one, int locals, int noContext)
{
	BfmeStrVKI key;
	if (*name->str() == '$')
	{
		Rva00899770 *node = pooledString();
		node->m_string = *name;
		return node;
	}
	bool prepared = false;
	Rva00899770 *candidate;
	if (!noContext)
	{
		Rva00899770 *found;
		prepared = rva008C6320((BfmeNode1220 *)value, (BfmeNode1220 *)with, name,
			(BfmeNode1220 **)&found, &key);
		candidate = found;
	}
	else
	{
		candidate = (Rva00899770 *)value;
		key = *name;
	}
	if (key.isEmpty())
	{
		if (candidate)
			return candidate;
		return (Rva00899770 *)g_bfmeFallbackDB;
	}
	Rva00899770 *result;
	if (prepared == true && candidate)
	{
		result = (Rva00899770 *)((BfmeNode1220 *)candidate)->bfmeTest1220((int *)&key, with);
		if (result)
			return result;
	}
	if (locals && m_frames.size() > 0)
	{
		Rva00899770 *local = (Rva00899770 *)m_frames.top()->m_locals.bfmeFind1024((int)&key);
		if (local)
			return local;
	}
	if (!candidate || candidate->isUndefined())
	{
		if (with)
			return createString(value, 0, name, one, 1, 0);
		return (Rva00899770 *)g_bfmeFallbackDB;
	}
	result = candidate->slot10(candidate, &key);
	if (result)
		return result;
	result = (Rva00899770 *)((BfmeNode1220 *)candidate)->bfmeTest1220((int *)&key, with);
	if (result)
		return result;
	if (with)
		return createString(value, 0, name, one, 1, 0);
	if (undefinedVariableNotify)
		undefinedVariableNotify(name->str());
	return (Rva00899770 *)g_bfmeFallbackDB;
}
