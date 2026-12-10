// cl: /O2 /EHsc /MD /D_STLP_USE_STATIC_LIB
// STLport 4.5.3 classic-locale facet storage. Retail VA 0x0130B550 is the wide
// codecvt facet buffer the classic-locale builder
// (game/Libraries/Source/WWVegas/WWLib/stlport_classic_locale_impl.cpp)
// placement-constructs at its line 178: new (&g_classic0130B550)
// _STL::codecvt<wchar_t, char, mbstate_t>(1). That builder TU only declares the
// buffer, so this data TU owns it, and it owns it as raw storage: retail reads
// 16 zero bytes at 0x0130B550 in .data, and the buffer is inert until the
// builder constructs the facet into it.
//
// Extent: the neighbouring named objects bound it exactly. BfmeChannelPair847F90
// (the buffer at 0x0130B538) ends at 0x0130B550, and g_classic0130B560
// (_STL::numpunct<wchar_t>) begins at 0x0130B560, so 0x10 bytes is the whole
// allocation with no gap.
//
// STLport's own codecvt<wchar_t, char, mbstate_t> cannot back this definition:
// its destructor is protected (input/vendor/stlport/stl/_codecvt.h:142, C2248 on
// a namespace-scope object), so the facet type is shadowed here as POD storage.
// The TU deliberately includes no STLport header: a codecvt template shadow would
// collide with <locale>'s declaration in any TU that pulls stl/_codecvt.h. The
// builtin spelling reproduces the same mangled type encoding the builder's
// extern declaration emits, because STLport's wchar_t is an unsigned short and
// its mbstate_t is an int here (unsigned short = G, char = D, int = H).
namespace _STL {
template <class _InternT, class _ExternT, class _StateT>
class codecvt
{
public:
	char m_bfmeStorage[0x10];
};
}

// Matched data owner: ?g_classic0130B550@@3V?$codecvt@GDH@_STL@@A at VA 0x0130B550.
_STL::codecvt<unsigned short, char, int> g_classic0130B550;

// Extent: g_classic0130B538 is the wide classic ctype/char_traits channel pair
// (BfmeChannelPair847F90) the builder constructs at line 171, and the codecvt
// buffer above begins exactly 0x18 bytes later, so 0x18 is the whole
// allocation -- the same 0x18 extent the 0x0130B538 row of the earlier
// storage note already records. BfmeChannelPair847F90 is not a template, so a
// plain class shadow reproduces the `VBfmeChannelPair847F90@@` decoration the
// builder's extern emits.
class BfmeChannelPair847F90
{
public:
	char m_bfmeStorage[0x18];
};

// Matched data owner: ?g_classic0130B538@@3VBfmeChannelPair847F90@@A at VA 0x0130B538.
BfmeChannelPair847F90 g_classic0130B538;

// 0x0130B2F8 (.bss, 0x18 bytes up to g_classic0130B310)
class BfmeChannelPair848030
{
public:
	char m_bfmeStorage[0x18];
};
// Matched data owner: ?g_classic0130B2F8@@3VBfmeChannelPair848030@@A at VA 0x0130B2F8.
BfmeChannelPair848030 g_classic0130B2F8;

// 0x0130B7C8 (.bss, 0x18 bytes up to g_classic0130B7E0)
class BfmeChannelPair8480D0
{
public:
	char m_bfmeStorage[0x18];
};
// Matched data owner: ?g_classic0130B7C8@@3VBfmeChannelPair8480D0@@A at VA 0x0130B7C8.
BfmeChannelPair8480D0 g_classic0130B7C8;

// 0x0130BA28 (.bss, 0x18 bytes up to g_classic0130BA40)
class BfmeChannelPair847EF0
{
public:
	char m_bfmeStorage[0x18];
};
// Matched data owner: ?g_classic0130BA28@@3VBfmeChannelPair847EF0@@A at VA 0x0130BA28.
BfmeChannelPair847EF0 g_classic0130BA28;

