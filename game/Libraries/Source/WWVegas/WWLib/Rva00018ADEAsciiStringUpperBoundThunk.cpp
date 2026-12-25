// cl: /DNDEBUG /MD /EHsc
// The three callers use this incremental-link thunk for the set<AsciiString>
// upper-bound specialization already matched at retail 0x000804D0.

#include "ascii_string.h"

namespace _STL
{
	template <class Value>
	struct _Rb_tree_node
	{
	};

	class AsciiStringTreeUpperBoundShim
	{
	public:
		_Rb_tree_node<AsciiString> *upper_bound(const AsciiString &) const;
	};
}

class Rva00018ADEThunk
{
public:
	_STL::_Rb_tree_node<AsciiString> *forward(const AsciiString &key) const;
};

_STL::_Rb_tree_node<AsciiString> *Rva00018ADEThunk::forward(
	const AsciiString &key) const
{
	return ((const _STL::AsciiStringTreeUpperBoundShim *)this)->upper_bound(key);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?upper_bound@AsciiStringTreeUpperBoundShim@_STL@@QBEPAU?$_Rb_tree_node@VAsciiString@@@2@ABVAsciiString@@@Z=?_M_upper_bound@?$_Rb_tree@VAsciiString@@V1@U?$_Identity@VAsciiString@@@_STL@@U?$less@VAsciiString@@@3@V?$allocator@VAsciiString@@@3@@_STL@@ABEPAU?$_Rb_tree_node@VAsciiString@@@2@ABVAsciiString@@@Z")
