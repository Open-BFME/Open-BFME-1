// cl: /MD /D_STLP_USE_STATIC_LIB
// stlport
// Independent retail wrappers formerly merged into generated dump bundles.
// Their exact template identities are not established; keep address names.
// Native STLport types preserve iterator references and hidden return ABI.
// Evidence: targets/game/reverse/identity_evidence/0x008462b0-wrappers.md.
#include <locale>
#include <algorithm>

typedef _STL::istreambuf_iterator<char> Rva008462B0Input;
typedef _STL::ostreambuf_iterator<char> Rva008462F0Output;
namespace _STL {
template<> string *__match<Rva008462B0Input, string *, long>(Rva008462B0Input &, Rva008462B0Input &, string *, string *, long *);
template<> string *__match<Rva008462B0Input, string *, int>(Rva008462B0Input &, Rva008462B0Input &, string *, string *, int *);
}
Rva008462F0Output Rva008460D0(const char *, const char *, Rva008462F0Output, const _STL::random_access_iterator_tag &, int *);

// Wide stream iterators still match narrow locale-name strings. Retail's
// callees establish that distinction; this is not a wstring substitution.
// Evidence: targets/game/reverse/identity_evidence/0x00846ad0-wrappers.md.
typedef _STL::istreambuf_iterator<wchar_t> Rva00846AD0Input;
typedef _STL::ostreambuf_iterator<wchar_t> Rva00846B10Output;
namespace _STL {
template<> string *__match<Rva00846AD0Input, string *, long>(Rva00846AD0Input &, Rva00846AD0Input &, string *, string *, long *);
template<> string *__match<Rva00846AD0Input, string *, int>(Rva00846AD0Input &, Rva00846AD0Input &, string *, string *, int *);
}
_STL::string *Rva00846AF0(Rva00846AD0Input &first, Rva00846AD0Input &last, _STL::string *names, _STL::string *end)
{
    return _STL::__match(first, last, names, end, (int *)0);
}
Rva00846B10Output bfmeRva0083A2D0CopyWide(const wchar_t *, const wchar_t *, Rva00846B10Output, const _STL::random_access_iterator_tag &, int *);
