// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// The 5-byte incremental-link thunk at 0x0002E15E forwards to the matched
// map<AsciiString, Coord3D> tree-copy body at 0x000BFF50.
#define _STLP_NO_EXCEPTIONS 1
#include <map>

#include "ascii_string.h"



#include "../../../Libraries/Include/Lib/Coord3D.h"


namespace _STL
{
class AsciiCoordTreeCopyShim
{
public:
	_Rb_tree_node<pair<const AsciiString, Coord3D> > *copy(
		_Rb_tree_node<pair<const AsciiString, Coord3D> > *destination,
		_Rb_tree_node<pair<const AsciiString, Coord3D> > *source);
};
}

class Rva0002E15EAsciiStringCoordTreeCopyThunk
{
public:
	_STL::_Rb_tree_node<_STL::pair<const AsciiString, Coord3D> > *forward(
		_STL::_Rb_tree_node<_STL::pair<const AsciiString, Coord3D> > *destination,
		_STL::_Rb_tree_node<_STL::pair<const AsciiString, Coord3D> > *source);
};

_STL::_Rb_tree_node<_STL::pair<const AsciiString, Coord3D> > *
Rva0002E15EAsciiStringCoordTreeCopyThunk::forward(
	_STL::_Rb_tree_node<_STL::pair<const AsciiString, Coord3D> > *destination,
	_STL::_Rb_tree_node<_STL::pair<const AsciiString, Coord3D> > *source)
{
	return ((_STL::AsciiCoordTreeCopyShim *)this)->copy(destination, source);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?copy@AsciiCoordTreeCopyShim@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@@2@PAU32@0@Z=?_M_copy@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@@3@@_STL@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@@2@PAU32@0@Z")
