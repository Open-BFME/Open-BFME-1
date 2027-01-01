// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// The AptString members that retail has out of line.
// Evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
#include "AptString.h"

// The 16-byte member at 0x0089E1E0: whether the string's capacity is above
// its argument. Its own name is not known; it is called through this view.

// RVA 0x008A9B00. The base constructor and the string's are inline.
AptString::AptString() : AptValue(1), m_next(0)
{
}

// RVA 0x008A9830; the deleting form at 0x008A9B60 is the compiler's.
AptString::~AptString()
{
}

// RVA 0x008A9BE0, slot 2: back onto the free list. A string that grew
// past 0x21 characters of capacity is dropped for the shared empty one.
void AptString::slotAt08()
{
	m_next = (AptString *)g_rva01338478NodeHead;
	g_rva01338478NodeHead = (Rva008C3B60Node *)this;
	if (m_string.cmp(0x21))
	{
		EAStringData *old = m_string.data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_string.data = (EAStringData *)&g_rva012D5298Empty;
		++((EAStringData *)&g_rva012D5298Empty)->refCount;
	}
}

// RVA 0x008A9890, slot 3.
int AptString::slotAt0C()
{
	return 0;
}

// RVA 0x008A98A0, slot 4.
AptValue *AptString::slotAt10(int)
{
	return 0;
}

// RVA 0x008A9B90, slot 12: the same body as slot 2.
void AptString::slotAt30()
{
	m_next = (AptString *)g_rva01338478NodeHead;
	g_rva01338478NodeHead = (Rva008C3B60Node *)this;
	if (m_string.cmp(0x21))
	{
		EAStringData *old = m_string.data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_string.data = (EAStringData *)&g_rva012D5298Empty;
		++((EAStringData *)&g_rva012D5298Empty)->refCount;
	}
}

// The string natives. They follow the constructor in retail and are compiled
// where it is defined: the compiler sees that it cannot throw, and gives a
// new AptString no unwind state.
class BfmeUtf8Cursor0089F810
{
public:
	const unsigned char *after(int index) const;
};

class BfmeStrVKK
{
public:
	void bfmeTruncVKK(unsigned int size);
};

// A string object (type 42) keeps its string value at +0x20; the class
// that owns that field is not modelled here.
struct AptStringObjectView
{
	char m_lead[0x20];
	AptValue *m_indirect;
};

// 0x01338748: the Apt stack, defined in Rva00C6DCC0StaticInit.cpp. Only the
// count is declared: these bodies reproduce retail when the array at
// 0x01338750 is read as a location of its own, not as a member.
struct Rva008AE770Stack
{
	int m_count;
};
extern Rva008AE770Stack Rva008AE770TheStack;
#define APT_STACK_VALUES (*(AptValue ***)((char *)&Rva008AE770TheStack + 8))

// 0x013379BC: the undefined value.
extern AptValue *g_bfmeFallbackDB;

// RVA 0x008A9E20: the character at an index of a UTF-8 string, as a new
// string value.
AptString *rva008A9E20CodepointStringValue(AptValue *value)
{
	Rva008AE770Stack &stk = Rva008AE770TheStack;
	AptValue **args = APT_STACK_VALUES;
	int index = args[stk.m_count - 1]->toInteger();
	unsigned int type = value->m_flags & 0x3f;
	AptValue *source = value;
	if (type != 1)
		source = ((AptStringObjectView *)value)->m_indirect;
	const BfmeUtf8Cursor0089F810 *cursor = (const BfmeUtf8Cursor0089F810 *)&((AptString *)source)->m_string;
	if (index < 0)
	{
		return (AptString *)g_bfmeFallbackDB;
	}
	else
	{
		const unsigned char *p = cursor->after(index);
		if (!p)
			return (AptString *)g_bfmeFallbackDB;
		{
			EAStringC result;
			result.rva0089FDA0((const char *)p, 1);
			AptString *obj = (*(AptString **)&g_rva01338478NodeHead);
			if (obj)
			{
				(*(AptString **)&g_rva01338478NodeHead) = obj->m_next;
				obj->queueRelease();
				if (*(EAStringData **)&obj->m_string != sharedEmptyString012D5298())
					((BfmeStrVKK *)&obj->m_string)->bfmeTruncVKK(0);
			}
			else
			{
				AptString *fresh = new AptString;
				obj = fresh;
			}
			obj->m_string = result;
			return obj;
		}
	}
}

extern "C" int __cdecl sprintf(char *, const char *, ...);

// 0x0089E680 sets a string from text. The body is still filed under a
// placeholder class.
class BfmeStrVKI
{
public:
	void bfmeSetVKI(const char *text);
};

// A string built from text through 0x0089E680, with nothing stored first.
class AptTextString
{
public:
	AptTextString(const char *text) { ((BfmeStrVKI *)this)->bfmeSetVKI(text); }
	~AptTextString()
	{
		EAStringData *old = m_data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}
	EAStringData *m_data;
};

