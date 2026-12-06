// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: STLport vector member-template _M_allocate_and_copy for const ICoord2D*.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../Include/Lib/ICoord2D.h"

namespace _STL
{
// The node allocator's pool entry points are private STLport members
// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540); this TU-local
// helper reaches them under their real names.
template <bool __threads, int __inst> class __node_alloc;
static void *vectorSmallAllocate(unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void *vectorSmallAllocate(unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
};
static inline void *vectorLargeAllocate(unsigned int bytes) { return ::operator new(bytes); }
static inline void *vectorSmallAllocate(unsigned int bytes) { return __node_alloc<true, 0>::_M_allocate(bytes); }

template <class T>
class allocator
{
};

template <class T, class A>
class vector
{
protected:
	template <class Iter>
	T *_M_allocate_and_copy(unsigned int n, Iter first, Iter last);
};

template <class T, class A>
template <class Iter>
T *vector<T, A>::_M_allocate_and_copy(unsigned int n, Iter first, Iter last)
{
	T *result;
	if (n)
	{
		unsigned int bytes = n * sizeof(T);
		if (bytes > 128)
			result = (T *)vectorLargeAllocate(bytes);
		else
			result = (T *)vectorSmallAllocate(bytes);
	}
	else
	{
		result = 0;
	}

	const T *source = first;
	const T *end = last;
	if (source != end)
	{
		int offset = (char *)result - (char *)source;
		do
		{
			if ((T *)((char *)source + offset) != 0)
				*(T *)((char *)source + offset) = *source;
			++source;
		}
		while (source != end);
	}
	return result;
}

template ICoord2D *vector<ICoord2D, allocator<ICoord2D> >::_M_allocate_and_copy<const ICoord2D *>(
	unsigned int, const ICoord2D *, const ICoord2D *);
}
