// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

// STLport vector<Rva00244A80Element>::resize(size_type, value), retail
// 0x00246850, 95 bytes. The element is the 28-byte one that the one-argument
// resize at 0x00247130 forwards. Its destructor is inline and empty: the
// destroy loop in erase then leaves no code but still decides the registers.

#include <vector>

struct Rva00244A80Element
{
	~Rva00244A80Element() {}

	int m_at00;
	int m_at04;
	int m_at08;
	int m_at0c;
	char m_at10;
	int m_at14;
	int m_at18;
};

template void _STL::vector<Rva00244A80Element>::resize(unsigned int, Rva00244A80Element);
