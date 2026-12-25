// cl: /DNDEBUG /MD /EHsc /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/shims/stringbaseunicode
// stlport

// The retail map subscript at 0x000ACC40 belongs to LadderPreferences' recent
// ladder map.  The callers pass a signed time_t key and use the returned
// LadderPref reference to fill a newly inserted record.

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <stl/_config.h>
#undef _STLP_DEFAULT_CONSTRUCTOR_BUG
#include <map>
#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
// Retail inlines ~UnicodeString: temporaries are released by a direct call to
// StringBase<unsigned short>::releaseBuffer (0x008881D0), not the ??1UnicodeString stub.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

class LadderPref
{
public:
	UnicodeString name;
	AsciiString address;
	unsigned short port;
	long lastPlayDate;
};

typedef std::map<long, LadderPref> LadderPrefMap;

// Owned by stlport_rb_tree_long_ladderpref_insert.cpp (retail 0x000AAD50).
namespace _STL
{
typedef pair<const long, LadderPref> LadderPrefPair_LocalView;
typedef _Rb_tree<long, LadderPrefPair_LocalView, _Select1st<LadderPrefPair_LocalView>, less<long>,
	allocator<LadderPrefPair_LocalView> > LadderPrefTree_LocalView;
template <> LadderPrefTree_LocalView::iterator LadderPrefTree_LocalView::_M_insert(
	_Rb_tree_node_base *, _Rb_tree_node_base *, const LadderPrefPair_LocalView &, _Rb_tree_node_base *);
}

template LadderPref &LadderPrefMap::operator[](const long &key);