// 0x0130B290 (.bss, 0x10 bytes up to g_classic0130B2A0)
class BfmeE1124
{
public:
	char m_bfmeStorage[0x10];
};
// Matched data owner: ?g_classic0130B290@@3VBfmeE1124@@A at VA 0x0130B290.
BfmeE1124 g_classic0130B290;

// 0x0130B260 (.bss, 0x10 bytes up to g_classic0130B270)
class BfmeF1124
{
public:
	char m_bfmeStorage[0x10];
};
// Matched data owner: ?g_classic0130B260@@3VBfmeF1124@@A at VA 0x0130B260.
BfmeF1124 g_classic0130B260;

namespace _STL {
template <class _C> class numpunct
{
public:
	char m_bfmeStorage[0x10];
};
}
// 0x0130B270 (.bss, 0x10 bytes up to g_classic0130B280)
// Matched data owner: ?g_classic0130B270@@3V?$numpunct@D@_STL@@A at VA 0x0130B270.
_STL::numpunct<char> g_classic0130B270;

// 0x0130B560 (.bss, 0x10 bytes up to g_classic0130B570)
// Matched data owner: ?g_classic0130B560@@3V?$numpunct@G@_STL@@A at VA 0x0130B560.
_STL::numpunct<unsigned short> g_classic0130B560;

namespace _STL {
template <class _C> class ctype
{
public:
	char m_bfmeStorage[0x10];
};
}
// 0x0130B280 (.bss, 0x10 bytes up to g_classic0130B290)
// Matched data owner: ?g_classic0130B280@@3V?$ctype@G@_STL@@A at VA 0x0130B280.
_STL::ctype<unsigned short> g_classic0130B280;

namespace _STL {
template <class _C> class collate
{
public:
	char m_bfmeStorage[0x10];
};
}
// 0x0130B798 (.bss, 0x10 bytes up to g_classic0130B7A8)
// Matched data owner: ?g_classic0130B798@@3V?$collate@G@_STL@@A at VA 0x0130B798.
_STL::collate<unsigned short> g_classic0130B798;

// 0x0130BC90 (.bss, 0x10 bytes up to _Bfme_classic_locale at 0x0130BCA0)
// Matched data owner: ?g_classic0130BC90@@3V?$collate@D@_STL@@A at VA 0x0130BC90.
_STL::collate<char> g_classic0130BC90;

namespace _STL {
template <> class ctype<char>
{
public:
	char m_bfmeStorage[0x18];
};
}
// 0x0130BC78 (.bss, 0x18 bytes up to g_classic0130BC90)
// Matched data owner: ?g_classic0130BC78@@3V?$ctype@D@_STL@@A at VA 0x0130BC78.
_STL::ctype<char> g_classic0130BC78;

namespace _STL {
template <class _C> class char_traits;
template <class _C, class _Traits> class ostreambuf_iterator;
template <class _C, class _Out> class num_put
{
public:
	char m_bfmeStorage[0x10];
};
}
// 0x0130B2C8 (.bss, 0x10 bytes up to g_classic0130B2D8)
// Matched data owner: ?g_classic0130B2C8@@3V?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@A at VA 0x0130B2C8.
_STL::num_put<unsigned short, _STL::ostreambuf_iterator<unsigned short, _STL::char_traits<unsigned short> > > g_classic0130B2C8;

namespace _STL {
template <class _C> class char_traits;
template <class _C, class _Traits> class istreambuf_iterator;
template <class _C, class _In> class money_get
{
public:
	char m_bfmeStorage[0x10];
};
}
// 0x0130B2D8 (.bss, 0x10 bytes up to g_classic0130B2E8)
// Matched data owner: ?g_classic0130B2D8@@3V?$money_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@A at VA 0x0130B2D8.
_STL::money_get<unsigned short, _STL::istreambuf_iterator<unsigned short, _STL::char_traits<unsigned short> > > g_classic0130B2D8;

