// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/asciistring_downloadmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport

// Existing 310-byte unhinted insertion at retail RVA 0x00063230.
// Corrected to the ArchiveFile pointer-map type proven by its callers.
// The retail layout macro preserves the same-node begin insertion case.

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include "PreRTS.h"
#include "Common/AsciiString.h"

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

class ArchiveFile;
typedef _STL::pair<const AsciiString, ArchiveFile *> Rva00063230ArchivePair;

typedef _STL::_Rb_tree<AsciiString, Rva00063230ArchivePair,
	_STL::_Select1st<Rva00063230ArchivePair>,
	_STL::less<AsciiString>, _STL::allocator<Rva00063230ArchivePair> >
	Rva00063230ArchiveTree;

// retail 0x00063230, inserting through the _M_insert at 0x00063140
template _STL::pair<Rva00063230ArchiveTree::iterator, bool>
Rva00063230ArchiveTree::insert_unique( const Rva00063230ArchivePair & );

// ArchiveFileSystem.cpp clears its file map through a view of the tree.
class MatchedBodyView {};
extern "C" void __identifier( "?_M_erase@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V1@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@V1@@_STL@@@2@@Z" )() throw( ... );

struct Rva00049E13FileMap
{
private:
	void _M_erase( void *root );
};

// ?_M_erase@Rva00049E13FileMap@@AAEXPAX@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
void Rva00049E13FileMap::_M_erase( void *root )
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )( void * ); } call;
	call.symbol = &__identifier( "?_M_erase@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V1@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@V1@@_STL@@@2@@Z" );
	( ( ( MatchedBodyView * )( void * )this )->*call.member )( root );
}
