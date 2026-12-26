// cl: /O2 /DNDEBUG /MD /EHs-c-

struct Rva0019E270Element
{
	unsigned char m_data[12];
};

void *operator new(unsigned int bytes);

// Retail reaches the element copy and _M_clear through these incremental-link
// thunks; their bodies are still ledgered under other placeholder types.
extern void j_0001124d();
extern void j_00041709();

namespace _STL
{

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

struct __false_type
{
};

template <class Type>
class allocator
{
};

template <class Type>
static __forceinline void _Construct(Type *destination, const Type &value)
{
	typedef void (__cdecl *Copy)(Type *, const Type &);
	((Copy)(void *)j_0001124d)(destination, value);
}

template <class Type>
__forceinline Type *uninitialized_copy(Type *first, Type *last, Type *result)
{
	if (first != last)
	{
		do
		{
			_Construct(result, *first);
			++first;
			++result;
		} while (first != last);
	}
	return result;
}

template <class Type>
__forceinline Type *uninitialized_fill_n(Type *result, unsigned int count,
	const Type &value)
{
	for (; count > 0; --count)
	{
		_Construct(result, value);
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

	Type *m_start;
	Type *m_finish;
	Type *m_end_of_storage;
};

template <class Type, class Allocator>
void vector<Type, Allocator>::_M_insert_overflow(
	Type *position, const Type &value, const __false_type &,
	unsigned int fillLength, bool atEnd)
{
	unsigned int oldSize = (unsigned int)(m_finish - m_start);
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

	Type *newFinish = uninitialized_copy(m_start, position, newStart);

	if (fillLength == 1)
	{
		_Construct(newFinish, value);
		++newFinish;
	}
	else
	{
		newFinish = uninitialized_fill_n(newFinish, fillLength, value);
	}

	if (!atEnd)
		newFinish = uninitialized_copy(position, m_finish, newFinish);

	typedef void (vector<Type, Allocator>::*Clear)();
	union { void (*thunk)(); Clear call; } clear = { j_00041709 };
	(this->*clear.call)();

	m_finish = newFinish;
	m_start = newStart;
	m_end_of_storage = newStart + length;
}

// Retail 0x0019E270 (62 B): push_back appends in place or grows through the body above.
template <class Type, class Allocator>
void vector<Type, Allocator>::push_back(const Type &value)
{
	if (m_finish != m_end_of_storage)
	{
		_Construct(m_finish, value);
		++m_finish;
	}
	else
		_M_insert_overflow(m_finish, value, __false_type(), 1, true);
}

}

template class _STL::vector<Rva0019E270Element,
	_STL::allocator<Rva0019E270Element> >;
