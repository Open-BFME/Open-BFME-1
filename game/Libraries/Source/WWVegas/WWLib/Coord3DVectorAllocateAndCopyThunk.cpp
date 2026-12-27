// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: STLport Coord3D vector allocation and copy helper.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../Include/Lib/Coord3D.h"


extern "C" void __identifier("??$__uninitialized_copy@PAUCoord3D@@PAU1@@_STL@@YAPAUCoord3D@@PAU1@00ABU__false_type@0@@Z")() throw(...);
namespace _STL
{
struct __false_type {};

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
static __forceinline Coord3D *__cdecl coord3DUninitializedCopy(const Coord3D *first, const Coord3D *last, Coord3D *result, const __false_type &a4)
{
    typedef Coord3D * (__cdecl *Function)(const Coord3D *, const Coord3D *, Coord3D *, const __false_type &);
    return reinterpret_cast<Function>(&__identifier("??$__uninitialized_copy@PAUCoord3D@@PAU1@@_STL@@YAPAUCoord3D@@PAU1@00ABU__false_type@0@@Z"))(first, last, result, a4);
}

template <class Type>
class allocator {};

template <class Type, class Allocator>
class vector
{
protected:
	template <class Iterator>
	Type *_M_allocate_and_copy(unsigned int, Iterator, Iterator);
};

template <class Type, class Allocator>
template <class Iterator>
Type *vector<Type, Allocator>::_M_allocate_and_copy(
	unsigned int count, Iterator first, Iterator last)
{
	Type *result;
	if (count)
	{
		unsigned int bytes = count * sizeof(Type);
		if (bytes > 128)
			result = (Type *)vectorLargeAllocate(bytes);
		else
			result = (Type *)vectorSmallAllocate(bytes);
	}
	else
	{
		result = 0;
	}

	__false_type tag;
	coord3DUninitializedCopy(first, last, result, tag);
	return result;
}

template Coord3D *vector<Coord3D, allocator<Coord3D> >::_M_allocate_and_copy<const Coord3D *>(
	unsigned int, const Coord3D *, const Coord3D *);
}
