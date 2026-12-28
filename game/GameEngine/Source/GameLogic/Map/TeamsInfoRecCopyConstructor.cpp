// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/asciistring_downloadmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// BFME 1 TeamsInfoRec copy constructor, retail 0x0019D2E0..0x0019D2CF (239 B).
// The ILT thunk at 0x0000AF47 forwards here and tools/ilt_oracle.py CONFIRMS
// ??0TeamsInfoRec@@QAE@ABV0@@Z at this address (the old BfmeTmpACH spelling is
// invented and contradicted).  The BFME 2-Rebuild SidesList.cpp copy constructor
// has the same steps: default-construct the index map, copy the team vector and
// the two shorts, then insert each source index entry and walk the
// m_overridesID chain of the copied records, storing the inserted iterator.
// The private view matches the BFME 1 0x1C-byte layout: map at +0, vector at
// +0xC, m_numActive/m_freeHead at +0x18/+0x1A.

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include "PreRTS.h"
#include "Common/AsciiString.h"

struct Rva0019BC70Key
{
	AsciiString first;
	AsciiString second;
};

namespace _STL
{
template <> struct less<Rva0019BC70Key>
{
	bool operator()( const Rva0019BC70Key &left,
		const Rva0019BC70Key &right ) const
	{
		return ((const StringBase<char> &)left.first).compare( (const StringBase<char> &)right.first ) < 0
			|| ( !( ((const StringBase<char> &)right.first).compare( (const StringBase<char> &)left.first ) < 0 )
				&& ((const StringBase<char> &)left.second).compare( (const StringBase<char> &)right.second ) < 0 );
	}
};
}

struct Rva0019BC70Value
{
	int m_id;
};

typedef _STL::pair<const Rva0019BC70Key, Rva0019BC70Value> Rva0019BC70Pair;

typedef _STL::_Rb_tree<Rva0019BC70Key, Rva0019BC70Pair,
	_STL::_Select1st<Rva0019BC70Pair>, _STL::less<Rva0019BC70Key>,
	_STL::allocator<Rva0019BC70Pair> > Rva0019BC70Tree;

extern "C" void __identifier("??$_Construct@URva001954D0@@U1@@_STL@@YAXPAURva001954D0@@ABU1@@Z")() throw(...);

// The node insert at 0x00198190 constructs its pair through ILT 0x00017FD0. Spelling that
// call here lets this file's copy of the insert compile to the retail bytes.
namespace _STL
{
template <> inline void _Construct( Rva0019BC70Pair *destination, const Rva0019BC70Pair &value )
{
	((void (__cdecl *)( Rva0019BC70Pair *, const Rva0019BC70Pair & ))__identifier("??$_Construct@URva001954D0@@U1@@_STL@@YAXPAURva001954D0@@ABU1@@Z"))( destination, value );
}

// Retail inlines the node allocation, without STLport's exception block.
template <> __forceinline _Rb_tree_node<Rva0019BC70Pair> *Rva0019BC70Tree::_M_create_node(
	const Rva0019BC70Pair &value )
{
	_Link_type node = (_Link_type)__node_alloc<true, 0>::allocate( sizeof( _Rb_tree_node<Rva0019BC70Pair> ) );
	_Construct( &node->_M_value_field, value );
	return node;
}
}

typedef _STL::map<Rva0019BC70Key, Rva0019BC70Value> Rva0019BC70Map;

struct BfmeRefRecord
{
	short m_word0;
	short m_word2;
	short m_word4;
	short m_word6;
	int m_word8;
	short *m_reference;
};

class BfmeRefRecordVector
{
public:
	BfmeRefRecordVector(const BfmeRefRecordVector &source);
	// Keep the member's destructor non-trivial so the constructor's exception
	// cleanup has retail's EH state transition; the copy constructor is the only
	// body this unit emits.
	~BfmeRefRecordVector() { m_begin = 0; m_end = 0; }
	BfmeRefRecord *begin() { return m_begin; }

	BfmeRefRecord *m_begin;
	BfmeRefRecord *m_end;
	int m_allocator;
};

class TeamsInfoRec
{
public:
	TeamsInfoRec(const TeamsInfoRec &that);

	Rva0019BC70Map m_index;
	BfmeRefRecordVector m_teams;
	short m_numActive;
	short m_freeHead;
};

TeamsInfoRec::TeamsInfoRec(const TeamsInfoRec &that)
	: m_teams(that.m_teams), m_numActive(that.m_numActive), m_freeHead(that.m_freeHead)
{
	Rva0019BC70Map::iterator hint = m_index.begin();
	Rva0019BC70Map::const_iterator end = that.m_index.end();
	for (Rva0019BC70Map::const_iterator it = that.m_index.begin(); it != end; ++it)
	{
		Rva0019BC70Map::iterator inserted = m_index.insert(hint, *it);
		for (Int id = inserted->second.m_id; id != 0; id = (m_teams.begin() + id)->m_word4)
			(m_teams.begin() + id)->m_word8 = (int)inserted._M_node;
		hint = inserted;
	}
}
