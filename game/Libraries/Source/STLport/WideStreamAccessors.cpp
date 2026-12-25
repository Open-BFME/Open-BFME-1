// cl: /O2 /EHsc /MD /D_STLP_USE_STATIC_LIB
// stlport
//
// STLport 4.5.3 inline accessors of the wide stream classes that retail keeps
// out of line. stlport_wide_streambuf_xsgetn.cpp also instantiates
// basic_streambuf<wchar_t>; no row names it for these. That class has them
// at 0x0083FD20..0x0083FDA0 and basic_ios<wchar_t> at 0x0083E970, each in the
// order the class declares its members.
// Evidence: targets/game/reverse/identity_evidence/0083fcc0-stlport-wide-stream-accessors.md

#include <streambuf>
#include <ios>

template wchar_t *_STL::basic_streambuf<wchar_t, _STL::char_traits<wchar_t> >::_M_eback() const;
template wchar_t *_STL::basic_streambuf<wchar_t, _STL::char_traits<wchar_t> >::_M_gptr() const;
template wchar_t *_STL::basic_streambuf<wchar_t, _STL::char_traits<wchar_t> >::_M_egptr() const;
template wchar_t *_STL::basic_streambuf<wchar_t, _STL::char_traits<wchar_t> >::pbase() const;
template wchar_t *_STL::basic_streambuf<wchar_t, _STL::char_traits<wchar_t> >::epptr() const;
template _STL::ios_base::iostate
_STL::basic_ios<wchar_t, _STL::char_traits<wchar_t> >::exceptions() const;
