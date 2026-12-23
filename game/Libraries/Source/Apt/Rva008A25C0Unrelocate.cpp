// ?run@Rva008A25C0Object@@QAEXPAX@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Reverse relocation of a loaded Apt animation, retail 0x008A25C0 (1496 B with
// its ten-entry jump table at +0x5B0). BFME 2 donor: AptAnimation.cpp
// rva006E5940. The forward pass is BfmeFixup2580::helper (0x008A2130), which
// turns stored offsets and indices into pointers; this body undoes it.
//
// The names are address-derived. The pinned one is what both matched callers
// use: BfmeDropObjectA::~BfmeDropObjectA and Rva00893030Manager::invoke.
//
//   * +0x0C/+0x10: counted table of entry pointers.
//   * +0x20/+0x24: counted 16-byte import records: two relocatable words, the
//     index of the entry they own, and a reference-counted handle.
//   * +0x28/+0x2C: counted 8-byte export records.
//   * +0x30: word cleared before and after the pass and handed by address to
//     the nested passes.
//   * 0x09876543 marks every live entry's second word before the entry pointer
//     itself becomes an offset again.

class Rva00894D90Accessor
{
public:
	static unsigned int decrement(unsigned int *value);
};

class Rva00894D80Accessor
{
public:
	static unsigned int increment(unsigned int *value);
};

__declspec(noinline) void bfmeDropA(void *value);

void rva008CC540ZeroThirdForwarder(void *a, void *b, void *c);

// Canonical callback cells; the call-site contract is applied by cast.
extern void (*g_bfmeSlot18VB)();
extern void (*g_bfmeSlot22VB)();
extern void (*g_bfmeSlot25VB)();
typedef void (__cdecl *AptFreeIdFn)(void *value);

// Reference-counted handle held by the +0x24 records.
class RefHandle008958D0
{
public:
	RefHandle008958D0() : m_item(0) {}

	~RefHandle008958D0()
	{
		if (m_item)
		{
			if (Rva00894D90Accessor::decrement((unsigned int *)m_item) == 0)
				bfmeDropA(m_item);
		}
	}

	RefHandle008958D0 &operator=(const RefHandle008958D0 &other)
	{
		if (&other != this)
		{
			if (m_item && Rva00894D90Accessor::decrement((unsigned int *)m_item) == 0)
				bfmeDropA(m_item);
			m_item = other.m_item;
			if (m_item)
				Rva00894D80Accessor::increment((unsigned int *)m_item);
		}
		return *this;
	}

	void *m_item;
};

struct Rva008A25C0Import
{
	int m_first;				// +0x00
	int m_second;				// +0x04
	int m_index;				// +0x08
	RefHandle008958D0 m_handle;	// +0x0C
};

struct Rva008A25C0Pair
{
	int m_offset;				// +0x00
	int m_value;				// +0x04
};

struct Rva008A25C0Entry
{
	int m_kind;					// +0x00
	int m_mark;					// +0x04
};

// Nested object at +8 of kinds 5 and 9.
class Rva008D3610Owner
{
public:
	void update(int base, void *flag);
};

struct Rva008A25C0Kind1 : Rva008A25C0Entry
{
	char m_pad08[0x10];
	void *m_resource;			// +0x18
};

struct Rva008A25C0Kind2 : Rva008A25C0Entry
{
	char m_pad08[0x2C];
	int m_offset34;				// +0x34
	int m_offset38;				// +0x38
};

struct Rva008A25C0Kind3 : Rva008A25C0Entry
{
	int m_offset08;				// +0x08
	int m_count;				// +0x0C
	int *m_entries;				// +0x10
};

// Kind 8: two entry references, turned back into entry-table indices.
struct Rva008A25C0Kind8 : Rva008A25C0Entry
{
	int m_first;				// +0x08
	int m_second;				// +0x0C
};

struct Rva008A25C0Kind4Link
{
	void *m_a;					// +0x00
	void *m_b;					// +0x04
	void *m_c;					// +0x08
	void *m_d;					// +0x0C
};

struct Rva008A25C0Kind4Frame
{
	int m_head;					// +0x00
	int m_entry;				// +0x04
	char m_pad08[0x3C];
};

struct Rva008A25C0Kind4 : Rva008A25C0Entry
{
	char m_pad08[0x1C];
	int m_offset24;				// +0x24
	int m_offset28;				// +0x28
	int m_frameCount;			// +0x2C
	Rva008A25C0Kind4Frame *m_frames;	// +0x30
	int m_pairCount;			// +0x34
	Rva008A25C0Pair *m_pairs;	// +0x38
	int m_link;					// +0x3C
};

struct Rva008A25C0Kind5 : Rva008A25C0Entry
{
	Rva008D3610Owner m_object;	// +0x08
};

struct Rva008A25C0Kind6 : Rva008A25C0Entry
{
	void *m_resource;			// +0x08
};

struct Rva008A25C0Kind10Item
{
	char m_pad00[0x34];
	int m_offset;				// +0x34
};

struct Rva008A25C0Kind10 : Rva008A25C0Entry
{
	char m_pad08[0x28];
	int m_count;				// +0x30
	Rva008A25C0Kind10Item *m_items;	// +0x34
};

class Gen_008A0690
{
public:
	int bfmeIndexOf(void *key) const;
};

class Rva008A25C0Object : public Gen_008A0690
{
public:
	void run(void *value);

	int findImport(int index) const
	{
		for (int j = 0; j < m_importCount; ++j)
			if (m_imports[j].m_index == index)
				return j;
		return -1;
	}

