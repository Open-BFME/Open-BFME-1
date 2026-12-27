// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// STLport's vector<AsciiString>::operator=, written out by hand as an explicit
// specialization that follows <_vector.c> line for line.
//
// The stock template emits the same instructions, but its helper calls bind to
// other bodies: the names vector<AsciiString>::_M_clear and _Destroy<AsciiString>
// already belong to the copies at 0x007578F0 and 0x006FA4C0, while this function
// calls the ones at 0x000630B0 and 0x00063080. The helpers are therefore called
// through the incremental-link thunks that retail uses. The BFME 2 reference
// specializes the same operator in StlportAsciiStringVectorAssign.cpp.

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include "ascii_string.h"

extern "C" void __identifier("?bfmeMake_000DE0E0@@YGPAUBfmeCopy_000DE0E0@@IPBU1@0@Z")();		// _M_allocate_and_copy, 0x000DE0E0
extern "C" void __identifier("?_M_clear@?$vector@UGen_t_000630b0_p4cd@@V?$allocator@UGen_t_000630b0_p4cd@@@_STL@@@_STL@@IAEXXZ")();		// _M_clear, 0x000630B0
extern "C" void __identifier("??$__copy@PAUGen_t_000ddfb0_p4cd@@PAU1@H@_STL@@YAPAUGen_t_000ddfb0_p4cd@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z")();		// __copy, 0x000DDFB0
extern "C" void __identifier("??$_Destroy@PAUGen_t_00063080_p4cd@@@_STL@@YAXPAUGen_t_00063080_p4cd@@0@Z")();		// _Destroy, 0x00063080
extern "C" void __identifier("??$__uninitialized_copy@PBVAsciiString@@PAV1@@_STL@@YAPAVAsciiString@@PBV1@0PAV1@ABU__false_type@0@@Z")();		// __uninitialized_copy, 0x000D0EB0

class Rva000DE2C0Storage
{
public:
	// ?allocateAndCopy@Rva000DE2C0Storage@@QAEPAVAsciiString@@IPBV2@0@Z absent-from-retail
	__forceinline AsciiString *allocateAndCopy(unsigned int count, const AsciiString *first, const AsciiString *last)
	{
		typedef AsciiString *(Rva000DE2C0Storage::*Method)(unsigned int, const AsciiString *, const AsciiString *);
		union { void (__cdecl *address)(); Method method; } call;
		call.address = &__identifier("?bfmeMake_000DE0E0@@YGPAUBfmeCopy_000DE0E0@@IPBU1@0@Z");
		return (this->*call.method)(count, first, last);
	}

	// ?clear@Rva000DE2C0Storage@@QAEXXZ absent-from-retail
	__forceinline void clear()
	{
		typedef void (Rva000DE2C0Storage::*Method)();
		union { void (__cdecl *address)(); Method method; } call;
		call.address = &__identifier("?_M_clear@?$vector@UGen_t_000630b0_p4cd@@V?$allocator@UGen_t_000630b0_p4cd@@@_STL@@@_STL@@IAEXXZ");
		(this->*call.method)();
	}
};

// Stands for __false_type; the constructor keeps the empty tag from being zeroed.
struct Rva000D0EB0Tag
{
	Rva000D0EB0Tag() {}
};

typedef AsciiString *(__cdecl *Rva000DDFB0Copy)(const AsciiString *, const AsciiString *, AsciiString *,
	const _STL::random_access_iterator_tag &, ptrdiff_t *);
typedef void (__cdecl *Rva00063080Destroy)(AsciiString *, AsciiString *);
typedef AsciiString *(__cdecl *Rva000D0EB0Copy)(const AsciiString *, const AsciiString *, AsciiString *,
	const Rva000D0EB0Tag &);

typedef _STL::vector<AsciiString, _STL::allocator<AsciiString> > AsciiStringVector;

namespace _STL
{

// ??4?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z
template <>
AsciiStringVector &AsciiStringVector::operator=(const AsciiStringVector &other)
{
	if (&other != this)
	{
		const size_type length = other.size();
		if (length > capacity())
		{
			pointer storage = reinterpret_cast<Rva000DE2C0Storage *>(this)->allocateAndCopy(length, other._M_start, other._M_finish);
			reinterpret_cast<Rva000DE2C0Storage *>(this)->clear();
			_M_start = storage;
			_M_end_of_storage._M_data = _M_start + length;
		}
		else if (size() >= length)
		{
			pointer end = reinterpret_cast<Rva000DDFB0Copy>(&__identifier("??$__copy@PAUGen_t_000ddfb0_p4cd@@PAU1@H@_STL@@YAPAUGen_t_000ddfb0_p4cd@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z"))(other._M_start, other._M_finish, _M_start,
				random_access_iterator_tag(), (ptrdiff_t *)0);
			reinterpret_cast<Rva00063080Destroy>(&__identifier("??$_Destroy@PAUGen_t_00063080_p4cd@@@_STL@@YAXPAUGen_t_00063080_p4cd@@0@Z"))(end, _M_finish);
		}
		else
		{
			reinterpret_cast<Rva000DDFB0Copy>(&__identifier("??$__copy@PAUGen_t_000ddfb0_p4cd@@PAU1@H@_STL@@YAPAUGen_t_000ddfb0_p4cd@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z"))(other._M_start, other._M_start + size(), _M_start,
				random_access_iterator_tag(), (ptrdiff_t *)0);
			reinterpret_cast<Rva000D0EB0Copy>(&__identifier("??$__uninitialized_copy@PBVAsciiString@@PAV1@@_STL@@YAPAVAsciiString@@PBV1@0PAV1@ABU__false_type@0@@Z"))(other._M_start + size(), other._M_finish, _M_finish,
				Rva000D0EB0Tag());
		}
		_M_finish = _M_start + length;
	}
	return *this;
}

}
