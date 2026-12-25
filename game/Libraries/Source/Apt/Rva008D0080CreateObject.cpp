// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x008D0080 (2566 bytes): the Apt interpreter looks a class name up,
// creates the built-in object of that name (Sound, Array, String, Date,
// TextFormat, Color, MovieClip, XML, LoadVars, Error, or a plain object), links
// its prototype and runs the constructor function on request.
// EA's name AptActionInterpreter::_createObject is recorded in ea_evidence.csv;
// the structure comes from the Open-BFME-2 version.

#include <math.h>

extern "C" int __cdecl _strcmpi(const char *, const char *);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)

struct AptStringHeader
{
	unsigned short m_refs;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_unknown06;
	__forceinline const char *text() const { return (const char *)(this + 1); }
};
struct BfmeStringPool3AF0
{
	void *m_alloc;
	void(__cdecl *m_free)(void *storage);
};
// The shared empty string and the allocation pair, defined in Rva012D5298.cpp and Apt.cpp.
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
	BfmeStrVKI() : m_data((AptStringHeader *)&g_rva012D5298Empty) { ++m_data->m_refs; }
	BfmeStrVKI(const BfmeStrVKI &other) : m_data(other.m_data) { ++m_data->m_refs; }
	__forceinline BfmeStrVKI &operator=(const BfmeStrVKI &other)
	{
		++other.m_data->m_refs;
		AptStringHeader *old = m_data;
		if (--old->m_refs == 0)
			g_rva01337A30AllocPair->m_free(old);
		m_data = other.m_data;
		return *this;
	}
	__forceinline ~BfmeStrVKI()
	{
		AptStringHeader *data = m_data;
		--data->m_refs;
		if (data->m_refs == 0)
			g_rva01337A30AllocPair->m_free(data);
	}
	__forceinline bool is(const char *text) const { return _strcmpi(m_data->text(), text) == 0; }

	AptStringHeader *m_data;
};
class BfmeStrVKK
{
public:
	void bfmeTruncVKK(unsigned length);
};

class AptValue
{
public:
	int toInteger() const;
	float toNumber();
};
class Rva8CD130String;
class Rva8CD130Value
{
public:
	void getName(Rva8CD130String *name);
};
class Gen_008C5E80
{
public:
	bool bfmeIsKind() const;
};

struct AptObjectHash;

struct AptValueMethods
{
	virtual void addRef();
	virtual void release();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual unsigned char slot14();
	virtual AptObjectHash *getHash();
	virtual void slot1C();
	virtual void setHasClass(int hasClass);
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void setValues(void *values, int count);
	virtual unsigned *getValues(int *count);
};

// A pointer whose low bit marks one kind of target (Bfme5TaggedSetters.cpp).
struct AptTaggedObjectPtr
{
	__forceinline void set(AptValueMethods *&value)
	{
		AptValueMethods *previous = (AptValueMethods *)(m_bits & ~1u);
		if (value)
			value->addRef();
		if (previous)
			previous->release();
		if (!value)
			m_bits = 0;
		else
		{
			if (value->slot14() == 1)
				value = (AptValueMethods *)((unsigned)value | 1);
			m_bits = (unsigned)value;
		}
	}
	unsigned m_bits;
};
struct AptObjectHash
{
	unsigned char m_unknown00[0x0c];
	AptTaggedObjectPtr m_prototype;
};
class BfmeTaggedItem;
class Gen_00899320
{
public:
	void bfmeSet(BfmeTaggedItem *item);
};

struct AptCreatedObject : AptValueMethods
{
	unsigned char undefined() const { return (unsigned char)~(m_flags >> 15) & 1; }
	bool marked() const { return ((unsigned char)(m_flags >> 30) & 1) != 0; }
	__forceinline bool isInteger() const { return (m_flags & 0x3f) == 7 && !undefined(); }
	__forceinline bool isFloat() const { return (m_flags & 0x3f) == 6 && !undefined(); }
	__forceinline bool isObject() const { return (m_flags & 0x3f) == 0x1b && !undefined(); }
	__forceinline bool isScriptFunction() const { return (m_flags & 0x3f) == 10 && !undefined(); }

	unsigned m_flags;
	unsigned char m_unknown08[0x10 - 0x08];
	AptTaggedObjectPtr m_prototype;
	unsigned char m_unknown14[0x1c - 0x14];
	unsigned m_state;
};