	int findEntry(int key) const
	{
		for (int j = 0; j < m_count; ++j)
			if ((int)m_entries[j] == key)
				return j;
		return -1;
	}

	char m_pad00[0x0C];
	int m_count;					// +0x0C
	Rva008A25C0Entry **m_entries;	// +0x10
	char m_pad14[0x0C];
	int m_importCount;				// +0x20
	Rva008A25C0Import *m_imports;	// +0x24
	int m_pairCount;				// +0x28
	Rva008A25C0Pair *m_pairs;		// +0x2C
	int m_flag;						// +0x30
};

// Turn a pointer back into an offset from the block base. The do/while is
// load-bearing: it decides where retail keeps the base in a register.
#define SLIDE(p) do { if (p) (int &)(p) -= base; } while (0)
#define KIND(T, i) ((Rva008A25C0##T *)m_entries[i])

void Rva008A25C0Object::run(void *value)
{
	int *flag = &m_flag;
	*flag = 0;

	int base = (int)value;
	int i;

	for (i = 0; i < m_count; ++i)
	{
		if (m_entries[i] && findImport(i) == -1)
		switch (m_entries[i]->m_kind)
		{
		case 8:
			KIND(Kind8, i)->m_first = findEntry(KIND(Kind8, i)->m_first);
			KIND(Kind8, i)->m_second = findEntry(KIND(Kind8, i)->m_second);
			break;

		case 4:
			{
				Rva008A25C0Kind4Link *link = (Rva008A25C0Kind4Link *)KIND(Kind4, i)->m_link;
				if (link)
				{
					if (link->m_b)
						link->m_b = (void *)bfmeIndexOf(link->m_b);
					if (link->m_d)
						link->m_d = (void *)bfmeIndexOf(link->m_d);
					if (link->m_a)
						link->m_a = (void *)bfmeIndexOf(link->m_a);
					if (link->m_c)
						link->m_c = (void *)bfmeIndexOf(link->m_c);
				}
				SLIDE(KIND(Kind4, i)->m_link);
			}
			break;
		}
	}

	{
	for (int i = 0; i < m_count; ++i)
	{
		if (m_entries[i] && findImport(i) == -1)
		switch (m_entries[i]->m_kind)
		{
		case 5:
		case 9:
			KIND(Kind5, i)->m_object.update(base, flag);
			break;

		case 1:
			((AptFreeIdFn)g_bfmeSlot25VB)(KIND(Kind1, i)->m_resource);
			KIND(Kind1, i)->m_resource = (void *)i;
			break;

		case 4:
			{
				SLIDE(KIND(Kind4, i)->m_offset24);
				SLIDE(KIND(Kind4, i)->m_offset28);
				{
					for (int k = 0; k < KIND(Kind4, i)->m_frameCount; ++k)
						KIND(Kind4, i)->m_frames[k].m_entry = findEntry(KIND(Kind4, i)->m_frames[k].m_entry);
				}
				SLIDE(KIND(Kind4, i)->m_frames);
				{
					for (int k = 0; k < KIND(Kind4, i)->m_pairCount; ++k)
					{
						rva008CC540ZeroThirdForwarder((void *)KIND(Kind4, i)->m_pairs[k].m_value, value, flag);
						SLIDE(KIND(Kind4, i)->m_pairs[k].m_value);
					}
				}
				SLIDE(KIND(Kind4, i)->m_pairs);
			}
			break;

		case 3:
			{
				SLIDE(KIND(Kind3, i)->m_offset08);
				for (int k = 0; k < KIND(Kind3, i)->m_count; ++k)
					KIND(Kind3, i)->m_entries[k] = findEntry(KIND(Kind3, i)->m_entries[k]);
				SLIDE(KIND(Kind3, i)->m_entries);
			}
			break;

		case 6:
			((AptFreeIdFn)g_bfmeSlot18VB)(KIND(Kind6, i)->m_resource);
			KIND(Kind6, i)->m_resource = (void *)i;
			break;

		case 2:
			SLIDE(KIND(Kind2, i)->m_offset34);
			SLIDE(KIND(Kind2, i)->m_offset38);
			break;

		case 7:
			((AptFreeIdFn)g_bfmeSlot22VB)(KIND(Kind6, i)->m_resource);
			KIND(Kind6, i)->m_resource = (void *)i;
			break;

		case 10:
			{
				for (int k = 0; k < KIND(Kind10, i)->m_count; ++k)
				{
					SLIDE(KIND(Kind10, i)->m_items[k].m_offset);
				}
				SLIDE(KIND(Kind10, i)->m_items);
			}
			break;
		}
	}
	}

	for (i = 0; i < m_importCount; ++i)
	{
		m_imports[i].m_handle = RefHandle008958D0();
		m_entries[m_imports[i].m_index] = 0;
	}

	for (i = 0; i < m_count; ++i)
	{
		if (m_entries[i])
		{
			m_entries[i]->m_mark = 0x09876543;
			SLIDE(m_entries[i]);
		}
	}

	SLIDE(m_entries);

	for (i = 0; i < m_importCount; ++i)
	{
		SLIDE(m_imports[i].m_first);
		SLIDE(m_imports[i].m_second);
	}

	for (i = 0; i < m_pairCount; ++i)
	{
		SLIDE(m_pairs[i].m_offset);
	}

	SLIDE(m_imports);
	SLIDE(m_pairs);

	*flag = 0;
}
