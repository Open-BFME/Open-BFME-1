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

// 0x01338748: the Apt stack, defined in Rva00C6DCC0StaticInit.cpp.
struct Rva008AE770Stack
{
	int m_count;
	int m_rva0133874C;
	AptValue **m_rva01338750;
};
extern Rva008AE770Stack Rva008AE770TheStack;

// 0x013379BC: the undefined value.
extern AptValue *g_bfmeFallbackDB;

// RVA 0x008A9E20: the character at an index of a UTF-8 string, as a new
// string value.
AptString *rva008A9E20CodepointStringValue(AptValue *value)
{
	Rva008AE770Stack &stk = Rva008AE770TheStack;
	AptValue **args = stk.m_rva01338750;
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
