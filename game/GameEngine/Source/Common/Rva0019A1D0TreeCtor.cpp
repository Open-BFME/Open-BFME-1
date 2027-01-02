// cl: /DNDEBUG /MD /EHsc

class _Rb_treeBodyView {};
extern "C" void __identifier( "??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@@2@@_STL@@QAE@XZ" )() throw( ... );

namespace _STL
{

template <class Type> class allocator {};
template <class First, class Second> struct pair {};
template <class Pair> struct _Select1st {};
template <class Type> struct less {};

struct _Rb_tree_node_base
{
	char _M_color;
	char _M_pad[3];
	_Rb_tree_node_base *_M_parent;
	_Rb_tree_node_base *_M_left;
	_Rb_tree_node_base *_M_right;
};

// STLport's node allocator entry point is the private
// _STL::__node_alloc<true, 0>::_M_allocate (retail 0x0082E540); this
// TU-local helper reaches it under its real name.
static void *nodePoolAllocate(unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void *nodePoolAllocate(unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
};
static inline void *nodePoolAllocate(unsigned int bytes) { return __node_alloc<true, 0>::_M_allocate(bytes); }

template <class Key, class Value, class KeyOfValue, class Compare, class Alloc>
class _Rb_tree
{
public:
	_Rb_tree()
	{
		_M_header = 0;
		_M_header = (_Rb_tree_node_base *)nodePoolAllocate(0x1C);
		_M_node_count = 0;
		_M_header->_M_color = 0;
		_M_header->_M_parent = 0;
		_M_header->_M_left = _M_header;
		_M_header->_M_right = _M_header;
	}
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~_Rb_tree()
	{
		union { void ( *symbol )(); void ( _Rb_treeBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@@2@@_STL@@QAE@XZ" );
		( ( ( _Rb_treeBodyView * )( void * )this )->*call.member )();
	}

	_Rb_tree_node_base *_M_header;
	unsigned int _M_node_count;
	Compare _M_key_compare;
};

}

struct Rva00196D90Element;
namespace _STL
{
template<class T, class Alloc>
class vector
{
public:
	explicit vector(unsigned int count);
private:
	T *m_start;
	T *m_finish;
	T *m_end;
};
}

class Rva0019A1D0Owner
{
public:
	Rva0019A1D0Owner();

private:
	_STL::_Rb_tree<int, int, _STL::_Select1st<int>, _STL::less<int>, _STL::allocator<int> > m_tree;
	_STL::vector<Rva00196D90Element, _STL::allocator<Rva00196D90Element> > m_member;
	short m_a;
	short m_b;
};

Rva0019A1D0Owner::Rva0019A1D0Owner()
	: m_member(1)
{
	m_a = 0;
	m_b = 0;
}
