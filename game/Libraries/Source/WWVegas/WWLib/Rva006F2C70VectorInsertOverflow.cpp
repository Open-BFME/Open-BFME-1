// Open-BFME5: readable STLport vector overflow body for the 56-byte
// Rva006F2C70Element vector.  The named identity is supplied by the sole
// retail call from RvaVectorPushBack.cpp; this is the reallocating insert that
// push_back reaches when the vector has no spare capacity.

struct Rva006F2C70Element
{
	char m_body[56];
};

struct Rva001999C0Element
{
	char m_body[140];
};

struct Rva00426C00Element
{
	char m_body[28];
};

struct Rva006AACB0Element
{
	char m_body[120];
};

struct Rva00774090Element
{
	char m_body[56];
};

struct Rva0081D280Element
{
	char m_body[28];
};

extern "C" void __identifier("??1?$vector@US4Poly00197190@@V?$allocator@US4Poly00197190@@@_STL@@@_STL@@QAE@XZ")() throw(...);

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
void __cdecl BfmeElementConstruct(Type *destination, const Type &value);

extern "C" Rva001999C0Element * __cdecl __identifier("?Rva00195280@@YAPAUElem0000008C@@PAU1@00@Z")(
	Rva001999C0Element *first, Rva001999C0Element *last,
	Rva001999C0Element *result, const __false_type &) throw(...);
#define BfmeRva001999C0Copy __identifier("?Rva00195280@@YAPAUElem0000008C@@PAU1@00@Z")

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
		newFinish = uninitialized_copy(position, _M_finish, newFinish);

	_M_clear();

	_M_finish = newFinish;
	_M_start = newStart;
	_M_end_of_storage = newStart + length;
}

// This element's clear is the matched body at the same address.
template <>
__forceinline void vector<Rva001999C0Element, allocator<Rva001999C0Element> >::_M_clear()
{
	union { void (*symbol)(); void (vector<Rva001999C0Element, allocator<Rva001999C0Element> >::*member)(); } call;
	call.symbol = &__identifier("??1?$vector@US4Poly00197190@@V?$allocator@US4Poly00197190@@@_STL@@@_STL@@QAE@XZ");
	(this->*call.member)();
}

template <>
void vector<Rva001999C0Element, allocator<Rva001999C0Element> >::_M_insert_overflow(
	Rva001999C0Element *position, const Rva001999C0Element &value,
	const __false_type &, unsigned int fillLength, bool atEnd)
{
	unsigned int oldSize = (unsigned int)(_M_finish - _M_start);
	const unsigned int &growth = oldSize < fillLength ? fillLength : oldSize;
	unsigned int length = growth + oldSize;

	Rva001999C0Element *newStart;
	if (length)
	{
		unsigned int bytes = length * sizeof(Rva001999C0Element);
		if (bytes > 128)
			newStart = (Rva001999C0Element *)vectorLargeAllocate(bytes);
		else
			newStart = (Rva001999C0Element *)vectorSmallAllocate(bytes);
	}
	else
	{
		newStart = 0;
	}

	Rva001999C0Element *newFinish = uninitialized_copy(
		_M_start, position, newStart);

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
		newFinish = BfmeRva001999C0Copy(position, _M_finish, newFinish,
			reinterpret_cast<const __false_type &>(atEnd));

	_M_clear();

	_M_finish = newFinish;
	_M_start = newStart;
	_M_end_of_storage = newStart + length;
}

// The 140-byte instantiation at retail 0x00197D30 uses the same STLport
// growth path, but its second uninitialized-copy call remains out of line.
// The exact push_back caller at 0x001999C0 supplies this identity.

// ?_M_insert_overflow@?$vector@URva006F2C70Element@@V?$allocator@URva006F2C70Element@@@_STL@@@_STL@@IAEXPAURva006F2C70Element@@ABU3@ABU__false_type@2@I_N@Z
template class vector<Rva006F2C70Element, allocator<Rva006F2C70Element> >;

// ?_M_insert_overflow@?$vector@URva001999C0Element@@V?$allocator@URva001999C0Element@@@_STL@@@_STL@@IAEXPAURva001999C0Element@@ABU3@ABU__false_type@2@I_N@Z
// ?_M_insert_overflow@?$vector@URva00426C00Element@@V?$allocator@URva00426C00Element@@@_STL@@@_STL@@IAEXPAURva00426C00Element@@ABU3@ABU__false_type@2@I_N@Z
template class vector<Rva00426C00Element, allocator<Rva00426C00Element> >;

// ?_M_insert_overflow@?$vector@URva006AACB0Element@@V?$allocator@URva006AACB0Element@@@_STL@@@_STL@@IAEXPAURva006AACB0Element@@ABU3@ABU__false_type@2@I_N@Z
template class vector<Rva006AACB0Element, allocator<Rva006AACB0Element> >;

// ?_M_insert_overflow@?$vector@URva00774090Element@@V?$allocator@URva00774090Element@@@_STL@@@_STL@@IAEXPAURva00774090Element@@ABU3@ABU__false_type@2@I_N@Z
template class vector<Rva00774090Element, allocator<Rva00774090Element> >;

// ?_M_insert_overflow@?$vector@URva0081D280Element@@V?$allocator@URva0081D280Element@@@_STL@@@_STL@@IAEXPAURva0081D280Element@@ABU3@ABU__false_type@2@I_N@Z
template class vector<Rva0081D280Element, allocator<Rva0081D280Element> >;
}

Rva0081D280Element *Rva0081C940(
	Rva0081D280Element *first, Rva0081D280Element *last,
	Rva0081D280Element *result)
{
	return _STL::uninitialized_copy(first, last, result);
}

Rva0081D280Element *Rva0081C970(
	Rva0081D280Element *result, unsigned int count,
	const Rva0081D280Element &value)
{
	return _STL::uninitialized_fill_n(result, count, value);
}





