// cl: /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// STLport vector destructor at retail 0x003A5250.  The destroy loop advances
// by 0x14 bytes and releases two narrow-string members at offsets +8 and
// +0xC.  The neighboring 0x003A53D0 vector destructor and the matched
// Gen003A4310 element destructor establish the family and member layout.

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class Rva003A5250Element
{
public:
	~Rva003A5250Element()
	{
		m_fieldA.clear();
		m_fieldB.clear();
	}

private:
	unsigned char m_pad00[8];
	AsciiString m_fieldA;
	AsciiString m_fieldB;
	unsigned char m_tail[4];
};

#include <vector>

// Only the destructor is this file's body; a whole-class instantiation also
// emitted the member copy helpers, which retail takes from Rva003A5670Destructor.cpp.
template _STL::vector<Rva003A5250Element>::~vector();
template void _STL::vector<Rva003A5250Element>::_M_set(Rva003A5250Element *, Rva003A5250Element *, Rva003A5250Element *);
