// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Retail 0x0002BD3C, 5 bytes: the incremental-link thunk to 0x005671E0, the
// private _M_copy of PreferenceMap's tree (PreferenceMapAssign.cpp).
#define _STLP_NO_EXCEPTIONS 1
#include <map>
#include "ascii_string.h"

typedef _STL::pair<const AsciiString, AsciiString> PreferencePair;
typedef _STL::_Rb_tree_node<PreferencePair> PreferenceNode;
typedef _STL::_Rb_tree<AsciiString, PreferencePair, _STL::_Select1st<PreferencePair>,
	_STL::less<AsciiString>, _STL::allocator<PreferencePair> > PreferenceTree;

PreferenceNode *__fastcall j_0002bd3c( PreferenceTree *tree, int, PreferenceNode *from, PreferenceNode *parent );

namespace _STL
{
// _M_copy is private.  This view of the tree declares it as STLport does and
// lets the thunk below call it.
template <>
class _Rb_tree<AsciiString, PreferencePair, _Select1st<PreferencePair>,
	less<AsciiString>, allocator<PreferencePair> >
{
	friend PreferenceNode *__fastcall ::j_0002bd3c( PreferenceTree *, int, PreferenceNode *, PreferenceNode * );

private:
	PreferenceNode *_M_copy( PreferenceNode *from, PreferenceNode *parent );
};
}

PreferenceNode *__fastcall j_0002bd3c( PreferenceTree *tree, int, PreferenceNode *from, PreferenceNode *parent )
{
	return tree->_M_copy( from, parent );
}
