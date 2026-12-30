// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Two tree destructors of the file library: ArchiveFileSystem's 0x009C9570 and ArchiveFile's
// 0x009CF1E0. They belong to those two files. Each directory type holds a map of itself, and there
// retail calls clear() where our compile of the files pastes it in (124 bytes, not 83); 23 orders of the
// same code made no difference. Here clear() is only declared, so the call stays.
// The node is 0x30 bytes: 16 of node base, 4 of key and 28 of ArchivedDirectoryInfo.

#include "ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ArchiveFileSystem.h
class ArchivedDirectoryInfo
{
	char m_bfmeBody[28];
};

class DetailedArchivedDirectoryInfo
{
	char m_bfmeBody[28];
};

namespace _STL
{

// The node allocator's pool entry points are private STLport members
// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540, _M_deallocate at
// 0x0082E5F0); these TU-local helpers reach them under their real names.
template <bool __threads, int __inst> class __node_alloc;
static void nodePoolDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void nodePoolDeallocate(void *, unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }

template <class T>
class allocator
{
public:
	void deallocate(T *p, unsigned int n)
	{
		if (p != 0)
			_STL::nodePoolDeallocate(p, n * sizeof(T));
	}
};

// pair, less and _Select1st are structs, not classes: the retail name spells
// them U while allocator stays V.
template <class T1, class T2>
struct pair
{
	T1 first;
	T2 second;
};

template <class T>
struct less {};

template <class T>
struct _Select1st {};

struct _Rb_tree_node_base
{
	int _M_color;
	_Rb_tree_node_base *_M_parent;
	_Rb_tree_node_base *_M_left;
	_Rb_tree_node_base *_M_right;
};

template <class T>
struct _Rb_tree_node : public _Rb_tree_node_base
{
	T _M_value_field;
};

template <class Pointer, class Value, class Alloc>
class _STLP_alloc_proxy : public Alloc
{
public:
	Pointer _M_data;					// +0x00
};

template <class T, class Alloc>
struct _Rb_tree_base
{
	typedef _Rb_tree_node<T> _Node;

	~_Rb_tree_base(void)
	{
		_M_header.deallocate(_M_header._M_data, 1);
	}

	_STLP_alloc_proxy<_Node *, _Node, allocator<_Node> > _M_header;
};

template <class Key, class Value, class KeyOfValue, class Compare, class Alloc>
class _Rb_tree : public _Rb_tree_base<Value, Alloc>
{
public:
	~_Rb_tree(void) { clear(); }

	void clear(void);					// retail 0x009CAC00 and 0x009D0E20
};

}

typedef _STL::pair<const AsciiString, ArchivedDirectoryInfo> BfmeArchivedDirEntry;

typedef _STL::_Rb_tree<AsciiString, BfmeArchivedDirEntry,
	_STL::_Select1st<BfmeArchivedDirEntry>, _STL::less<AsciiString>,
	_STL::allocator<BfmeArchivedDirEntry> > BfmeArchivedDirTree;

// The destructor is only emitted if something reaches it, and a pseudo-
// destructor call on its own gets inlined into the caller instead.
namespace _STL
{
template class _Rb_tree<AsciiString, BfmeArchivedDirEntry,
	_Select1st<BfmeArchivedDirEntry>, less<AsciiString>,
	allocator<BfmeArchivedDirEntry> >;
template class _Rb_tree<AsciiString, pair<const AsciiString, DetailedArchivedDirectoryInfo>,
	_Select1st<pair<const AsciiString, DetailedArchivedDirectoryInfo> >, less<AsciiString>,
	allocator<pair<const AsciiString, DetailedArchivedDirectoryInfo> > >;
}
