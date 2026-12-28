// ?Collect_Keys_009EF7D0@AssetManagerImpl@@QAE?AURva009F2140AssetSetGroup@@XZ
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// This file defines only the global wrapper Rva009EC050. The body described
// below, 0x009EF7D0, is defined in
// game/Libraries/Source/assetmanager/AssetRegistryKeySet009EF7D0.cpp.
//
// A member of the registry g_theAssetRegistry (0x0134FAAC) points at. The
// layout is the one the landed constructor ??0Gen_dtor_009eb9e0@@QAE@XZ
// size-checks: the critical section at +0x2C and the hash_map at +0x44 whose
// begin() is the pinned 0x009EE0F0. The retail caller at 0x009EC050 is the
// global wrapper that default-constructs the same 0x14-byte set group when the
// registry is absent, so the return is that group by value.
//
// Under the registry lock the body walks the +0x44 map with the native
// STLport iterator (the bucket skip is inlined) and inserts every key into a
// local set group, then returns a group copy-constructed from that tree with
// the count and flag re-armed the way the default constructor does. The
// address token stays in the method name: nothing names this body beyond
// what it does.
//
// Two ABI views, no new pins: the local tree is the pointer set whose
// insert_unique (0x00030413) and destructor (0x00015D7A -> 0x00140950) are
// already pinned, and the returned tree is spelled as the 4-byte-key tree
// whose copy constructor the ledger already names at 0x009EE8E0 (the same
// body the neighbouring Rva009EF6D0 copy and m009F0D40 call). Both trees are
// the 12-byte header/count/comparator STLport layout.

#define _STLP_USE_STATIC_LIB 1

#include <hash_map>
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <set>
#include <windows.h>

struct Gen_t_009f14c0_p12cd
{
	int a[3];
	Gen_t_009f14c0_p12cd();
	Gen_t_009f14c0_p12cd(const Gen_t_009f14c0_p12cd &);
	~Gen_t_009f14c0_p12cd();
	Gen_t_009f14c0_p12cd &operator=(const Gen_t_009f14c0_p12cd &);
};

struct Rva001408C0Target;
typedef Rva001408C0Target *Rva001408C0Key;
typedef _STL::set<Rva001408C0Key> Rva001408C0Set;

struct Gen_t_009ee8e0_k4
{
	int a[1];
	Gen_t_009ee8e0_k4();
	Gen_t_009ee8e0_k4(const Gen_t_009ee8e0_k4 &);
	Gen_t_009ee8e0_k4 &operator=(const Gen_t_009ee8e0_k4 &);
};
// Declared only: retail 0x00135D10 is emitted by Gen00135D10TreeCopy.cpp; the
// copy this TU would emit has an exception frame that retail lacks.
namespace _STL {
template <> _Rb_tree_node<Gen_t_009ee8e0_k4> *_Rb_tree<Gen_t_009ee8e0_k4, Gen_t_009ee8e0_k4,
	_Identity<Gen_t_009ee8e0_k4>, less<Gen_t_009ee8e0_k4>, allocator<Gen_t_009ee8e0_k4> >::_M_copy(
	_Rb_tree_node<Gen_t_009ee8e0_k4> *, _Rb_tree_node<Gen_t_009ee8e0_k4> *);
}

typedef _STL::_Rb_tree<Gen_t_009ee8e0_k4, Gen_t_009ee8e0_k4,
	_STL::_Identity<Gen_t_009ee8e0_k4>, _STL::less<Gen_t_009ee8e0_k4>,
	_STL::allocator<Gen_t_009ee8e0_k4> > KeyTreeCopyView009EE8E0;

struct Rva009F2140AssetSetGroup
{
	KeyTreeCopyView009EE8E0 m_tree;
	unsigned int m_count;
	bool m_active;
	unsigned char m_padding[3];

	__forceinline Rva009F2140AssetSetGroup()
	{
		volatile unsigned int &count = m_count;
		count = 0;
		m_active = true;
	}

	~Rva009F2140AssetSetGroup();	// retail 0x00141CC0, defined in Rva009EB960Ctor.cpp
	explicit Rva009F2140AssetSetGroup(const KeyTreeCopyView009EE8E0 &tree)
		: m_tree(tree)
	{
		clear();
	}

	__forceinline void clear()
	{
		m_count = 0;
		m_active = true;
	}
};

struct LocalKeySet009EF7D0
{
	Rva001408C0Set m_tree;
	unsigned int m_count;
	bool m_active;
	unsigned char m_padding[3];

	LocalKeySet009EF7D0() { clear(); }

	void clear()
	{
		m_count = 0;
		m_active = true;
	}
};

typedef std::hash_map<int, Gen_t_009f14c0_p12cd> GenHashMap14C0;

class CriticalSectionLock
{
public:
	explicit CriticalSectionLock(CRITICAL_SECTION *lock) : m_lock(lock)
	{
		EnterCriticalSection(m_lock);
	}
	~CriticalSectionLock()
	{
		LeaveCriticalSection(m_lock);
	}

	CRITICAL_SECTION *m_lock;
};

class AssetManagerImpl
{
public:
	Rva009F2140AssetSetGroup Collect_Keys_009EF7D0();

private:
	unsigned char m_unmodelled_000[0x2c];
	CRITICAL_SECTION m_lock2c;
	GenHashMap14C0 m_map44;
};

// Collect_Keys_009EF7D0 is defined in game/Libraries/Source/assetmanager/AssetRegistryKeySet009EF7D0.cpp.

class AssetRegistry;
extern "C" AssetRegistry *__identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A");
#define g_theAssetRegistry __identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A")

// ?Rva009EC050@@YA?AURva009F2140AssetSetGroup@@XZ
Rva009F2140AssetSetGroup Rva009EC050()
{
	if (g_theAssetRegistry == NULL)
		return Rva009F2140AssetSetGroup();
	return ((AssetManagerImpl *)g_theAssetRegistry)->Collect_Keys_009EF7D0();
}
