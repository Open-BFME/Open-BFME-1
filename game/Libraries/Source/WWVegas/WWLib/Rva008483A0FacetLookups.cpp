// cl: /EHsc /MD /D_STLP_USE_STATIC_LIB
// stlport
#include <locale>

// The moneypunct facet ids at retail VA 0x012C743C, 0x012C7440, 0x012C7454 and
// 0x012C7458. Each is one four-byte _M_index with the shipped value below.
// STLport's money_get<char>::do_get at RVA 0x0083CB60 asks for <char, false> and
// then <char, true>; the wide twin at 0x0083D930 does the same.
_STL::locale::id _STL::moneypunct<char, true>::id = {4};
_STL::locale::id _STL::moneypunct<char, false>::id = {5};
_STL::locale::id _STL::moneypunct<wchar_t, true>::id = {23};
_STL::locale::id _STL::moneypunct<wchar_t, false>::id = {24};

// Four adjacent locale facet lookups. Retail carved them as one 75-byte
// span, but each 15-byte lookup ends in its own ret with an int3 pad (the
// precedent at 0x00844E40 landed the same shape as two 15-byte bodies).
// The final 11 bytes of the span belong to the next body and are out of
// scope here. The lookups keep opaque names: they are wrappers around
// _M_use_facet, and only the ids they pass are identified.
_STL::locale::facet *Rva008483A0Facet0(const _STL::locale &loc)
{
    return loc._M_use_facet(_STL::moneypunct<char, false>::id);
}

_STL::locale::facet *Rva008483B0Facet1(const _STL::locale &loc)
{
    return loc._M_use_facet(_STL::moneypunct<char, true>::id);
}

_STL::locale::facet *Rva008483C0Facet2(const _STL::locale &loc)
{
    return loc._M_use_facet(_STL::moneypunct<wchar_t, false>::id);
}

_STL::locale::facet *Rva008483D0Facet3(const _STL::locale &loc)
{
    return loc._M_use_facet(_STL::moneypunct<wchar_t, true>::id);
}
