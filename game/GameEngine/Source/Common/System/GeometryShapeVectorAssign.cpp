// cl: /O2 /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Open-BFME: vector<GeometryShape>::operator=, retail 0x000FF8F0.
//
// Element is 0x24 bytes: seven dwords, a StringBase<char> at +0x1c, and a
// trailing byte.  The 0x38e38e39 magic is the divide-by-9 of that stride.

#include <vector>

#include "../../../../Libraries/Source/string/StringBase.h"

#include "ascii_string.h"

struct GeometryShapeOffset
{
	float x, y, z;
};

class GeometryShape
{
public:
	// GeometryShapeCopyConstructor.cpp owns the 0x24-byte copy at 0x000FCED0.
	GeometryShape(const GeometryShape &other);

	int m_type;
	float m_height;
	float m_majorRadius;
	float m_minorRadius;
	GeometryShapeOffset m_offset;
	AsciiString m_name;
	bool m_enabled;

	GeometryShape &operator=(const GeometryShape &other)
	{
		m_type = other.m_type;
		m_height = other.m_height;
		m_majorRadius = other.m_majorRadius;
		m_minorRadius = other.m_minorRadius;
		m_offset = other.m_offset;
		m_name.StringBase<char>::set(other.m_name);
		m_enabled = other.m_enabled;
		return *this;
	}
};

// Instantiate only the two matched members. The vector copy constructor
// and the backward range copy have their own providers.
namespace _STL
{
template vector<GeometryShape> &vector<GeometryShape>::operator=(const vector<GeometryShape> &);
template void vector<GeometryShape>::_M_set(GeometryShape *, GeometryShape *, GeometryShape *);
}
