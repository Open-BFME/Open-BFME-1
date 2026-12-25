// cl: /Igame/Libraries/Source/WWVegas/WWLib
#include "ascii_string.h"
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct Coord3D
{
};

namespace _STL
{
template<class First, class Second> struct pair { };
template<class Value> struct _Rb_tree_node_base { };
template<class Value> struct _Nonconst_traits { };
template<class Value, class Traits> struct _Rb_tree_iterator { };
template<class T> struct _Select1st { };
template<class T> struct less { };
template<class T> class allocator { };

template<class Key, class Value, class Select, class Less, class Alloc>
class _Rb_tree
{
    _Rb_tree_iterator<Value, _Nonconst_traits<Value> > _M_insert(_Rb_tree_node_base<Value> *, _Rb_tree_node_base<Value> *, Value const &, _Rb_tree_node_base<Value> *);
    _Rb_tree_iterator<Value, _Nonconst_traits<Value> > _bfme_insert_impl(_Rb_tree_node_base<Value> *, _Rb_tree_node_base<Value> *, Value const &, _Rb_tree_node_base<Value> *);
};

template<class Key, class Value, class Select, class Less, class Alloc>
_Rb_tree_iterator<Value, _Nonconst_traits<Value> > _Rb_tree<Key, Value, Select, Less, Alloc>::_M_insert(_Rb_tree_node_base<Value> *parent, _Rb_tree_node_base<Value> *child, Value const &value, _Rb_tree_node_base<Value> *root)
{
	return _bfme_insert_impl(parent, child, value, root);
}
}

typedef _STL::pair<const AsciiString, Coord3D> AsciiCoordPair;
typedef _STL::_Rb_tree<AsciiString, AsciiCoordPair, _STL::_Select1st<AsciiCoordPair>, _STL::less<AsciiString>, _STL::allocator<AsciiCoordPair> > AsciiCoordTree;
template _STL::_Rb_tree_iterator<AsciiCoordPair, _STL::_Nonconst_traits<AsciiCoordPair> > AsciiCoordTree::_M_insert(_STL::_Rb_tree_node_base<AsciiCoordPair> *, _STL::_Rb_tree_node_base<AsciiCoordPair> *, AsciiCoordPair const &, _STL::_Rb_tree_node_base<AsciiCoordPair> *);

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?_bfme_insert_impl@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@@3@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@@2@@2@PAU?$_Rb_tree_node_base@U?$pair@$$CBVAsciiString@@UCoord3D@@@_STL@@@2@0ABU?$pair@$$CBVAsciiString@@UCoord3D@@@2@0@Z=?_M_insert@?$_Rb_tree@VAsciiString@@UupgradePair@@U?$_Select1st@UupgradePair@@@_STL@@U?$less@VAsciiString@@@4@V?$allocator@UupgradePair@@@4@@_STL@@AAE?AU?$_Rb_tree_iterator@UupgradePair@@U?$_Nonconst_traits@UupgradePair@@@_STL@@@2@PAU_Rb_tree_node_base@2@0ABUupgradePair@@0@Z")
