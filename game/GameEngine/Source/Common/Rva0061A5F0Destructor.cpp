// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME7: the destructor at 0x0061A5F0 (312 B), no vtable (non-
// polymorphic member/aggregate).  Reverse member unwind: thirteen
// BFMERetailAsciiString members, three opaque 0xC-byte members (the
// generic AttributeModifierAuraUpdateModuleDataMemberB pin), and one
// BigBlockReleases-style vector holder (elemsize 8, threshold 128) at
// +0x40/+0x44/+0x48.  Member types are opaque address-derived shells sized
// from the offsets with out-of-line destructors; the destructor body is
// empty and the compiler-generated reverse unwind reproduces retail
// exactly.

namespace _STL
{

template <bool __threads, int __inst>
class __node_alloc
{
	static void _M_deallocate( void *p, unsigned int n );

public:
	static void deallocate( void *p, unsigned int n )
	{
		if ( n > 128 )
			::operator delete( p );
		else
			_M_deallocate( p, n );
	}
};

}

class BFMERetailAsciiString
{
public:
	void releaseBuffer( void );

private:
	char *m_data;
};

// Destroys through a differently named helper so this TU emits no colliding
// ??1BFMERetailAsciiString@@QAE@XZ COMDAT (retail keeps the 0x0000D828 carve).
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString() {}
	~BfmeRetString() { releaseBuffer(); }
};

class AttributeModifierAuraUpdateModuleDataMemberB
{
public:
	~AttributeModifierAuraUpdateModuleDataMemberB();

private:
	char m_body[ 0xC ];
};

struct Rva0061A5F0Elem8
{
	char m_bytes[ 8 ];
};

struct Rva0061A5F0VectorHolder
{
	~Rva0061A5F0VectorHolder()
	{
		if ( m_start )
		{
			_STL::__node_alloc< true, 0 >::deallocate(
				m_start,
				( m_cap - m_start ) * sizeof( Rva0061A5F0Elem8 ) );
		}
	}

	Rva0061A5F0Elem8 *m_start;
	Rva0061A5F0Elem8 *m_finish;
	Rva0061A5F0Elem8 *m_cap;
};

class Rva0061A5F0
{
public:
	~Rva0061A5F0();

private:
	BfmeRetString m_str00;
	BfmeRetString m_str04;
	BfmeRetString m_str08;
	BfmeRetString m_str0C;
	BfmeRetString m_str10;
	BfmeRetString m_str14;
	BfmeRetString m_str18;
	BfmeRetString m_str1C;
	BfmeRetString m_str20;
	BfmeRetString m_str24;
	unsigned char m_unreconstructed28[ 0x2C - 0x28 ];
	AttributeModifierAuraUpdateModuleDataMemberB m_member2C;
	BfmeRetString m_str38;
	BfmeRetString m_str3C;
	Rva0061A5F0VectorHolder m_vector40;
	unsigned char m_unreconstructed4C[ 0x50 - 0x4C ];
	AttributeModifierAuraUpdateModuleDataMemberB m_member50;
	AttributeModifierAuraUpdateModuleDataMemberB m_member5C;
	unsigned char m_unreconstructed68[ 0x94 - 0x68 ];
	BfmeRetString m_str94;
};

// ??1Rva0061A5F0@@QAE@XZ
Rva0061A5F0::~Rva0061A5F0()
{
}

// Nothing defines ??1AttributeModifierAuraUpdateModuleDataMemberB@@QAE@XZ; its pin 0x00026AB2 is the matched five-byte
// ILT ?j_00026ab2@@YAXXZ (game/gen_small/thunks_018.cpp), so bind the declaration
// there instead of giving it a body retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1AttributeModifierAuraUpdateModuleDataMemberB@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