class Rva00899770;
class Rva008AE770Stack
{
public:
	Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int);
};
class BfmeStackBB
{
public:
	void bfmePopN(int count);
};
class Rva008CF740Value;
class Rva008CF740
{
public:
	void run(Rva008CF740Value *receiver, Rva008CF740Value *function, int count);
};
class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};
class BfmeE1242;
class BfmeN1242
{
public:
	void rva008B8E10(int index, BfmeE1242 *value);
};
struct Rva00899C20Registry;
extern Rva00899C20Registry *g_Va013387D8;
extern "C" BfmeStrVKI bfmeObjDAE[178];
extern AptValue *g_bfmeFallbackDB;

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned bytes);
class BfmeItemDX;
void bfmePush(BfmeItemDX *item);
inline void *headerAlloc(unsigned bytes)
{
	unsigned *raw = (unsigned *)Rva008C5D70Alloc(bytes + 8);
	void *storage = raw + 2;
	bfmePush((BfmeItemDX *)storage);
	return storage;
}
void *Rva008A3130(unsigned);
void *Rva008A90F0(unsigned);
void *Rva008AB840(unsigned);
void *Rva008C45F0(unsigned);
void *Rva008C46B0(unsigned);
void *Rva008C4710(unsigned);
void *Rva008C4770(unsigned);
void *Rva008C47D0(unsigned);
void *Rva008C4830(unsigned);
void Rva008C4620(char *, char *);
void Rva008C4680(char *, char *);
void Rva008C46E0(char *, char *);
void Rva008C4740(char *, char *);
void Rva008C47A0(char *, char *);
void Rva008C4800(char *, char *);
void Rva008C4860(char *, char *);
class Rva008A3160HeaderedDelete
{
public:
	static void operator delete(void *, unsigned);
};
class Rva008A9120HeaderedDelete
{
public:
	static void operator delete(void *, unsigned);
};
class Rva008AB870HeaderedDelete
{
public:
	static void operator delete(void *, unsigned);
};
class Rva00897590HeaderedDelete
{
public:
	static void operator delete(void *, unsigned);
};

// Each class has its own pair of pooled allocation functions; the frees are the
// ones the retail unwind funclets 0x00C5A520 to 0x00C5A602 call.
#define APT_POOLED(alloc, free)                                                                              \
	static void *operator new(unsigned bytes)                                                                \
	{                                                                                                        \
		return alloc(bytes);                                                                                 \
	}                                                                                                        \
	static __forceinline void operator delete(void *p, unsigned bytes)                                       \
	{                                                                                                        \
		free((char *)p, (char *)bytes);                                                                      \
	}
#define APT_HEADERED(alloc, owner)                                                                           \
	static void *operator new(unsigned bytes)                                                                \
	{                                                                                                        \
		return alloc(bytes);                                                                                 \
	}                                                                                                        \
	static __forceinline void operator delete(void *p, unsigned bytes)                                       \
	{                                                                                                        \
		owner::operator delete(p, bytes);                                                                    \
	}

struct Rva008B5880Arg;
class Rva008B5880 // Sound
{
public:
	APT_POOLED(headerAlloc, Rva008C4680)
	Rva008B5880(Rva008B5880Arg *);
	char m_storage[0x2c];
};
class Rva008B9C90HeaderedDeleting // Array
{
public:
	APT_HEADERED(Rva008A90F0, Rva008A9120HeaderedDelete)
	Rva008B9C90HeaderedDeleting();
	char m_storage[0x2c];
};
class Rva8CB6D0Callback;
class Rva8CB6D0Derived // String object
{
public:
	APT_HEADERED(Rva008A3130, Rva008A3160HeaderedDelete)
	Rva8CB6D0Derived(Rva8CB6D0Callback *);
	char m_storage[0x24];
};
class Rva8CB8C0Bounds // Date
{
public:
	APT_POOLED(Rva008C45F0, Rva008C4620)
	Rva8CB8C0Bounds(int, int, int, int, int, int, int);
	char m_storage[0x64];
};
class Rva8CB820Derived // TextFormat
{
public:
	APT_HEADERED(Rva008AB840, Rva008AB870HeaderedDelete)
	Rva8CB820Derived(int, int, int, int, int, int, int, int, int, int, int, int, int);
	char m_storage[0x40];
};
class Rva008B4630Callback;
class Rva008B4630 // Color
{
public:
	APT_POOLED(Rva008C46B0, Rva008C46E0)
	Rva008B4630(Rva008B4630Callback *);
	char m_storage[0x24];
};
class BfmeThingTB // MovieClip
{
public:
	APT_POOLED(Rva008C4710, Rva008C4740)
	BfmeThingTB();
	char m_storage[0x20];
};
struct Rva008B38F0Input;
class Rva008B38D0 // XML
{
public:
	APT_POOLED(Rva008C4770, Rva008C47A0)
	Rva008B38D0(const Rva008B38F0Input *);
	char m_storage[0x28];
};
class BfmeThingTG // LoadVars
{
public:
	APT_POOLED(Rva008C47D0, Rva008C4800)
	BfmeThingTG();
	char m_storage[0x24];
};
// Both constructors are matched as methods that return the object
// (BfmeThreeHundredFortyOne.cpp and BfmeThreeHundredFortySix.cpp).
#pragma comment(linker, "/alternatename:??0BfmeThingTB@@QAE@XZ=?bfmeInitTB@BfmeThingTB@@QAEPAV1@XZ")
#pragma comment(linker, "/alternatename:??0BfmeThingTG@@QAE@XZ=?bfmeInitTG@BfmeThingTG@@QAEPAV1@XZ")
class Rva8CBB80Derived // Error
{
public:
	APT_POOLED(Rva008C4830, Rva008C4860)
	Rva8CBB80Derived();
	Rva8CBB80Derived(BfmeStrVKI);
	char m_storage[0x28];
};
class Rva00899F00Base // any other class
{
public:
	APT_HEADERED(Rva008A3130, Rva008A3160HeaderedDelete)
	Rva00899F00Base(unsigned kind, int size);
	char m_storage[0x20];
};
class BfmeHeld99CB0;
class Rva89ACB0Holder // prototype
{
public:
	APT_HEADERED(headerAlloc, Rva00897590HeaderedDelete)
	Rva89ACB0Holder(BfmeHeld99CB0 *);
	char m_storage[0x1c];
};

