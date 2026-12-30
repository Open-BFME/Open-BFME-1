// cl: /DNDEBUG /MD /O2 /EHs-c- /D_STLP_USE_STATIC_LIB
// stlport
// STLport 4.5.3 narrow basic_streambuf, including the FILE synchronization
// extension. The get and put areas fall back independently to local storage.

#include <streambuf>

namespace _STL {

basic_streambuf<char, char_traits<char> >::basic_streambuf(FILE *get, FILE *put)
    : _M_get(get ? get : &_M_default_get), _M_put(put ? put : &_M_default_put), _M_locale()
{
    _M_lock._M_initialize();
    if (_M_get == &_M_default_get)
        _FILE_I_set(_M_get, 0, 0, 0);
    if (_M_put == &_M_default_put)
        _FILE_O_set(_M_put, 0, 0, 0);
}

basic_streambuf<char, char_traits<char> >::pos_type
basic_streambuf<char, char_traits<char> >::seekoff(off_type, ios_base::seekdir, ios_base::openmode)
{
    return pos_type(-1);
}

basic_streambuf<char, char_traits<char> >::pos_type
basic_streambuf<char, char_traits<char> >::seekpos(pos_type, ios_base::openmode)
{
    return pos_type(-1);
}

int basic_streambuf<char, char_traits<char> >::uflow()
{
    if (underflow() == traits_type::eof())
        return traits_type::eof();
    return traits_type::to_int_type(_FILE_I_postincr(_M_get));
}

} // namespace _STL
