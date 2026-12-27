// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// STLport 4.5.3 partial_sort algorithm; the entry identity remains neutral.
// Partial sorting over BFME's eight-byte GameText StringLookUp records.
// Retail 0x004384D0 is the partial-sort layer which shares the already-owned
// make_heap, adjust_heap, and sort_heap siblings at 0x00437D80, 0x004379B0,
// and 0x004382D0.


extern "C" __declspec(dllimport) int __cdecl _strcmpi(
	const char *left, const char *right);


#include "ascii_string.h"

struct StringInfo;

struct StringLookUp
{
	AsciiString *label;
	StringInfo *info;
};

struct StringLookUpCompare00437D80
{
	void *m_state;

	__forceinline bool operator()(const StringLookUp &left,
		const StringLookUp &right) const
	{
		return _strcmpi(left.label->str(), right.label->str()) < 0;
	}
};

// The existing ILTs lead to the already-owned heap bodies.  Typed local
// calls state the observed caller-cleaned ABI without adding template aliases.
extern "C" void __identifier("??$__make_heap@PAUS4SortElem8@@US4Cmp00437D80@@U1@H@_STL@@YAXPAUS4SortElem8@@0US4Cmp00437D80@@0PAH@Z")();
extern "C" void __identifier("??$__adjust_heap@PAUStringLookUp@@HU1@UStringLookUpCompare00437D80@@@_STL@@YAXPAUStringLookUp@@HHU1@UStringLookUpCompare00437D80@@@Z")();
extern "C" void __identifier("??$sort_heap@PAUS4SortElem8@@URva004382D0Cmp@@@_STL@@YAXPAUS4SortElem8@@0URva004382D0Cmp@@@Z")();

void Rva004384D0PartialSort(StringLookUp *first, StringLookUp *middle,
    StringLookUp *last, StringLookUp *, StringLookUpCompare00437D80 comp)
{
    typedef void (__cdecl *MakeHeap)(StringLookUp *, StringLookUp *,
        StringLookUpCompare00437D80, StringLookUp *, int *);
    union { void (*raw)(); MakeHeap typed; } make;
    make.raw = __identifier("??$__make_heap@PAUS4SortElem8@@US4Cmp00437D80@@U1@H@_STL@@YAXPAUS4SortElem8@@0US4Cmp00437D80@@0PAH@Z");
    make.typed(first, middle, comp, 0, 0);
    for (StringLookUp *i = middle; i < last; ++i)
    {
        if (comp(*i, *first))
        {
            StringLookUp item = *i;
            *i = *first;
            typedef void (__cdecl *AdjustHeap)(StringLookUp *, int, int,
                StringLookUp, StringLookUpCompare00437D80);
            union { void (*raw)(); AdjustHeap typed; } adjust;
            adjust.raw = __identifier("??$__adjust_heap@PAUStringLookUp@@HU1@UStringLookUpCompare00437D80@@@_STL@@YAXPAUStringLookUp@@HHU1@UStringLookUpCompare00437D80@@@Z");
            adjust.typed(first, 0, (int)(middle - first), item, comp);
        }
    }
    typedef void (__cdecl *SortHeap)(StringLookUp *, StringLookUp *,
        StringLookUpCompare00437D80);
    union { void (*raw)(); SortHeap typed; } sort;
    sort.raw = __identifier("??$sort_heap@PAUS4SortElem8@@URva004382D0Cmp@@@_STL@@YAXPAUS4SortElem8@@0URva004382D0Cmp@@@Z");
    sort.typed(first, middle, comp);
}
