// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
#include <ostream>

// The double specialization belongs to FXParticleSystemOstreamPutNumDouble.cpp.
extern template _STL::basic_ostream<char, _STL::char_traits<char> >&
_STL::_M_put_num<char, _STL::char_traits<char>, double>(
	_STL::basic_ostream<char, _STL::char_traits<char> >&, double);

extern "C" void __identifier("?_M_put_char@?$basic_ostream@DV?$char_traits@D@_STL@@@_STL@@QAEXD@Z")() throw(...);
class StreamWriter
{
public:
	__forceinline void separate(int value)
	{
		union { void (*symbol)(); void (StreamWriter::*member)(int); } call;
		call.symbol = &__identifier("?_M_put_char@?$basic_ostream@DV?$char_traits@D@_STL@@@_STL@@QAEXD@Z");
		(this->*call.member)(value);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002408c@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

struct BfmeVecXZ
{
	char m_pad00[4];
	float m_at04;
	float m_at08;
};

typedef _STL::basic_ostream<char, _STL::char_traits<char> > OutputStream;

StreamWriter *bfmeWriteXZ(StreamWriter *stream, BfmeVecXZ *value)
{
	float second = value->m_at08;
	float first = value->m_at04;
	OutputStream &result = _STL::_M_put_num(*reinterpret_cast<OutputStream *>(stream), static_cast<double>(first));
	reinterpret_cast<StreamWriter *>(&result)->separate(0x20);
	_STL::_M_put_num(result, static_cast<double>(second));
	return stream;
}
