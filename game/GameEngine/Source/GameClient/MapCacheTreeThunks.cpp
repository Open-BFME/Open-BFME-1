// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Two of retail's incremental-link thunks into MapCache's
// map<AsciiString, MapMetaData>.  MapCacheClearUnseenMaps.cpp owns the bodies.
#include <map>
#include "ascii_string.h"

class MapMetaData
{
public:
	~MapMetaData();

private:
	char m_opaque[0xFC];
};

typedef std::pair<const AsciiString, MapMetaData> MapCachePair;
typedef _STL::_Rb_tree<AsciiString, MapCachePair, _STL::_Select1st<MapCachePair>,
	std::less<AsciiString>, std::allocator<MapCachePair> > MapCacheTree;
typedef _STL::_Rb_tree_base<MapCachePair, std::allocator<MapCachePair> > MapCacheTreeBase;

namespace _STL
{
template <> MapCacheTreeBase::~_Rb_tree_base();
template <> void MapCacheTree::clear();
}

// Retail 0x0002425D, 5 bytes: jumps to 0x00072A40.
void __fastcall j_0002425d( MapCacheTreeBase *base )
{
	base->MapCacheTreeBase::~_Rb_tree_base();
}

// Retail 0x0001971D, 5 bytes: jumps to 0x00078D20.
void __fastcall j_0001971d( MapCacheTree *tree )
{
	tree->clear();
}
