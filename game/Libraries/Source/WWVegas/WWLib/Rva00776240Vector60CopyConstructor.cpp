// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// STLport vector copy constructor at retail 0x0076D020.

#include <new>

struct Rva00776240Vector60Element
{
	int value[5];
	Rva00776240Vector60Element(const Rva00776240Vector60Element &);
};

class _Vector_baseBodyView {};
extern "C" void __identifier( "?clear@Rva0013B0B0@@QAEXXZ" )() throw( ... );

namespace _STL
{
template <typename T> class allocator
{
	int value;
};

template <typename T, typename Alloc> struct _Vector_base
{
	_Vector_base(unsigned count, const Alloc &alloc);
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~_Vector_base()
	{
		union { void ( *symbol )(); void ( _Vector_baseBodyView::*member )(); } call;
		call.symbol = &__identifier( "?clear@Rva0013B0B0@@QAEXXZ" );
		( ( ( _Vector_baseBodyView * )( void * )this )->*call.member )();
	}
	T *m_start;
	T *m_finish;
	T *m_storage;
};

extern "C" void __cdecl __identifier("?Open2Construct768B60@@YAXPAVOpen2Rec768B60@@ABV1@@Z")(
	Rva00776240Vector60Element *destination,
	const Rva00776240Vector60Element &value) throw(...);
#define BfmeElementConstruct __identifier("?Open2Construct768B60@@YAXPAVOpen2Rec768B60@@ABV1@@Z")
}

struct Rva00776240Vector60
	: public _STL::_Vector_base<
		Rva00776240Vector60Element,
		_STL::allocator<Rva00776240Vector60Element> >
{
	typedef Rva00776240Vector60Element T;
	typedef _STL::_Vector_base<
		Rva00776240Vector60Element,
		_STL::allocator<Rva00776240Vector60Element> > Base;
	typedef _STL::allocator<Rva00776240Vector60Element> allocator_type;

	allocator_type get_allocator() const;
	Rva00776240Vector60(const Rva00776240Vector60 &other);
};

Rva00776240Vector60::Rva00776240Vector60(
	const Rva00776240Vector60 &other)
	: Base(
		(unsigned int)(other.m_finish - other.m_start),
		other.get_allocator())
{
	T *end = other.m_finish;
	T *source = other.m_start;
	T *destination = m_start;
	while (source != end)
	{
		_STL::BfmeElementConstruct(destination, *source);
		source++;
		destination++;
	}
	m_finish = destination;
}