// The string value and its free list, 0x01338478.
class Rva008A9B00
{
public:
	static void *operator new(unsigned bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *, unsigned);
	Rva008A9B00();

	void *m_vtable;
	unsigned m_flags;
	BfmeStrVKI m_text;
	Rva008A9B00 *m_next;
};
struct Rva00899560Pool
{
	__forceinline void add(Rva008A9B00 *value)
	{
		int &count = m_count;
		if (count >= m_capacity)
		{
			value->m_flags &= 0xbfffffff;
			return;
		}
		m_items[count] = value;
		++count;
	}
	int m_capacity;
	int m_count;
	Rva008A9B00 **m_items;
};
extern Rva00899560Pool *g_rva01337810GcRoots;
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;

static __forceinline int floatBits(const float &value)
{
	return *(const int *)&value;
}

struct AptOperandStack
{
	__forceinline void pop()
	{
		m_values[m_count - 1]->release();
		--m_count;
	}
	int m_count;
	int m_capacity;
	AptCreatedObject **m_values;
};

class AptObject;
class AptActionInterpreter
{
public:
	AptObject *_createObject(AptValue *context, AptValue *with, const EAStringC *className, int nParams,
	                         bool runConstructor);

private:
	__forceinline AptCreatedObject *object(int n) { return m_stack.m_values[m_stack.m_count - n]; }
	__forceinline AptValue *value(int n) { return (AptValue *)m_stack.m_values[m_stack.m_count - n]; }

	AptOperandStack m_stack;
	unsigned char m_unknown0C[0x30 - 0x0c];
	AptOperandStack m_constructed;
};

