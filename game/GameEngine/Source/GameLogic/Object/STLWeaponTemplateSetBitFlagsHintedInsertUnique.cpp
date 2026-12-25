// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/asciistring_downloadmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x001429C0 (629 B): STLport _Rb_tree::insert_unique(iterator hint,
// const value&) for SparseMatchFinder<WeaponTemplateSet, BitFlags<17>>::MatchMap,
// a byte-twin (tools/twin_scan.py) of the hinted insert_unique at 0x0019AA50
// (Rva0019AA50TreeInsertUnique.cpp): same compile chain (PreRTS.h,
// _BFME_RETAIL_TREE_INSERT_LAYOUT, _STLP_NO_EXCEPTIONS), only the comparator
// and node-insert callees differ. The comparator is the already-matched
// out-of-line ??RMapHelper@?$SparseMatchFinder@VWeaponTemplateSet@@V?$BitFlags@$0BB@@@@@
// (SparseMatchFinderMapHelperThunks.cpp). SparseMatchFinder is restated here with
// MapHelper::operator() given a VISIBLE body under __declspec(noinline): a
// declared-only comparator is opaque to MSVC 7.1, which then assumes the call may
// write the tree, reloads the header pointer after it and cannot cross-jump the
// three `return insert_unique(v).first;` tails (661 B). With the body visible the
// call is still emitted out of line (and pinned), but the compiler knows it is
// side-effect free and produces retail's 629 B layout. See docs/shape_levers.md.
// The reference BitFlags template is renamed away with a macro so a one-word
// stand-in can carry the mangled name; the body only compares keys by reference.

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#define _STLP_NO_EXCEPTIONS
#define BFME_STLP_NODE_ALLOC // retail takes the nodes from the node allocator
#define BitFlags RealBitFlags   // keep the reference header's template out of the way
#include "PreRTS.h"
#include "Common/AsciiString.h"
#undef BitFlags

class WeaponTemplateSet;

template <int Bits>
class BitFlags
{
public:
	unsigned int m_bits;
	bool test(int pos) const { return (m_bits & (1u << (pos & 0x1f))) != 0; }
};

// @ai-edited: the retail 0x00010B1D thunk and 0x001407A0 loop live here as
// identical COMDATs (formerly strong defs in SparseMatchFinderMapHelperThunks.cpp).
class WeaponMapHelperShim
{
public:
	__declspec(noinline) bool call(const BitFlags<17> &a, const BitFlags<17> &b) const
	{
		int i;
		for (i = 0; i < 11; ++i)
		{
			bool aVal = a.test(i);
			bool bVal = b.test(i);
			if (aVal && bVal) continue;
			if (!aVal && !bVal) continue;
			if (!aVal) return true;
			return false;
		}
		return false;
	}
};

template <class Set, class Flags>
class SparseMatchFinder
{
public:
	struct MapHelper
	{
		__declspec(noinline) bool operator()(const Flags &a, const Flags &b) const
		{
			return ((const WeaponMapHelperShim *)this)->call(a, b);
		}
	};
};

typedef BitFlags<17> WeaponSetFlags;
typedef SparseMatchFinder<WeaponTemplateSet, WeaponSetFlags>::MapHelper WeaponTemplateSetMapHelper;
typedef _STL::pair<const WeaponSetFlags, const WeaponTemplateSet *> WeaponTemplateSetPair;
typedef _STL::_Rb_tree<const WeaponSetFlags, WeaponTemplateSetPair,
	_STL::_Select1st<WeaponTemplateSetPair>, WeaponTemplateSetMapHelper,
	_STL::allocator<WeaponTemplateSetPair> > WeaponTemplateSetTree;

template WeaponTemplateSetTree::iterator
WeaponTemplateSetTree::insert_unique( WeaponTemplateSetTree::iterator,
	const WeaponTemplateSetPair & );

// The un-hinted insert_unique and the find of the same tree (dumps beside the
// hinted insert: 0x00140F90/0x00141150 and 0x00141220/0x001412A0).
template _STL::pair<WeaponTemplateSetTree::iterator, bool> WeaponTemplateSetTree::insert_unique( const WeaponTemplateSetPair & );
const WeaponTemplateSetPair *bfmeFindAnchorWeaponTemplateSetTree( const WeaponTemplateSetTree &tree, const WeaponSetFlags &key )
{
	WeaponTemplateSetTree::const_iterator it = tree.find( key );
	if ( it == tree.end() )
		return 0;
	return &( *it );
}
