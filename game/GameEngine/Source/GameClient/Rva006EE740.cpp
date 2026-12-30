// cl: /Igame/Libraries/Source/WWVegas/WWLib /EHsc /MD /D_STLP_USE_STATIC_LIB
// stlport
// The 56-byte copies at 0x006EE740 and 0x006ED250 manipulate two narrow
// strings. They cannot use VideoPlayer's 36-byte polymorphic SubtitleEntry.
// See identity_evidence/006f2cc0-animation-debug-retry.md.
#include "ascii_string.h"
#include <vector>

struct Rva006EE740Bulk
{
    int words[10];
};

struct Gen006EDEA0
{
	Gen006EDEA0(const Gen006EDEA0 &that);
	Gen006EDEA0 &operator=(const Gen006EDEA0 &that)
	{
		// Retail 0x006ED250 calls StringBase<char>::set (0x00887C90) directly.
		m_text.StringBase<char>::set(that.m_text);
		m_label.StringBase<char>::set(that.m_label);
		m_bulk = that.m_bulk;
		m_tailFirst = that.m_tailFirst;
		m_tailSecond = that.m_tailSecond;
		return *this;
	}

	AsciiString m_text;
	AsciiString m_label;
	Rva006EE740Bulk m_bulk;
	int m_tailFirst;
	int m_tailSecond;
};

Gen006EDEA0::Gen006EDEA0(const Gen006EDEA0 &that) :
	m_text(that.m_text),
	m_label(that.m_label)
{
	m_bulk = that.m_bulk;
	m_tailFirst = that.m_tailFirst;
	m_tailSecond = that.m_tailSecond;
}

// The erase at 0x006F2A10 uses the same element as this range copy.
// Gen006EDEA0 is the existing address-derived name for that 56-byte type.
// ??$__copy@PAUGen006EDEA0@@PAU1@H@_STL@@YAPAUGen006EDEA0@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
template Gen006EDEA0 *_STL::__copy(Gen006EDEA0 *, Gen006EDEA0 *, Gen006EDEA0 *,
    const _STL::random_access_iterator_tag &, int *);