// RVA 0x008A9F70: the code point at an index of a UTF-8 string, in decimal,
// as a new string value.
AptString *rva008A9F70CodepointStringValue(AptValue *value) {
    Rva008AE770Stack& stk = Rva008AE770TheStack;
    AptValue** args = APT_STACK_VALUES;
    int index = args[stk.m_count - 1]->toInteger();
    unsigned int type = value->m_flags & 0x3f;
    AptValue *source = value;
    if (type != 1) source = ((AptStringObjectView *)value)->m_indirect;
    const BfmeUtf8Cursor0089F810 *cursor = (const BfmeUtf8Cursor0089F810 *)&((AptString *)source)->m_string;
    if (index < 0) {
        return (AptString *)g_bfmeFallbackDB;
    } else {
    const unsigned char *p = cursor->after(index);
    if (!p) return (AptString *)g_bfmeFallbackDB;
    unsigned char c = *p;
    int code;
    if (c <= 0x7f) code = c;
    else if ((c & 0xe0) == 0xc0) {
        code = c & 0x1f;
        code <<= 6;
        code |= p[1] & 0x3f;
    } else if ((c & 0xf0) == 0xe0) {
        unsigned char b1 = p[1];
        unsigned char b2 = p[2];
        code = c & 0x0f;
        code <<= 6;
        code |= b1 & 0x3f;
        code <<= 6;
        code |= b2 & 0x3f;
    } else {
        unsigned char b1 = p[1];
        unsigned char b2 = p[2];
        unsigned char b3 = p[3];
        code = c & 7;
        code <<= 6;
        code |= b1 & 0x3f;
        code <<= 6;
        code |= b2 & 0x3f;
        code <<= 6;
        code |= b3 & 0x3f;
    }
    char buffer[8];
    sprintf(buffer, "%d", code);
    {
    AptTextString result(buffer);
    AptString *obj = (*(AptString **)&g_rva01338478NodeHead);
    if (obj) {
        (*(AptString **)&g_rva01338478NodeHead) = obj->m_next;
        obj->queueRelease();
        if (*(EAStringData **)&obj->m_string != sharedEmptyString012D5298())
            ((BfmeStrVKK *)&obj->m_string)->bfmeTruncVKK(0);
    } else {
        AptString *fresh = new AptString;
        obj = fresh;
    }
    obj->m_string = *(EAStringC *)&result;
    return obj;
    }
    }
}

class Rva8CD130String;
class Rva8CD130Value
{
public:
	void getName(Rva8CD130String *output);
};

// A string value off the free list, emptied, or a new one.
static __forceinline AptString *acquireString()
{
	AptString *result;
	AptString *obj = (*(AptString **)&g_rva01338478NodeHead);
	if (obj)
	{
		(*(AptString **)&g_rva01338478NodeHead) = obj->m_next;
		obj->queueRelease();
		if (*(EAStringData **)&obj->m_string != sharedEmptyString012D5298())
			((BfmeStrVKK *)&obj->m_string)->bfmeTruncVKK(0);
		result = obj;
	}
	else
	{
		AptString *fresh = new AptString;
		result = fresh;
	}
	return result;
}

// An argument, counted from the top of the stack.
#define APT_STACK_ARGUMENT(index) (APT_STACK_VALUES[Rva008AE770TheStack.m_count - (index)])

// RVA 0x008AA420: the text between two indices, negative ones counted from
// the end.
AptString *sliceValue008AA420(Rva8CD130Value *value, int count)
{
	EAStringC text;
	int start = -1;
	int length = 9999999;
	if (!count)
		return (AptString *)g_bfmeFallbackDB;
	if (count >= 1)
		start = APT_STACK_ARGUMENT(1)->toInteger();
	if (count >= 2)
		length = APT_STACK_ARGUMENT(2)->toInteger();
	value->getName((Rva8CD130String *)&text);
	int total = text.bfmeUtf8Length();
	if (start < 0)
		start += total;
	if (length < 0)
		length += total;
	if (start < 0)
		start = 0;
	if (length < 0)
		length = 0;
	if (start >= total)
		start = total;
	if (length >= total)
		length = total;
	EAStringC result;
	result = text.utf8Mid0089FBC0(start, length - start);
	AptString *obj = acquireString();
	obj->m_string = result;
	return obj;
}

// RVA 0x008AAB20: the text from an index for a count.
AptString *substringValue008AAB20(Rva8CD130Value *value, int count)
{
	EAStringC text;
	int start = -1;
	int length = 9999999;
	if (!count)
		return (AptString *)g_bfmeFallbackDB;
	if (count >= 1)
		start = APT_STACK_ARGUMENT(1)->toInteger();
	if (count >= 2)
		length = APT_STACK_ARGUMENT(2)->toInteger();
	value->getName((Rva8CD130String *)&text);
	int total = text.bfmeUtf8Length();
	if (start < 0)
		start += total;
	AptString *obj = acquireString();
	obj->m_string = text.utf8Mid0089FBC0(start, length);
	return obj;
}

