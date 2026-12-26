// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS

struct Rva003B1280Element
{
	char m_body[0x10];
};

struct P6Elem003B1A80;
void __cdecl Bfme003B1A80Construct(P6Elem003B1A80 *, const P6Elem003B1A80 &);
// Nothing defines this name; its pin is the five-byte ILT ?j_00013b79@@YAXXZ
// (game/gen_small/thunks_009.cpp, matched gen-thunk, target 0x007a85c0), so bind it there.
#pragma comment(linker, "/alternatename:?Bfme003B1A80Construct@@YAXPAUP6Elem003B1A80@@ABU1@@Z=?j_00013b79@@YAXXZ")

void *__cdecl operator new(unsigned int bytes);

class Gen_003AFF10
{
public:
	void bfmeDestroy();
};

namespace _STL
{
struct __false_type
{
};

template <class Type>
class allocator
{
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

template <class Type>
__forceinline void construct(Type *destination, const Type &value)
{
	Bfme003B1A80Construct(
		reinterpret_cast<P6Elem003B1A80 *>(destination),
		reinterpret_cast<const P6Elem003B1A80 &>(value));
}

template <class Type>
__forceinline Type *uninitialized_copy(Type *first, Type *last, Type *result)
{
	if (first != last)
	{
		do
		{
			construct(result, *first);
			++first;
			++result;
		}
		while (first != last);
	}
	return result;
}

template <class Type>
__forceinline Type *uninitialized_fill_n(Type *result, unsigned int count,
	const Type &value)
{
	for (; count > 0; --count)
	{
		construct(result, value);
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
void vector<Type, Allocator>::_M_insert_overflow(Type *position,
	const Type &value, const __false_type &, unsigned int fillLength,
	bool atEnd)
{
	unsigned int oldSize = (unsigned int)(_M_finish - _M_start);
	const unsigned int &growth = oldSize < fillLength ? fillLength : oldSize;
	unsigned int length = growth + oldSize;

	Type *newStart;
	if (length)
	{
		unsigned int bytes = length * sizeof(Type);
		if (bytes > 128)
			newStart = (Type *)operator new(bytes);
		else
			newStart = (Type *)nodePoolAllocate(bytes);
	}
	else
	{
		newStart = 0;
	}

	Type *newFinish = uninitialized_copy(_M_start, position, newStart);

	if (fillLength == 1)
	{
		construct(newFinish, value);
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

	reinterpret_cast<Gen_003AFF10 *>(this)->bfmeDestroy();

	_M_finish = newFinish;
	_M_start = newStart;
	_M_end_of_storage = newStart + length;
}

// Retail 0x003B1280 (62 B): push_back appends in place or grows through the body above.
template <class Type, class Allocator>
void vector<Type, Allocator>::push_back(const Type &value)
{
	if (_M_finish != _M_end_of_storage)
	{
		construct(_M_finish, value);
		++_M_finish;
	}
	else
		_M_insert_overflow(_M_finish, value, __false_type(), 1, true);
}
}

template class _STL::vector<Rva003B1280Element,
	_STL::allocator<Rva003B1280Element> >;
