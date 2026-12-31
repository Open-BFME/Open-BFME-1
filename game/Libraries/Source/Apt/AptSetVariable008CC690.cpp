// ?assignNamed@Rva008CC690State@@QAE_NPAVValue008CC690@@PAXPAVBfmeStrVKI@@0HHH@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// RVA 008CC690: Apt variable store, the counterpart of the lookup 0x008CC940
// (AptGetVariable008CC940.cpp). The name goes through the target-path parser.
// The value is then stored through the target's own member setter, in the current
// call frame when that frame already has the name, or in the target's member table.
// Without a frame search (`locals` false) it goes straight to the current frame.
// The two path parser bodies are copies of the matched ones in Rva008C6320.cpp and
// the static event helper one of Rva008C6460MemberOrEvent.cpp. They must be visible
// here: the parser for the stack slot of the found target, the helper for its
// private register arguments.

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
	void *unused;
	void (__cdecl *free)(void *);
};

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

	BfmeStringData3AF0 *m_data;
};

// Child lookup 0x0089C290 of a value.
class BfmeNode1220
{
public:
	int bfmeTest1220(int *name, int with);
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

class Rva8D0D80String;
class Rva8D0D80Value;
class Rva8D0D80Table
{
public:
	void add(Rva8D0D80String *key, Rva8D0D80Value *value);
};
class BfmeTab1024
{
public:
	int bfmeFind1024(int name);
};
class Gen_008C41D0
{
public:
	int bfmeValue() const;
};

class Value008CC690;

struct Table008CC690
{
	unsigned int m_flags00;
	unsigned int m_flags04;
	unsigned int m_link08;		// tagged pointer, bit 0 is a flag
	unsigned int m_link0C;		// tagged pointer, bit 0 is a flag

	Value008CC690 *link08() const
	{
		unsigned int link = m_link08;
		link &= ~1u;
		return (Value008CC690 *)link;
	}
	int find(BfmeStrVKI *name) { return ((BfmeTab1024 *)this)->bfmeFind1024((int)name); }
	void add(BfmeStrVKI *name, Value008CC690 *value)
	{
		((Rva8D0D80Table *)this)->add((Rva8D0D80String *)name, (Rva8D0D80Value *)value);
	}
};

class Value008CC690
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual Table008CC690 *slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual bool slot11(Value008CC690 *target, BfmeStrVKI *name, Value008CC690 *value);

	__forceinline int type() const { return m_flags & 0x3f; }
	__forceinline unsigned char isUndefined() const { return (unsigned char)~(m_flags >> 15) & 1; }
	__forceinline bool isObject() const { return type() >= 12 && type() <= 19 && !isUndefined(); }
	__forceinline bool isObject12() const { return isObject() && type() == 12; }

	unsigned int m_flags;			// type in bits 0..5, defined in bit 15
	char m_unmodelled08[0x44];
	Gen_008C41D0 *m_member4C;
	void *m_owner;					// +0x50
};

inline void releaseLink(Value008CC690 *link)
{
	Value008CC690 *value = (Value008CC690 *)((unsigned int)link & ~1u);
	if (value)
		value->slot01();
}

struct BfmeString008AD350;
class BfmeObject008AD350
{
public:
	void setMember(BfmeString008AD350 *name, void *object, int value);
};
struct Rva008D30D0String;
class Rva008D30D0Owner
{
public:
	void setEvent(Rva008D30D0String *name, void *object, int value);
};
struct Rva008C6460Object;

static __declspec(noinline) void rva008C6460(Rva008C6460Object *object, BfmeString008AD350 *name, int value)
{
	Value008CC690 *target = (Value008CC690 *)object;
	if (target->isObject() && (target->type() == 13 || target->type() == 18))
		((BfmeObject008AD350 *)target->m_owner)->setMember(name, target, value);
	if (target->isObject() && target->type() == 14)
		((Rva008D30D0Owner *)target->m_owner)->setEvent((Rva008D30D0String *)name, target, value);
}

class AptValue;
extern AptValue *g_bfmeFallbackDB;
class Rva89ACB0Holder;
extern Rva89ACB0Holder *g_Va013379F4;

struct Frame008CC690
{
	char m_unmodelled00[8];
	Table008CC690 m_locals;
};
struct Stack008CC690
{
	int m_count;
	char m_unmodelled04[4];
	Frame008CC690 **m_values;

	int size() const { return m_count; }
	Frame008CC690 *top() const { return m_values[m_count - 1]; }
};

class Rva008CC690State
{
public:
	bool assignNamed(Value008CC690 *context, void *with, BfmeStrVKI *name,
		Value008CC690 *value, int locals, int searchFrame, int noContext);

private:
	char m_gap00[0x0c];
	Stack008CC690 m_frames;
};

bool Rva008CC690State::assignNamed(Value008CC690 *context, void *with, BfmeStrVKI *name,
	Value008CC690 *value, int locals, int searchFrame, int noContext)
{
	BfmeStrVKI key;
	Value008CC690 *target;
	if (!noContext)
	{
		rva008C6320((BfmeNode1220 *)context, (BfmeNode1220 *)with, name, (BfmeNode1220 **)&target, &key);
	}
	else
	{
		target = context;
		key = *name;
	}
	if (!target)
		return false;
	if (target->isObject12())
		return false;
	if (!target->isUndefined() && target->slot11(target, &key, value))
		return true;
	if (locals)
	{
		if (searchFrame && m_frames.size() > 0 && m_frames.top()->m_locals.find(&key))
		{
			m_frames.top()->m_locals.add(&key, value);
			return true;
		}
		rva008C6460((Rva008C6460Object *)target, (BfmeString008AD350 *)&key, !value ? 1 : value->isUndefined());
		Table008CC690 *table = target->slot06();
		if (table)
		{
			table->add(&key, value);
			if (target == (Value008CC690 *)g_Va013379F4 && value->type() == 10 && !value->isUndefined())
			{
				Value008CC690 *prototype = (Value008CC690 *)(value->slot06()->m_link0C & ~1u);
				Table008CC690 *members = prototype->slot06();
				releaseLink(members->link08());
				members->m_link08 = 0;
			}
		}
		else if (target->isObject() && target->type() == 14)
		{
			table = (Table008CC690 *)target->m_member4C->bfmeValue();
			if (table)
				table->add(&key, value);
		}
	}
	else if (m_frames.size() > 0)
	{
		m_frames.top()->m_locals.add(&key, value);
	}
	else
	{
		rva008C6460((Rva008C6460Object *)target, (BfmeString008AD350 *)&key,
			value == (Value008CC690 *)g_bfmeFallbackDB);
		Table008CC690 *table = target->slot06();
		if (table)
			table->add(&key, value);
	}
	return true;
}

// Older callers still use the retired dump name.
#pragma comment(linker, "/alternatename:?d_008cc690@@YAXXZ=?assignNamed@Rva008CC690State@@QAE_NPAVValue008CC690@@PAXPAVBfmeStrVKI@@0HHH@Z")