namespace _STL {
template <class _C> class char_traits;
template <class _C, class _Traits> class istreambuf_iterator;
template <class _C, class _In> class num_get
{
public:
	char m_bfmeStorage[0x10];
};
}
// 0x0130B7A8 (.bss, 0x10 bytes up to g_classic0130B7B8)
// Matched data owner: ?g_classic0130B7A8@@3V?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@A at VA 0x0130B7A8.
_STL::num_get<unsigned short, _STL::istreambuf_iterator<unsigned short, _STL::char_traits<unsigned short> > > g_classic0130B7A8;

// 0x0130B2B8 (.bss, 0x10 bytes up to g_classic0130B2C8)
// Matched data owner: ?g_classic0130B2B8@@3V?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@A at VA 0x0130B2B8.
_STL::num_get<char, _STL::istreambuf_iterator<char, _STL::char_traits<char> > > g_classic0130B2B8;

namespace _STL {
template <class _C> class char_traits;
template <class _C, class _Traits> class ostreambuf_iterator;
template <class _C, class _Out> class money_put
{
public:
	char m_bfmeStorage[0x10];
};
}
// 0x0130B7B8 (.bss, 0x10 bytes up to g_classic0130B7C8)
// Matched data owner: ?g_classic0130B7B8@@3V?$money_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@A at VA 0x0130B7B8.
_STL::money_put<unsigned short, _STL::ostreambuf_iterator<unsigned short, _STL::char_traits<unsigned short> > > g_classic0130B7B8;

// 0x0130B7E0 (.bss, 0x10 bytes up to g_classic0130B7F0)
// Matched data owner: ?g_classic0130B7E0@@3V?$codecvt@DDH@_STL@@A at VA 0x0130B7E0.
_STL::codecvt<char, char, int> g_classic0130B7E0;

// 0x0130B2E8 (.bss, 0x10 bytes up to g_classic0130B2F8)
// Matched data owner: ?g_classic0130B2E8@@3V?$num_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@A at VA 0x0130B2E8.
_STL::num_put<char, _STL::ostreambuf_iterator<char, _STL::char_traits<char> > > g_classic0130B2E8;

// 0x0130BA18 (.bss, 0x10 bytes up to g_classic0130BA28)
// Matched data owner: ?g_classic0130BA18@@3V?$money_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@A at VA 0x0130BA18.
_STL::money_get<char, _STL::istreambuf_iterator<char, _STL::char_traits<char> > > g_classic0130BA18;

// 0x0130BA40 (.bss, 0x10 bytes up to g_classic0130BA50)
// Matched data owner: ?g_classic0130BA40@@3V?$money_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@A at VA 0x0130BA40.
_STL::money_put<char, _STL::ostreambuf_iterator<char, _STL::char_traits<char> > > g_classic0130BA40;

namespace _STL {
template <class _C> class char_traits;
template <class _C, class _Traits> class istreambuf_iterator;
template <class _C, class _In> class time_get
{
public:
	char m_bfmeStorage[0x228];
};
}
// 0x0130B310 (.bss, 0x228 bytes up to g_classic0130B538)
// Matched data owner: ?g_classic0130B310@@3V?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@A at VA 0x0130B310.
_STL::time_get<unsigned short, _STL::istreambuf_iterator<unsigned short, _STL::char_traits<unsigned short> > > g_classic0130B310;

namespace _STL {
template <class _C> class char_traits;
template <class _C, class _Traits> class ostreambuf_iterator;
template <class _C, class _Out> class time_put
{
public:
	char m_bfmeStorage[0x228];
};
}
// 0x0130B570 (.bss, 0x228 bytes up to g_classic0130B798)
// Matched data owner: ?g_classic0130B570@@3V?$time_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@A at VA 0x0130B570.
_STL::time_put<char, _STL::ostreambuf_iterator<char, _STL::char_traits<char> > > g_classic0130B570;

