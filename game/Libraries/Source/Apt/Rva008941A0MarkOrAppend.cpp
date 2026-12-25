// cl: /DNDEBUG /MD /EHsc /O2
//
// 0x008941A0: looks a name up in an Apt inline container of (name, state)
// records. A record in state 2 moves to state 3; a name that is not there yet
// is appended, in state 3 when the global manager already knows it and in
// state 1 when it does not. The BFME 2 counterpart is the playback-name list
// in PlaybackBufferResize.cpp. Class and method names are address-derived.
//
// The three helpers of the counted handle are declared throw(): only then does
// the compiler let the second append's locals share the handle's stack slot.

extern "C" int memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)

class Rva00894D90Accessor
{
public:
	static unsigned int decrement(int *value) throw();
};
void bfmeDropA(void *p) throw();

struct BfmeStringPool3AF0
{
	void *unused;
	void (__cdecl *free)(void *);
};
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

struct Rva008941A0Rep
{
	unsigned short refCount;
	unsigned short size;
	unsigned short maxSize;
	unsigned short hash;
	const char *text() const { return (const char *)this + 8; }
};

// One pointer to a counted buffer: the Apt library's own string.
class Rva008941A0Key
{
public:
	Rva008941A0Key(const Rva008941A0Key &other) : data(other.data) { ++data->refCount; }
	~Rva008941A0Key()
	{
		Rva008941A0Rep *old = data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}
	int size() const { return data->size; }
	__forceinline bool isEqualTo(const Rva008941A0Key *other) const
	{
		int otherSize = other->size();
		int mySize = size();
		if (mySize == otherSize)
		{
			if (data == other->data || memcmp(data->text(), other->data->text(), mySize) == 0)
				return true;
		}
		return false;
	}
	Rva008941A0Rep *data;
};

struct Rva00894120Item
{
	Rva00894120Item(const Rva008941A0Key &key, int state) : first(key), second(state) {}
	Rva008941A0Key first;
	int second;
};

class BfmeStrVKI;
class RefHandle008958D0
{
public:
	~RefHandle008958D0()
	{
		if (m_object && Rva00894D90Accessor::decrement((int *)m_object) == 0)
			bfmeDropA(m_object);
	}
	unsigned int *m_object;
};

class Rva00893030Manager
{
public:
	RefHandle008958D0 rva00895950(BfmeStrVKI *key) throw();
};
extern Rva00893030Manager *g_rva00893030Manager;

class Rva008941A0Iterator
{
public:
	// Position, begin and end, like the BFME 2 iterator; only the position is kept.
	Rva008941A0Iterator(Rva00894120Item *value, Rva00894120Item *, Rva00894120Item *) : m_item(value) {}
	__forceinline bool operator!=(const Rva008941A0Iterator &other) const { return m_item != other.m_item; }
	__forceinline Rva008941A0Iterator &operator++() { ++m_item; return *this; }
	__forceinline Rva00894120Item *operator->() const { return m_item; }
	Rva00894120Item *m_item;
};

class Rva00894120Vector
{
public:
	void find008941A0(void *param);
	void helper(void *first, void *last, void *position);

private:
	__forceinline Rva008941A0Iterator begin() const { return Rva008941A0Iterator(m_items, m_items, m_items + m_count); }
	__forceinline Rva008941A0Iterator end() const { return Rva008941A0Iterator(m_items + m_count, m_items, m_items + m_count); }
	__forceinline void insert(Rva00894120Item *const &first, Rva00894120Item *const &last, Rva00894120Item *const &position)
	{
		helper((void *)&first, (void *)&last, (void *)&position);
	}
	__forceinline void append(const Rva00894120Item &value)
	{
		Rva00894120Item *position = m_items + m_count;
		insert((Rva00894120Item *)&value, (Rva00894120Item *)&value + 1, position);
	}

	int m_count;
	int m_capacity;
	Rva00894120Item *m_items;
};

void Rva00894120Vector::find008941A0(void *param)
{
	const Rva008941A0Key *key = (const Rva008941A0Key *)param;
	const Rva008941A0Key &name = *key;

	for (Rva008941A0Iterator it = begin(); it != end(); ++it)
	{
		if (it->first.isEqualTo(&name))
		{
			if (it->second != 2)
				return;
			it->second = 3;
			return;
		}
	}

	bool found = g_rva00893030Manager->rva00895950((BfmeStrVKI *)param).m_object != 0;
	if (found)
		append(Rva00894120Item(name, 3));
	else
		append(Rva00894120Item(name, 1));
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?decrement@Rva00894D90Accessor@@SAIPAH@Z=?decrement@Rva00894D90Accessor@@SAIPAI@Z")
