// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// Retail 0x005CB9F0, 30 bytes, through ILT 0x0001CA26: returns the text of the
// string buffer at +4. The particle-system INI writers call it on their output
// string stream. ilt_oracle.py contradicts basic_ostringstream::str here, so the
// class keeps an address-derived name.
#include <string>

namespace _STL
{
template <class CharT, class Traits, class Alloc>
class basic_stringbuf
{
public:
	basic_string<CharT, Traits, Alloc> str() const;
};
}

class Rva005CB9F0StreamText
{
public:
	std::string getText();

private:
	void *m_vbtable;
	std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> > m_buffer;
};

std::string Rva005CB9F0StreamText::getText()
{
	return m_buffer.str();
}

// Retail's incremental-link entry at 0x0001CA26, the jump the writers call.
extern "C" void __identifier("?getText@Rva005CB9F0StreamText@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ")() throw(...);

void j_0001ca26_rva005CB9F0()
{
	__identifier("?getText@Rva005CB9F0StreamText@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ")();
}
