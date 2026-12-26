// Open-BFME5: STLport vector<T>::_M_insert_overflow for the 32-byte
// Gen_003B1A30 payload vector. The retail body reallocates storage, copies
// the prefix, constructs the inserted run, copies the suffix, destroys the
// old storage, and rewrites the three vector pointers.

struct Rva003B11E0Element
{
	char m_body[ 32 ];
};

struct P6Elem003B1A30;
void __cdecl Bfme003B1A30Construct(P6Elem003B1A30 *, const P6Elem003B1A30 &);
// Nothing defines this name; its pin is the five-byte ILT ?j_0000f9a2@@YAXXZ
// (game/gen_small/thunks_007.cpp, matched gen-thunk, target 0x007a84e0), so bind it there.
#pragma comment(linker, "/alternatename:?Bfme003B1A30Construct@@YAXPAUP6Elem003B1A30@@ABU1@@Z=?j_0000f9a2@@YAXXZ")

class Gen_003AFDA0 { public: void bfmeDestroy(); };

namespace _STL
{
struct __false_type
{
};

template <class Type>
class allocator
{
};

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
static inline void *vectorLargeAllocate(unsigned int bytes) { return ::operator new(bytes); }
static inline void *vectorSmallAllocate(unsigned int bytes) { return __node_alloc<true, 0>::_M_allocate(bytes); }

template <class Type>
__forceinline void BfmeElementConstruct(Type *destination, const Type &value)
{
	Bfme003B1A30Construct(reinterpret_cast<P6Elem003B1A30 *>(destination), reinterpret_cast<const P6Elem003B1A30 &>(value));
}

template <class Type>
__forceinline Type *uninitialized_copy(Type *first, Type *last, Type *result)
{
	if (first != last)
	{
		do
		{
			BfmeElementConstruct(result, *first);
			++first;
			++result;
		}
		while (first != last);
	}
	return result;
}

template <class Type>
__forceinline Type *uninitialized_fill_n(Type *result, unsigned int count, const Type &value)
{
	for (; count > 0; --count)
	{
		BfmeElementConstruct(result, value);
		++result;
	}
	return result;
}

template <class Type, class Allocator>
class vector
{
public:
	void push_back(const Type &value);

protected:
	void _M_insert_overflow(Type *position, const Type &value,
		const __false_type &, unsigned int fillLength, bool atEnd);
	void _M_clear();

	Type *_M_start;
	Type *_M_finish;
	Type *_M_end_of_storage;
};

template <class Type, class Allocator>
void vector<Type, Allocator>::_M_insert_overflow(
	Type *position, const Type &value, const __false_type &,
	unsigned int fillLength, bool atEnd)
{
	unsigned int oldSize = (unsigned int)(_M_finish - _M_start);
	const unsigned int &growth = oldSize < fillLength ? fillLength : oldSize;
	unsigned int length = growth + oldSize;

	Type *newStart;
	if (length)
	{
		unsigned int bytes = length * sizeof(Type);
		if (bytes > 128)
			newStart = (Type *)vectorLargeAllocate(bytes);
		else
			newStart = (Type *)vectorSmallAllocate(bytes);
	}
	else
	{
		newStart = 0;
	}

	Type *newFinish = uninitialized_copy(_M_start, position, newStart);

	if (fillLength == 1)
	{
		BfmeElementConstruct(newFinish, value);
		++newFinish;
	}
	else
	{
		newFinish = uninitialized_fill_n(newFinish, fillLength, value);
	}

	if (!atEnd)
	{
		Type *last = _M_finish;
		if (position != last)
			newFinish = uninitialized_copy(position, last, newFinish);
	}

	reinterpret_cast<Gen_003AFDA0 *>(this)->bfmeDestroy();

	_M_finish = newFinish;
	_M_start = newStart;
	_M_end_of_storage = newStart + length;
}

// Retail 0x003B11E0 (62 B): push_back appends in place or grows through the body above.
template <class Type, class Allocator>
void vector<Type, Allocator>::push_back(const Type &value)
{
	if (_M_finish != _M_end_of_storage)
	{
		BfmeElementConstruct(_M_finish, value);
		++_M_finish;
	}
	else
		_M_insert_overflow(_M_finish, value, __false_type(), 1, true);
}

// ?_M_insert_overflow@?$vector@URva003B11E0Element@@V?$allocator@URva003B11E0Element@@@_STL@@@_STL@@IAEXPAURva003B11E0Element@@ABU3@ABU__false_type@2@I_N@Z
template class vector<Rva003B11E0Element, allocator<Rva003B11E0Element> >;
}
