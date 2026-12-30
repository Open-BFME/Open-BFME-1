// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

// Open-BFME: STLport forward range copy of GeometryShape, retail 0x000FCF70.
// vector<GeometryShape>::operator= (retail 0x000FF8F0) passes its 0x24-byte
// shape range through the ILT at 0x000381E0.  The body walks first and result
// UPWARD and assigns, so it is __copy, not __copy_backward; the source range of
// an assignment is const, which makes it the const-pointer instantiation.  The
// non-const one is a separate body at 0x0087EA20 (Geometry.cpp), and the real
// __copy_backward is 0x0087EAA0.

#include "../../../../Libraries/Source/WWVegas/WWLib/string_base.h"

#include "../../../Include/Common/ScalarTypes.h"

struct GeometryShapeMiddle
{
	int m_first;
	int m_second;
	int m_third;
};

class GeometryShape
{
public:
	int m_type;
	float m_height;
	float m_majorRadius;
	int m_unmodelled00c;
	GeometryShapeMiddle m_unmodelled10;
	StringBase<char> m_name;
	Bool m_enabled;
	char m_unmodelled21[0x03];

	GeometryShape &operator=(const GeometryShape &other)
	{
		m_type = other.m_type;
		m_height = other.m_height;
		m_majorRadius = other.m_majorRadius;
		m_unmodelled00c = other.m_unmodelled00c;
		m_unmodelled10 = other.m_unmodelled10;
		m_name.set(other.m_name);
		m_enabled = other.m_enabled;
		return *this;
	}
};

namespace _STL
{
struct random_access_iterator_tag
{
};

template <class InputIterator, class OutputIterator, class Distance>
OutputIterator __copy(InputIterator first, InputIterator last,
	OutputIterator result, const random_access_iterator_tag &, Distance *)
{
	for (Distance count = last - first; count > 0; --count, ++first, ++result)
		*result = *first;
	return result;
}

// ??$__copy@PBVGeometryShape@@PAV1@H@_STL@@YAPAVGeometryShape@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z
template GeometryShape *__copy<const GeometryShape *, GeometryShape *, int>(
	const GeometryShape *, const GeometryShape *, GeometryShape *,
	const random_access_iterator_tag &, int *);
}
