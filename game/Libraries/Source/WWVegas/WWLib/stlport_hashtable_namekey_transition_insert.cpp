// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: _STL::hashtable<pair<const NameKeyType, Transition *(*)()> >::_M_insert,
// retail 0x0048B2C0, 111 bytes. The body carried only a machine byte-dump row;
// targets/game/reverse/reloc_names.csv holds the name with identity=real.
//
// The layout falls out of the offsets. Three empty functors sit at +0 and pad
// to four, then the bucket vector's three pointers at +4, +8 and +0x0C, and
// the element count at +0x10.
//
// The bucket index is computed inline as a plain divide: rts::hash<NameKeyType>
// is the identity, so the key is read straight out of the pair and taken modulo the
// bucket count. The node is 12 bytes -- one next pointer and the eight-byte
// pair -- and the value is copy-constructed through an out-of-line _Construct,
// which is why the next pointer is cleared before the call and only linked to
// the old bucket head afterwards.
//
// There is no unwind frame, so this translation unit is built without
// exceptions and STLport's try around the construct is gone.



// Retail ILT 0x0000266C -> resize at 0x0048A970 uses ECX and RET4.
extern "C" void __cdecl __identifier("?resize@?$hashtable@URva0048A970Value@@IU?$hash@I@_STL@@URva0048A970ExtractKey@@U?$equal_to@I@3@V?$allocator@URva0048A970Value@@@3@@_STL@@QAEXI@Z")() throw(...);

#include "../../../../GameEngine/Include/Common/NameKeyType.h"

class Transition;

typedef Transition *(*BfmeTransitionFactory)(void);

namespace rts
{

template <class T>
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/STLTypedefs.h
struct hash
{
	unsigned int operator()(const T &x) const { return (unsigned int)x; }
};

// equal_to comes from rts too, not from _STL: retail's name back-references a
// different namespace for it than for _Select1st.
template <class T>
struct equal_to {};

}

namespace _STL
{

// The node allocator's own _M_allocate is private in STLport, so the call is
// spelled through the free-function name the ledger already pins on the same
// body at 0x0082E540.
// The node allocator's pool entry points are private STLport members
// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540, _M_deallocate at
// 0x0082E5F0); these TU-local helpers reach them under their real names.
template <bool __threads, int __inst> class __node_alloc;
static void *vectorSmallAllocate(unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void *vectorSmallAllocate(unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void *vectorSmallAllocate(unsigned int bytes) { return __node_alloc<true, 0>::_M_allocate(bytes); }

template <class T1, class T2>
struct pair
{
	typedef T1 first_type;

	T1 first;
	T2 second;
};


template <class T>
struct _Select1st
{
	const typename T::first_type &operator()(const T &x) const { return x.first; }
};

template <class T>
class allocator {};

// _M_buckets is a vector of void*, not of node pointers, and its size and its
// indexing go through separate inline accessors -- which is why retail reloads
// the start pointer after the divide instead of keeping it live.
class _BucketVector
{
public:
	unsigned int size(void) const { return (unsigned int)(_M_finish - _M_start); }

	void *&operator[](unsigned int n) { return *(_M_start + n); }
	void *const &operator[](unsigned int n) const { return *(_M_start + n); }

	void **_M_start;					// +0x00
	void **_M_finish;					// +0x04
	void **_M_end_of_storage;				// +0x08
};

template <class V>
struct _Hashtable_node
{
	_Hashtable_node<V> *_M_next;
	V _M_val;
};

template <class T1, class T2>
void _Construct(T1 *p, const T2 &value);			// ILT 0x0003D122

template <class Value, class Key, class HashFcn, class ExtractKey, class EqualKey, class Alloc>
class hashtable
{
public:
	typedef unsigned int size_type;
	typedef _Hashtable_node<Value> _Node;

	Value &_M_insert(const Value &obj);

private:
	size_type _M_bkt_num_key(const Key &key) const
	{
		return _M_hash(key) % _M_buckets.size();
	}

	size_type _M_bkt_num(const Value &obj) const
	{
		return _M_bkt_num_key(_M_get_key(obj));
	}

	_Node *_M_new_node(const Value &obj)
	{
		_Node *n = (_Node *)vectorSmallAllocate(sizeof(_Node));
		n->_M_next = 0;
		_Construct(&n->_M_val, obj);
		return n;
	}

	HashFcn _M_hash;					// +0x00
	EqualKey _M_equals;
	ExtractKey _M_get_key;
	_BucketVector _M_buckets;				// +0x04
	size_type _M_num_elements;				// +0x10
};

template <class Value, class Key, class HashFcn, class ExtractKey, class EqualKey, class Alloc>
Value &hashtable<Value, Key, HashFcn, ExtractKey, EqualKey, Alloc>::_M_insert(const Value &obj)
{
	union
	{
		void (__cdecl *symbol)();
		void (hashtable::*member)(size_type);
	} grow;
	grow.symbol = &__identifier("?resize@?$hashtable@URva0048A970Value@@IU?$hash@I@_STL@@URva0048A970ExtractKey@@U?$equal_to@I@3@V?$allocator@URva0048A970Value@@@3@@_STL@@QAEXI@Z");
	(this->*grow.member)(_M_num_elements + 1);

	size_type n = _M_bkt_num(obj);
	_Node *first = (_Node *)_M_buckets[n];
	_Node *tmp = _M_new_node(obj);
	tmp->_M_next = first;
	_M_buckets[n] = tmp;
	++_M_num_elements;
	return tmp->_M_val;
}

typedef pair<const NameKeyType, BfmeTransitionFactory> BfmeTransitionPair;

template BfmeTransitionPair &hashtable<BfmeTransitionPair, NameKeyType,
	rts::hash<NameKeyType>, _Select1st<BfmeTransitionPair>, rts::equal_to<NameKeyType>,
	allocator<BfmeTransitionPair> >::_M_insert(const BfmeTransitionPair &);

}