// 0x0130B7F0 (.bss, 0x228 bytes up to g_classic0130BA18)
// Matched data owner: ?g_classic0130B7F0@@3V?$time_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@A at VA 0x0130B7F0.
_STL::time_put<unsigned short, _STL::ostreambuf_iterator<unsigned short, _STL::char_traits<unsigned short> > > g_classic0130B7F0;

// 0x0130BA50 (.bss, 0x228 bytes up to g_classic0130BC78)
// Matched data owner: ?g_classic0130BA50@@3V?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@A at VA 0x0130BA50.
_STL::time_get<char, _STL::istreambuf_iterator<char, _STL::char_traits<char> > > g_classic0130BA50;

// 0x012C7388 (.data, 0xA0 bytes up to the int table at 0x012C7428): the classic
// locale's facet pointer array. The builder
// (game/Libraries/Source/WWVegas/WWLib/stlport_classic_locale_impl.cpp:151)
// declares it `extern _STL::locale::facet *g_classicFacets012C7388[]` and hands
// it to the classic _Locale_impl at line 160 (classic->m_facets = ...); MSVC
// decorates an array datum as a pointer to its element, so the row's
// ?g_classicFacets012C7388@@3PAPAVfacet@locale@_STL@@A is exactly this
// definition.
//
// Extent and content are retail's: 40 dwords, each either NULL or the address of
// one of the matched classic facet storages above, and retail's 13 NULL slots
// land in the same positions. The next object (an int table whose first entry is
// 39) begins at 0x012C7428, so 0xA0 is the whole allocation with no gap. The
// facet storages are unrelated shadow types, so each non-null slot takes its
// retail address through a pointer cast.
namespace _STL {
namespace locale
{
class facet
{
public:
	char m_bfmeStorage[4];
};
}
}

// Matched data owner: ?g_classicFacets012C7388@@3PAPAVfacet@locale@_STL@@A at VA 0x012C7388.
_STL::locale::facet *g_classicFacets012C7388[40] = {
	0,
	(_STL::locale::facet *)&g_classic0130BC90,
	(_STL::locale::facet *)&g_classic0130BC78,
	(_STL::locale::facet *)&g_classic0130B7E0,
	(_STL::locale::facet *)&g_classic0130BA28,
	(_STL::locale::facet *)&g_classic0130B538,
	(_STL::locale::facet *)&g_classic0130B270,
	(_STL::locale::facet *)&g_classic0130B290,
	(_STL::locale::facet *)&g_classic0130BA18,
	0,
	(_STL::locale::facet *)&g_classic0130BA40,
	0,
	(_STL::locale::facet *)&g_classic0130B2B8,
	0,
	(_STL::locale::facet *)&g_classic0130B2E8,
	0,
	(_STL::locale::facet *)&g_classic0130BA50,
	0,
	(_STL::locale::facet *)&g_classic0130B570,
	0,
	(_STL::locale::facet *)&g_classic0130B798,
	(_STL::locale::facet *)&g_classic0130B280,
	(_STL::locale::facet *)&g_classic0130B550,
	(_STL::locale::facet *)&g_classic0130B2F8,
	(_STL::locale::facet *)&g_classic0130B7C8,
	(_STL::locale::facet *)&g_classic0130B560,
	(_STL::locale::facet *)&g_classic0130B260,
	(_STL::locale::facet *)&g_classic0130B2D8,
	0,
	(_STL::locale::facet *)&g_classic0130B7B8,
	0,
	(_STL::locale::facet *)&g_classic0130B7A8,
	0,
	(_STL::locale::facet *)&g_classic0130B2C8,
	0,
	(_STL::locale::facet *)&g_classic0130B310,
	0,
	(_STL::locale::facet *)&g_classic0130B7F0,
	0,
	0,
};
