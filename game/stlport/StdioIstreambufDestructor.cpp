// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB
// stlport
// STLport 4.5.3 stdio stream buffers (src/stdio_streambuf.cpp).

#include <stdio_streambuf>

namespace _SgI {

// Both derived constructors call the same out-of-line FILE constructor.
__declspec(noinline) stdio_streambuf_base::stdio_streambuf_base(FILE *file)
	: streambuf(file, 0), _M_file(file)
{
}

stdio_istreambuf::int_type stdio_istreambuf::underflow()
{
	int c = getc(_M_file);
	if (c != EOF) {
		ungetc(c, _M_file);
		return c;
	}
	return EOF;
}

stdio_istreambuf::int_type stdio_istreambuf::uflow()
{
	int c = getc(_M_file);
	if (c == EOF)
		return EOF;
	return c;
}

stdio_streambuf_base::~stdio_streambuf_base()
{
	_STLP_VENDOR_CSTD::fflush(_M_file);
}

stdio_istreambuf::~stdio_istreambuf()
{
}

stdio_ostreambuf::~stdio_ostreambuf()
{
}

// The original library object also constructs this concrete class, which
// makes its vtable and compiler-generated deleting destructor concrete here.
stdio_istreambuf* make_stdio_istreambuf_for_vtable(FILE* file)
{
	return new stdio_istreambuf(file);
}

stdio_ostreambuf* make_stdio_ostreambuf_for_vtable(FILE* file)
{
	return new stdio_ostreambuf(file);
}

} // namespace _SgI
