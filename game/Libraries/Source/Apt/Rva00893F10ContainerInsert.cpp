// cl: /DNDEBUG /MD /EHsc /Oy
// Range insert of the inline-storage container whose resize is 0x00893CE0. The
// three iterators arrive by reference; the full path grows the storage and
// inserts again at the same offset.

struct BfmeStringData3AF0
{
	unsigned short m_refs;
};

struct BfmeStringPool3AF0
{
	void *m_pad;
	void (__cdecl *m_destroy)(BfmeStringData3AF0 *);
};

class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298
static inline BfmeStringData3AF0 *sharedEmptyString012D5298()
{
	return (BfmeStringData3AF0 *)&g_rva012D5298Empty;
}
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

struct Rva00892640Item
{
	Rva00892640Item();
	Rva00892640Item &operator=(const Rva00892640Item &other);	// 0x008924B0
	~Rva00892640Item();

	BfmeStringData3AF0 *m_handle;
	void *m_extra;
};

inline Rva00892640Item::Rva00892640Item()
{
	m_handle = sharedEmptyString012D5298();
	++m_handle->m_refs;
	m_extra = 0;
}

inline Rva00892640Item::~Rva00892640Item()
{
	BfmeStringData3AF0 *old = m_handle;
	--old->m_refs;
	if (old->m_refs == 0)
		g_rva01337A30AllocPair->m_destroy(old);
}

extern Rva00892640Item *Rva008926D0CopyItems(
	Rva00892640Item *first, Rva00892640Item *last,
	Rva00892640Item *dest);
extern Rva00892640Item *Rva00892730CopyItems(
	Rva00892640Item *first, Rva00892640Item *last,
	Rva00892640Item *dest);

class Gen_uw_00893e70
{
public:
	void resize(int new_capacity);

protected:
	unsigned m_count;
	int m_capacity;
	Rva00892640Item *m_items;
};

class Rva00894120Vector : public Gen_uw_00893e70
{
public:
	void helper(void *, void *, void *);

private:
	Rva00892640Item *begin() { return m_items; }
};

// ?helper@Rva00894120Vector@@QAEXPAX00@Z
void Rva00894120Vector::helper(void *first_p, void *last_p, void *where_p)
{
	Rva00892640Item *const &first = *(Rva00892640Item **)first_p;
	Rva00892640Item *const &last = *(Rva00892640Item **)last_p;
	Rva00892640Item *const &insert_p = *(Rva00892640Item **)where_p;
	int count = (int)(last - first);
	if (count == 0)
		return;

	int new_count = m_count + count;
	int capacity = m_capacity;
	if (new_count < capacity)
	{
		Rva00892640Item *old_end = m_items + m_count;
		Rva00892640Item *const &insert = insert_p;
		if (insert == old_end)
		{
			Rva008926D0CopyItems(first, last, old_end);
			m_items[new_count] = Rva00892640Item();
		}
		else
		{
			Rva00892730CopyItems(insert, old_end, m_items + ((insert - m_items) + count));
			Rva008926D0CopyItems(first, last, insert_p);
			m_items[new_count] = Rva00892640Item();
		}
		m_count = new_count;
		return;
	}

	int new_capacity = m_capacity * 2.0;
	if (new_capacity < new_count)
		new_capacity = new_count;

	Rva00892640Item *const &old_items = begin();
	int offset = (int)(insert_p - old_items);
	resize(new_capacity);
	{
		Rva00892640Item *const &items = begin();
		Rva00892640Item *where = items + offset;
		helper(first_p, last_p, &where);
	}
}