AptObject *AptActionInterpreter::_createObject(AptValue *context, AptValue *with, const EAStringC *className,
                                               int nParams, bool runConstructor)
{
	AptCreatedObject *created = 0;
	BfmeStrVKI *name = (BfmeStrVKI *)className;
	AptCreatedObject *def =
	    (AptCreatedObject *)((Rva008AE770Stack *)this)->createString(context, (int)with, name, 1, 1, 0);
	if (!def->undefined() && ((Gen_008C5E80 *)def)->bfmeIsKind())
	{
		if (name->is("Sound"))
			created = (AptCreatedObject *)new Rva008B5880((Rva008B5880Arg *)context);
		else if (name->is("Array"))
		{
			Rva008B9C90HeaderedDeleting *array = new Rva008B9C90HeaderedDeleting;
			if (nParams == 1)
			{
				if ((object(1)->isInteger() && value(1)->toInteger() >= 0) ||
				    (object(1)->isFloat() && (float)fmod(value(1)->toNumber(), 1.0f) == 0.0f))
				{
					int size = value(1)->toInteger();
					((BfmeN1242 *)array)->rva008B8E10(size - 1, (BfmeE1242 *)g_bfmeFallbackDB);
					goto filled;
				}
			}
			for (int i = 0; i < nParams; ++i)
				((BfmeN1242 *)array)->rva008B8E10(i, (BfmeE1242 *)value(i + 1));
		filled:
			created = (AptCreatedObject *)array;
		}
		else if (name->is("String"))
		{
			BfmeStrVKI text;
			Rva008A9B00 *string = (Rva008A9B00 *)g_rva01338478NodeHead;
			if (string)
			{
				g_rva01338478NodeHead = (Rva008C3B60Node *)string->m_next;
				g_rva01337810GcRoots->add(string);
				if (string->m_text.m_data != (AptStringHeader *)&g_rva012D5298Empty)
					((BfmeStrVKK *)&string->m_text)->bfmeTruncVKK(0);
			}
			else
				string = new Rva008A9B00;
			if (nParams == 1)
				((Rva8CD130Value *)value(1))->getName((Rva8CD130String *)&text);
			string->m_text = text;
			def = (AptCreatedObject *)((BfmeTab1024 *)((char *)g_Va013387D8 + 8))
			          ->bfmeFind1024((int)&bfmeObjDAE[157]);
			created = (AptCreatedObject *)new Rva8CB6D0Derived((Rva8CB6D0Callback *)string);
		}
		else if (name->is("Date"))
			created = (AptCreatedObject *)new Rva8CB8C0Bounds(
			    nParams > 0 ? value(1)->toInteger() : -1, nParams > 1 ? value(2)->toInteger() : -1,
			    nParams > 2 ? value(3)->toInteger() : -1, nParams > 3 ? value(4)->toInteger() : -1,
			    nParams > 4 ? value(5)->toInteger() : -1, nParams > 5 ? value(6)->toInteger() : -1,
			    nParams > 6 ? value(7)->toInteger() : -1);
		else if (name->is("TextFormat"))
			created = (AptCreatedObject *)new Rva8CB820Derived(
			    nParams > 0 ? (int)value(1) : (int)g_bfmeFallbackDB,
			    floatBits(nParams > 1 ? value(2)->toNumber() : -1.0f),
			    nParams > 2 ? value(3)->toInteger() : -1, nParams > 3 ? value(4)->toInteger() : -1,
			    nParams > 4 ? value(5)->toInteger() : -1, nParams > 5 ? value(6)->toInteger() : -1,
			    nParams > 6 ? value(7)->toInteger() : 0, nParams > 7 ? value(8)->toInteger() : 0,
			    nParams > 8 ? (int)value(9) : (int)g_bfmeFallbackDB,
			    nParams > 9 ? value(10)->toInteger() : -1, nParams > 10 ? value(11)->toInteger() : -1,
			    nParams > 11 ? value(12)->toInteger() : -1, nParams > 12 ? value(13)->toInteger() : -1);
		else if (name->is("Color"))
			created = (AptCreatedObject *)new Rva008B4630((Rva008B4630Callback *)value(1));
		else if (name->is("MovieClip"))
			created = (AptCreatedObject *)new BfmeThingTB;
		else if (name->is("XML"))
		{
			if (nParams == 1)
				created = (AptCreatedObject *)new Rva008B38D0((Rva008B38F0Input *)value(1));
			else
				created = (AptCreatedObject *)new Rva008B38D0(0);
		}
		else if (name->is("LoadVars"))
			created = (AptCreatedObject *)new BfmeThingTG;
		else if (name->is("Error"))
		{
			if (nParams == 1)
			{
				BfmeStrVKI text;
				((Rva8CD130Value *)value(1))->getName((Rva8CD130String *)&text);
				created = (AptCreatedObject *)new Rva8CBB80Derived(text);
			}
			else
				created = (AptCreatedObject *)new Rva8CBB80Derived;
		}
		else
			created = (AptCreatedObject *)new Rva00899F00Base(0x1b, 8);

		created->addRef();
		AptObjectHash *hash = def->getHash();
		unsigned bits = hash->m_prototype.m_bits;
		AptValueMethods *prototype = (AptValueMethods *)(bits & ~1u);
		if (!prototype)
		{
			prototype = (AptValueMethods *)new Rva89ACB0Holder((BfmeHeld99CB0 *)def);
			((Gen_00899320 *)hash)->bfmeSet((BfmeTaggedItem *)prototype);
		}
		created->setHasClass(1);
		created->m_state |= 0x200;
		created->m_prototype.set(prototype);
		if (def->isObject() || def->isScriptFunction())
		{
			int count;
			unsigned *values = def->getValues(&count);
			if (count > 0)
			{
				unsigned *copy = (unsigned *)Rva008C5D70Alloc(count * 4);
				memcpy(copy, values, count * 4);
				created->setValues(copy, count);
			}
		}
		if (runConstructor)
		{
			m_constructed.m_values[m_constructed.m_count++] = created;
			created->addRef();
			((Rva008CF740 *)this)->run((Rva008CF740Value *)created, (Rva008CF740Value *)def, nParams);
			AptCreatedObject *top = m_stack.m_values[m_stack.m_count - 1];
			if (!top->marked())
				top->release();
			--m_stack.m_count;
			m_constructed.pop();
		}
		created->m_state &= ~0x200;
	}
	else
		((BfmeStackBB *)this)->bfmePopN(nParams);
	return (AptObject *)created;
}