// RVA 0x008AACF0: the text between two indices, swapped when out of order.
AptString *substringBoundsValue008AACF0(Rva8CD130Value *value, int count)
{
	EAStringC text;
	int start = -1;
	int length = 9999999;
	if (!count)
		return (AptString *)g_bfmeFallbackDB;
	if (count >= 1)
		start = APT_STACK_ARGUMENT(1)->toInteger();
	if (count >= 2)
		length = APT_STACK_ARGUMENT(2)->toInteger();
	if (start > length)
	{
		int swap = length;
		length = start;
		start = swap;
	}
	if (start < 0)
		start = 0;
	if (length < 0)
		length = 0;
	if (start > length)
	{
		int swap = length;
		length = start;
		start = swap;
	}
	value->getName((Rva8CD130String *)&text);
	AptString *obj = acquireString();
	obj->m_string = text.utf8Mid0089FBC0(start, length - start);
	return obj;
}

// The two case mappings at 0x008A00C0 and 0x008A01F0 are still filed under
// placeholder classes.
class BfmeUtf8String008A00C0
{
public:
	BfmeUtf8String008A00C0 &map();
};

class BfmeUtf8String008A01F0
{
public:
	BfmeUtf8String008A01F0 &map();
};

class BfmeE1233;

// RVA 0x008AAEC0: the text mapped through 0x008A00C0, as a new string value.
AptString *rva8AAEC0MakeString(BfmeE1233 *source)
{
	EAStringC name;
	((Rva8CD130Value *)source)->getName((Rva8CD130String *)&name);
	((BfmeUtf8String008A00C0 *)&name)->map();
	AptString *object = acquireString();
	object->m_string = name;
	return object;
}

// RVA 0x008AAFD0: the text mapped through 0x008A01F0, as a new string value.
AptString *rva008AAFD0Make(BfmeE1233 *source)
{
	EAStringC name;
	((Rva8CD130Value *)source)->getName((Rva8CD130String *)&name);
	((BfmeUtf8String008A01F0 *)&name)->map();
	AptString *object = acquireString();
	object->m_string = name;
	return object;
}

// 0x0089E8A0 appends a string. The body is still filed under a placeholder
// class.
class BfmeStrVKJ
{
public:
	BfmeStrVKJ *bfmeAssignVKJ(const BfmeStrVKJ &other);
};

class BfmeHostEAW;

// RVA 0x008AA130: the owner's text with the text of each argument appended.
Rva008C3B60Node *rva008AA130(BfmeHostEAW *first, int count)
{
	EAStringC result;
	((Rva8CD130Value *)first)->getName((Rva8CD130String *)&result);
	int index = 0;
	if (count > 0)
	{
		do
		{
			{
				EAStringC text;
				AptValue *value = APT_STACK_VALUES[Rva008AE770TheStack.m_count - index - 1];
				((Rva8CD130Value *)value)->getName((Rva8CD130String *)&text);
				((BfmeStrVKJ *)&result)->bfmeAssignVKJ(*(const BfmeStrVKJ *)&text);
			}
			++index;
		} while (index < count);
	}
	AptString *node = acquireString();
	node->m_string = result;
	return (Rva008C3B60Node *)node;
}

// RVA 0x008AA2B0: a string of the code points the arguments give.
Rva008C3B60Node *rva008AA2B0(int unused, int count)
{
	EAStringC result(count + count);
	int index = 0;
	if (count > 0)
	{
		do
		{
			int value = APT_STACK_VALUES[Rva008AE770TheStack.m_count - index - 1]->toInteger();
			{
				EAStringC text;
				{
					text.UTF8_Initialize008A0320(value);
				}
				((BfmeStrVKJ *)&result)->bfmeAssignVKJ(*(const BfmeStrVKJ *)&text);
			}
			++index;
		} while (index < count);
	}
	AptString *node = acquireString();
	node->m_string = result;
	return (Rva008C3B60Node *)node;
}

// 0x0089FF80 finds text in a string from a start index. The body is filed
// under this class name in string/EAString.cpp.
class Rva8CD130String
{
public:
	int find0089FF80(const char *text, int start);
};

// RVA 0x008A9C30: the index of the argument's text in the owner's text,
// searched from an optional start.
AptInteger *findStringValue008A9C30(Rva8CD130Value *value, int count)
{
	EAStringC text;
	EAStringC needle;
	int start = 0;
	value->getName((Rva8CD130String *)&text);
	if (!count)
		return (AptInteger *)g_bfmeFallbackDB;
	Rva8CD130Value *top = (Rva8CD130Value *)APT_STACK_ARGUMENT(1);
	top->getName((Rva8CD130String *)&needle);
	if (count == 2)
	{
		start = APT_STACK_ARGUMENT(2)->toInteger();
		if (start < 0)
			start = 0;
	}
	int found = ((Rva8CD130String *)&text)->find0089FF80(needle.GetInternalBuffer(), start);
	return AptInteger::createInline(found);
}
