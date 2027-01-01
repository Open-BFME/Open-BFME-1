// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x006AEE00: thiscall returning StringBase by hidden pointer.  If the
// ready byte at +0x630 is clear, run init.  Find in the tree at +0x64, maybe
// increment, then copy either the empty string or the payload at node+0x10.

template <typename T> class StringBase
{
	friend class Rva006AEE00;

	private:
	StringBase(const StringBase<T> &other);
public:
	~StringBase();

	private:
	void *m_data;
};

extern "C" StringBase<char> __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define g_Va01336E50 __identifier("?TheEmptyString@AsciiString@@2V1@A")

class AsciiString;
extern "C" void __identifier("??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@V1@U?$_Identity@VAsciiString@@@_STL@@U?$less@VAsciiString@@@3@V?$allocator@VAsciiString@@@3@@_STL@@ABEPAU?$_Rb_tree_node@VAsciiString@@@1@ABVAsciiString@@@Z")() throw(...);

class Rva006AEE00Tree
{
public:
	__forceinline void *find(void *key) const
	{
		union
		{
			void (*address)();
			void *(Rva006AEE00Tree::*member)(const AsciiString &) const;
		} target;
		target.address = &__identifier("??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@V1@U?$_Identity@VAsciiString@@@_STL@@U?$less@VAsciiString@@@3@V?$allocator@VAsciiString@@@3@@_STL@@ABEPAU?$_Rb_tree_node@VAsciiString@@@1@ABVAsciiString@@@Z");
		return (this->*target.member)(*static_cast<const AsciiString *>(key));
	}

	struct InsertResult
	{
		void *iterator;
		bool inserted;
		InsertResult() {}
		InsertResult(const InsertResult &other)
			: iterator(other.iterator), inserted(other.inserted) {}
	};

	InsertResult insert_unique(const StringBase<char> &key);
	void erase(void *root);

	struct Header
	{
		int color;
		void *parent;
		void *left;
		void *right;
	};

	void clearRaw()
	{
		erase(((Header *)header)->parent);
		((Header *)header)->left = header;
		((Header *)header)->parent = 0;
		((Header *)header)->right = header;
		count = 0;
	}

	void *header;
	int count;
};

class Rva006AEE00Info
{
public:
	virtual void vfn00();
	virtual const StringBase<char> *getName();

	char m_pad38[0x38 - 4];
	unsigned int m_flags;
	char m_pad84[0x84 - 0x3c];
	unsigned int m_lowPassCutoff;
};

#include <hash_map>
#include <set>

struct Rva006AEE00Less
{
	bool operator()(const StringBase<char> &, const StringBase<char> &) const;
};

struct Rva006AEE00Hash
{
	unsigned int operator()(const StringBase<char> &) const;
};

struct Rva006AEE00Equal
{
	bool operator()(const StringBase<char> &, const StringBase<char> &) const;
};

typedef _STL::set<StringBase<char>, Rva006AEE00Less> Rva006AEE00ActualSet;
typedef _STL::hash_map<StringBase<char>, Rva006AEE00Info *,
	Rva006AEE00Hash, Rva006AEE00Equal>
	Rva006AEE00ActualHashtable;

class Rva006AEE00Hashtable
{
public:
	struct Value
	{
		StringBase<char> first;
		Rva006AEE00Info *second;
	};

	struct Node
	{
		Node *next;
		Value value;
	};

	struct Iterator
	{
		Node *current;
		Rva006AEE00Hashtable *table;

		Iterator &operator++()
		{
			Node *next = current->next;
			current = next != 0 ? next : table->skipToNext(current);
			return *this;
		}
	};

	Iterator begin();
	unsigned int bucketCount() const
	{
		return (unsigned int)(m_finish - m_start);
	}

	unsigned int bucketNumber(const StringBase<char> &key) const
	{
		return bucketNumber(key, bucketCount());
	}

	unsigned int bucketNumber(const StringBase<char> &key, unsigned int count) const;

	Node *skipToNext(Node *current)
	{
		unsigned int bucket = bucketNumber(current->value.first);
		unsigned int count;
		count = bucketCount();
		Node *next = 0;
		while (next == 0 && ++bucket < count)
			next = reinterpret_cast<Node *>(m_start[bucket]);
		return next;
	}

	char m_pad00[4];
	void **m_start;
	void **m_finish;
	void **m_end;
	unsigned int m_count;
};

static __forceinline Rva006AEE00Hashtable::Node *
rva006AEE00Next(Rva006AEE00Hashtable::Node *current,
	Rva006AEE00Hashtable *table)
{
	Rva006AEE00Hashtable::Node *next;
	if (current->next)
		return current->next;
	unsigned int bucket = table->bucketNumber(current->value.first);
	unsigned int count = table->bucketCount();
	next = 0;
	while (next == 0 && ++bucket < count)
		next = reinterpret_cast<Rva006AEE00Hashtable::Node *>(
			table->m_start[bucket]);
	return next;
}

class Rva006AEE00
{
public:
	StringBase<char> get(void *key);
	StringBase<char> getPrev(void *key);

private:
	void init();

	char m_pad[0x64];
	Rva006AEE00Tree m_tree;
	char m_pad6C[0x630 - 0x6C];
	unsigned char m_ready;
};

StringBase<char> Rva006AEE00::get(void *key)
{
	if (!m_ready)
		init();
	void *it = m_tree.find(key);
	if (it != m_tree.header)
		it = _STL::_Rb_global<bool>::_M_increment((_STL::_Rb_tree_node_base *)it);
	void *header = m_tree.header;
	if (it == header)
	{
		it = *((void **)header + 2);
		if (it == header)
			return g_Va01336E50;
	}
	return *reinterpret_cast<StringBase<char> *>((char *)it + 0x10);
}

StringBase<char> Rva006AEE00::getPrev(void *key)
{
	if (!m_ready)
		init();
	if (m_tree.count == 0)
		return g_Va01336E50;
	void *it = m_tree.find(key);
	void *header = m_tree.header;
	if (it == *((void **)header + 2))
		it = header;
	it = _STL::_Rb_global<bool>::_M_decrement((_STL::_Rb_tree_node_base *)it);
	return *reinterpret_cast<StringBase<char> *>((char *)it + 0x10);
}

class Rva006AEE00TreeHeader
{
public:
	int color;
	void *parent;
	void *left;
	void *right;
};

// Rva006AEE00::init is defined in Rva006AEE00Init.cpp (0x006AECE0).
