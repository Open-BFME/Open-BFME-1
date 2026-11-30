// cl: -GX
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

// A hundred and eighty-eight tiny __thiscall members that hand control to a
// __thiscall member of a sub-object held at a fixed offset inside the class:
//
//     add ecx,<OFFSET> / jmp <REL32>
//
// WHAT THE BYTES SHOW.  `this` arrives in ecx, a constant is added to it, and
// control leaves through a jmp, so the callee inherits this frame unchanged and
// its `ret` returns to OUR caller.  The bare jmp preserves any stack arguments
// from this function's caller; the callee's `ret` decides their cleanup.  A
// signature therefore needs independent evidence for each target.  In
// particular, 0x00594000 forwards one pointer-sized argument and its callee
// 0x00593A30 ends in `ret 4`.  The added constant is the offset of the
// receiver inside the object.
//
// TWO AXES, AND NEITHER IS INFERRED: the offset is an immediate operand and the
// target is the displacement, so both are read straight off the instruction
// pair rather than fitted.  A hundred and eighty-eight members over ninety-one
// callees at forty-one distinct offsets.  Two callees carry most of the
// fan-in -- one reached by fifty members and one by twenty-six -- which is why
// members outnumber callees.  Members that share BOTH a callee and an offset
// are separate functions that compile to the same nine bytes, not aliases: each
// occupies its own address in the image, and a fold would have left one.
//
// Five of the offsets are NEGATIVE -- three at -32, one at -16 and one at -228.
// The compiler spells a subtraction of a constant from ecx as an addition of
// its negation, so those bodies read `add ecx,-N`, and the receiver sits BEFORE
// the object rather than inside it.  That is why the receiver is reached by
// pointer arithmetic here instead of being declared as a member: a member at a
// negative offset cannot be spelled, and using one spelling for all hundred and
// eighty-eight keeps the family a single shape.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address; the callee
// pins are address-derived and additive.

#include <vector>
#include "../../../Libraries/Source/WWVegas/WW3D2/texturefilter.h"

class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	char *m_data;
};

template <class T> class StringBase
{
public:
	~StringBase() { releaseBuffer(); }
	void set( const StringBase<T> &other );

private:
	void releaseBuffer();
	T *m_data;
};

struct Gen000DD310Fields
{
	char m_padding[0x14];
	StringBase<unsigned short> m_wide;
	BFMERetailAsciiString m_tail;
};

struct Gen000DD310Entry
{
	BFMERetailAsciiString m_ascii;
	char m_padding[0x40];
	Gen000DD310Fields m_fields;
};

template class _STL::vector<Gen000DD310Entry>;

#define BFME_OFFSET_TAIL_CALLEE( ADDR )                                   \
	class Gen##ADDR                                                       \
	{                                                                     \
	public:                                                               \
		void handle();                                                    \
	};

#define BFME_OFFSET_TAIL_THUNK( NAME, CALLEE, OFFSET )                    \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		void invoke();                                                    \
	};                                                                    \
	void NAME::invoke()                                                   \
	{                                                                     \
		( (CALLEE *)( (char *)this + ( OFFSET ) ) )->handle();            \
	}

// Some members jump to an incremental-link thunk whose target body already
// carries another ledger name, so no address-derived callee may be pinned on
// it. Those are spelled through the ILT entry itself -- the REL32 retail
// encodes -- called as a __thiscall member on the offset receiver.
class BfmeOffsetTailIltReceiver {};
#define BFME_OFFSET_TAIL_THUNK_ILT( NAME, ILT, OFFSET )                     \
	void ILT();                                                           \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		void invoke();                                                    \
	};                                                                    \
	void NAME::invoke()                                                   \
	{                                                                     \
		union { void ( *raw )(); void ( BfmeOffsetTailIltReceiver::*member )(); } target; \
		target.raw = ILT;                                                 \
		( ( (BfmeOffsetTailIltReceiver *)( (char *)this + ( OFFSET ) ) )->*target.member )(); \
	}

// The callee at 0x0089CC10 is retail's `int get() const` member of
// Rva0089CC10Object (matched in Rva0089CC10ConditionalOffset.cpp), so it is
// spelled by that class and member name instead of the address-derived pair.
// Its result is discarded here because the jmp hands the return to the callee;
// the nine bytes are the same either way.
#define BFME_OFFSET_TAIL_CALLEE_GET( ADDR )                               \
	class Rva##ADDR##Object                                               \
	{                                                                     \
	public:                                                               \
		int get() const;                                                  \
	};

#define BFME_OFFSET_TAIL_THUNK_GET( NAME, CALLEE, OFFSET )                 \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		void invoke();                                                    \
	};                                                                    \
	void NAME::invoke()                                                   \
	{                                                                     \
		( (CALLEE *)( (char *)this + ( OFFSET ) ) )->get();               \
	}

// One stack word is inherited by the tail target at 0x00593A30 (ret 4).
#define BFME_OFFSET_TAIL_THUNK_ARG1( NAME, CALLEE, OFFSET )               \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		void invoke( void *item );                                         \
	};                                                                    \
	void NAME::invoke( void *item )                                       \
	{                                                                     \
		( (CALLEE *)( (char *)this + ( OFFSET ) ) )->handle( item );      \
	}

// Two stack words are inherited by the tail target at 0x00362760 (ret 8);
// the matched caller 0x0049A540 pushes an index and a visitor pointer.
#define BFME_OFFSET_TAIL_THUNK_ARG2( NAME, CALLEE, OFFSET )               \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		void invoke( int index, void *item );                             \
	};                                                                    \
	void NAME::invoke( int index, void *item )                            \
	{                                                                     \
		( (CALLEE *)( (char *)this + ( OFFSET ) ) )->handle( index, item ); \
	}

BFME_OFFSET_TAIL_CALLEE( 00064110 )
BFME_OFFSET_TAIL_CALLEE( 00064800 )
BFME_OFFSET_TAIL_CALLEE( 00065090 )
BFME_OFFSET_TAIL_CALLEE( 000650B0 )
BFME_OFFSET_TAIL_CALLEE( 000658A0 )
BFME_OFFSET_TAIL_CALLEE( 000681C0 )
BFME_OFFSET_TAIL_CALLEE( 000775F0 )
BFME_OFFSET_TAIL_CALLEE( 00096F60 )
BFME_OFFSET_TAIL_CALLEE( 000A5150 )
BFME_OFFSET_TAIL_CALLEE( 000C7DA0 )
BFME_OFFSET_TAIL_CALLEE( 000C7DC0 )
BFME_OFFSET_TAIL_CALLEE( 000DD310 )
BFME_OFFSET_TAIL_CALLEE( 000E5E70 )
BFME_OFFSET_TAIL_CALLEE( 000FD1D0 )
BFME_OFFSET_TAIL_CALLEE( 00105CC0 )
BFME_OFFSET_TAIL_CALLEE( 00152530 )
BFME_OFFSET_TAIL_CALLEE( 00196F30 )
BFME_OFFSET_TAIL_CALLEE( 0019D850 )
BFME_OFFSET_TAIL_CALLEE( 001ACC70 )
BFME_OFFSET_TAIL_CALLEE( 001EAE70 )
BFME_OFFSET_TAIL_CALLEE( 001EAEF0 )
BFME_OFFSET_TAIL_CALLEE( 001EAFA0 )
BFME_OFFSET_TAIL_CALLEE( 00234130 )
BFME_OFFSET_TAIL_CALLEE( 002551F0 )
BFME_OFFSET_TAIL_CALLEE( 00269C50 )
BFME_OFFSET_TAIL_CALLEE( 00296F90 )
BFME_OFFSET_TAIL_CALLEE( 002A4660 )
BFME_OFFSET_TAIL_CALLEE( 002BA240 )
// Retail RVA 0x0026EDD0 forwards three arguments to the matched ret-12
// dispatcher at 0x002E0E30. The original zero-argument view hid its ABI.
class Rva002E0E30
{
public:
    void rva002E0E30Handle(int key, void *object, void *arguments);
};
BFME_OFFSET_TAIL_CALLEE( 00352C20 )
class Rva00361250Target;
class Rva00361250Owner
{
public:
	void applyIndicatorColor( Rva00361250Target *target, int index );
};
BFME_OFFSET_TAIL_CALLEE( 003612E0 )
BFME_OFFSET_TAIL_CALLEE( 00361350 )
BFME_OFFSET_TAIL_CALLEE( 003613A0 )
BFME_OFFSET_TAIL_CALLEE( 00361420 )
BFME_OFFSET_TAIL_CALLEE( 003614D0 )
BFME_OFFSET_TAIL_CALLEE( 00361530 )
// 0x00362760 is the matched Gen00362760::handle(int index, void *visitor)
// (Gen00362760ElemHandle.cpp), which ends in `ret 8`.
class Gen00362760
{
public:
	void handle( int index, void *visitor );
};
BFME_OFFSET_TAIL_CALLEE( 00363050 )
BFME_OFFSET_TAIL_CALLEE( 003631D0 )
BFME_OFFSET_TAIL_CALLEE( 00363360 )
BFME_OFFSET_TAIL_CALLEE( 003634F0 )
BFME_OFFSET_TAIL_CALLEE( 00363690 )
BFME_OFFSET_TAIL_CALLEE( 003664A0 )
BFME_OFFSET_TAIL_CALLEE( 00366970 )
BFME_OFFSET_TAIL_CALLEE( 00366C80 )
BFME_OFFSET_TAIL_CALLEE( 003677B0 )
BFME_OFFSET_TAIL_CALLEE( 00386910 )
BFME_OFFSET_TAIL_CALLEE( 003BB000 )
BFME_OFFSET_TAIL_CALLEE( 003C0060 )
BFME_OFFSET_TAIL_CALLEE( 003D1380 )
BFME_OFFSET_TAIL_CALLEE( 004247C0 )
BFME_OFFSET_TAIL_CALLEE( 0042B5D0 )
BFME_OFFSET_TAIL_CALLEE( 00458310 )
BFME_OFFSET_TAIL_CALLEE( 00458400 )
BFME_OFFSET_TAIL_CALLEE( 00469DB0 )
BFME_OFFSET_TAIL_CALLEE( 0046AD10 )
BFME_OFFSET_TAIL_CALLEE( 0046BDF0 )
BFME_OFFSET_TAIL_CALLEE( 0046C090 )
BFME_OFFSET_TAIL_CALLEE( 0046C330 )
BFME_OFFSET_TAIL_CALLEE( 004C5EF0 )
BFME_OFFSET_TAIL_CALLEE( 004C6000 )
BFME_OFFSET_TAIL_CALLEE( 004EA090 )
BFME_OFFSET_TAIL_CALLEE( 00588AD0 )
BFME_OFFSET_TAIL_CALLEE( 0058B840 )
BFME_OFFSET_TAIL_CALLEE( 0058BC20 )
BFME_OFFSET_TAIL_CALLEE( 0058BCD0 )
BFME_OFFSET_TAIL_CALLEE( 0058BD70 )
BFME_OFFSET_TAIL_CALLEE( 0058D820 )
class Gen00593A30
{
public:
	void handle( void *item );
};
BFME_OFFSET_TAIL_CALLEE( 00594D60 )
BFME_OFFSET_TAIL_CALLEE( 005C21D0 )
BFME_OFFSET_TAIL_CALLEE( 005EF6C0 )
BFME_OFFSET_TAIL_CALLEE( 005FE750 )
BFME_OFFSET_TAIL_CALLEE( 00706F70 )
BFME_OFFSET_TAIL_CALLEE( 00887940 )
BFME_OFFSET_TAIL_CALLEE( 00887C90 )
BFME_OFFSET_TAIL_CALLEE( 008881D0 )
BFME_OFFSET_TAIL_CALLEE( 00888530 )
BFME_OFFSET_TAIL_CALLEE( 0089C880 )
BFME_OFFSET_TAIL_CALLEE_GET( 0089CC10 )
BFME_OFFSET_TAIL_CALLEE( 0089CC30 )
BFME_OFFSET_TAIL_CALLEE( 008BDE20 )
BFME_OFFSET_TAIL_CALLEE( 008FC5B0 )
BFME_OFFSET_TAIL_CALLEE( 0090DF10 )
BFME_OFFSET_TAIL_CALLEE( 00920BC0 )
BFME_OFFSET_TAIL_CALLEE( 009435A0 )
BFME_OFFSET_TAIL_CALLEE( 0095FEF0 )
BFME_OFFSET_TAIL_CALLEE( 00960050 )
BFME_OFFSET_TAIL_CALLEE( 00975020 )

BFME_OFFSET_TAIL_THUNK( Rva0005DC00, Gen008FC5B0, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00061DC0, Gen00887C90, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00061DD0, Gen00887C90, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00072480, Gen00887940, 60 )
BFME_OFFSET_TAIL_THUNK( Rva000782A0, Gen000775F0, 8 )
// 0x00087DF0: MapObject::setName, the name string at +20 set from the argument
// (identity_evidence/00087df0-mapobject-setname-matched-caller.md).
class AsciiString;
class MapObject
{
public:
	void setName( const AsciiString &name );
};
void MapObject::setName( const AsciiString &name )
{
	( (StringBase<char> *)( (char *)this + 20 ) )->set( *(const StringBase<char> *)&name );
}
BFME_OFFSET_TAIL_THUNK( Rva0008E440, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva000A5640, Gen000A5150, 4 )
BFME_OFFSET_TAIL_THUNK( Rva000A9CF0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva000AFC70, Gen00887C90, 8 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva000C3C40, j_0003c8e9, 612 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva000C8E70, j_00045dc7, 1584 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva000C8E80, j_0000fdf8, 1584 )
BFME_OFFSET_TAIL_THUNK( Rva000C93C0, Gen000C7DA0, 48 )
BFME_OFFSET_TAIL_THUNK( Rva000C93D0, Gen000C7DC0, 48 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva000CFF30, j_00031f8e, 140 )
BFME_OFFSET_TAIL_THUNK( Rva000DD430, Gen000DD310, 4 )
BFME_OFFSET_TAIL_THUNK( Rva000E49E0, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva000ED410, Gen00887C90, 624 )
BFME_OFFSET_TAIL_THUNK( Rva000ED570, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva000FD010, Gen00887940, 28 )
BFME_OFFSET_TAIL_THUNK( Rva00101C80, Gen00105CC0, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0010A6F0, Gen00887C90, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0010DB50, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva001266B0, Gen00887940, 24 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva00132AD0, j_000497d3, 200 )
BFME_OFFSET_TAIL_THUNK( Rva00133C00, Gen00887C90, 32 )
BFME_OFFSET_TAIL_THUNK( Rva0013AD20, Gen00887940, 12 )
BFME_OFFSET_TAIL_THUNK( Rva0013B8E0, Gen00887940, 12 )
BFME_OFFSET_TAIL_THUNK( Rva00181ED0, Gen00152530, 68 )
BFME_OFFSET_TAIL_THUNK( Rva0018F1F0, Gen00887C90, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0018F200, Gen00887C90, 52 )
BFME_OFFSET_TAIL_THUNK( Rva00191910, Gen000681C0, 12 )
BFME_OFFSET_TAIL_THUNK( Rva00197910, Gen00196F30, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00197920, Gen00196F30, 4 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva0019BE40, j_00023786, 1584 )
BFME_OFFSET_TAIL_THUNK( Rva0019DFC0, Gen0019D850, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0019DFD0, Gen0019D850, 4 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva001AC3C0, j_000455de, 1372 )
BFME_OFFSET_TAIL_THUNK( Rva001ACEB0, Gen001ACC70, 72 )
BFME_OFFSET_TAIL_THUNK( Rva001B5050, Gen00887C90, 12 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva001BD360, j_0002fdc4, 368 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva001BD640, j_0003c0ab, 696 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva001BD650, j_0004686c, 696 )
BFME_OFFSET_TAIL_THUNK( Rva001BE0F0, Gen001EAE70, 612 )
BFME_OFFSET_TAIL_THUNK( Rva001BF560, Gen001EAFA0, 612 )
BFME_OFFSET_TAIL_THUNK( Rva001C0B80, Gen00887C90, 4 )
BFME_OFFSET_TAIL_THUNK( Rva001C0B90, Gen00888530, 120 )
BFME_OFFSET_TAIL_THUNK( Rva001C0BA0, Gen00887C90, 76 )
BFME_OFFSET_TAIL_THUNK( Rva001C0BB0, Gen00887C90, 132 )
BFME_OFFSET_TAIL_THUNK( Rva001C36A0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva001C4230, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva001DB710, Gen00887C90, 4 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva001E0AC0, j_0001bd74, 612 )
BFME_OFFSET_TAIL_THUNK( Rva001F2420, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva001F2440, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva001F2A90, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00200830, Gen002551F0, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00221B60, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00234E50, Gen00234130, -228 )
BFME_OFFSET_TAIL_THUNK( Rva00251CE0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00252370, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00252390, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva002523B0, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00252A40, Gen000658A0, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0026A190, Gen00269C50, -16 )
class Rva0026EDD0
{
public:
    void invoke(int key, void *object, void *arguments);
};

void Rva0026EDD0::invoke(int key, void *object, void *arguments)
{
    ((Rva002E0E30 *)((char *)this + 516))->rva002E0E30Handle(
        key, object, arguments);
}
BFME_OFFSET_TAIL_THUNK( Rva00272EC0, Gen000E5E70, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00293260, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00297120, Gen00296F90, -32 )
BFME_OFFSET_TAIL_THUNK( Rva002A4780, Gen002A4660, -32 )
BFME_OFFSET_TAIL_THUNK( Rva002BAA30, Gen002BA240, -32 )
BFME_OFFSET_TAIL_THUNK( Rva002D9380, Gen00887940, 724 )
BFME_OFFSET_TAIL_THUNK( Rva002D9390, Gen00887940, 728 )
BFME_OFFSET_TAIL_THUNK( Rva002DFCF0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva002ED3B0, j_0000e700, 696 )
BFME_OFFSET_TAIL_THUNK( Rva002ED4A0, Gen00887C90, 108 )
BFME_OFFSET_TAIL_THUNK( Rva002F1450, Gen00887C90, 24 )
BFME_OFFSET_TAIL_THUNK( Rva003366D0, Gen00887C90, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00351230, Gen00887940, 16 )
BFME_OFFSET_TAIL_THUNK( Rva00351970, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00351980, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00354A60, Gen00352C20, 4 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva00360760, j_00020fef, 1668 )
BFME_OFFSET_TAIL_THUNK( Rva00360ED0, Gen00887C90, 16 )
BFME_OFFSET_TAIL_THUNK( Rva00360EE0, Gen00887C90, 20 )
BFME_OFFSET_TAIL_THUNK( Rva0036B9C0, Gen00887C90, 256 )
BFME_OFFSET_TAIL_THUNK( Rva0036CCA0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0036CCB0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0037D720, Gen00887C90, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00383820, Gen00366970, 368 )
BFME_OFFSET_TAIL_THUNK( Rva00383830, Gen00363690, 368 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva00383840, j_00002e64, 368 )
BFME_OFFSET_TAIL_THUNK( Rva00383850, Gen00366C80, 368 )
BFME_OFFSET_TAIL_THUNK( Rva00383860, Gen003612E0, 368 )
BFME_OFFSET_TAIL_THUNK( Rva00383870, Gen003631D0, 368 )
BFME_OFFSET_TAIL_THUNK( Rva00383880, Gen00363360, 368 )
BFME_OFFSET_TAIL_THUNK( Rva00383890, Gen003634F0, 368 )
BFME_OFFSET_TAIL_THUNK( Rva003838A0, Gen00363050, 368 )
BFME_OFFSET_TAIL_THUNK( Rva003838B0, Gen003664A0, 368 )
BFME_OFFSET_TAIL_THUNK( Rva003838C0, Gen00361350, 368 )
BFME_OFFSET_TAIL_THUNK( Rva003838D0, Gen003613A0, 368 )
BFME_OFFSET_TAIL_THUNK( Rva003838E0, Gen003677B0, 368 )
BFME_OFFSET_TAIL_THUNK( Rva003838F0, Gen00361420, 368 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva00383900, j_0001c89b, 368 )
BFME_OFFSET_TAIL_THUNK( Rva00383910, Gen003614D0, 368 )
BFME_OFFSET_TAIL_THUNK( Rva00383920, Gen00361530, 368 )
class BfmeGlobFEA
{
public:
	void bfmeCallFEA( void *value, int argument );
};

void BfmeGlobFEA::bfmeCallFEA( void *value, int argument )
{
	( (Rva00361250Owner *)( (char *)this + 368 ) )->applyIndicatorColor(
		(Rva00361250Target *)value, argument );
}
BFME_OFFSET_TAIL_THUNK_ARG2( Rva00383940, Gen00362760, 368 )
BFME_OFFSET_TAIL_THUNK( Rva003851A0, Gen00887C90, 44 )
BFME_OFFSET_TAIL_THUNK( Rva00386080, Gen00887940, 24 )
BFME_OFFSET_TAIL_THUNK( Rva00388730, Gen00386910, 8 )
BFME_OFFSET_TAIL_THUNK( Rva003AC3D0, Gen00064110, 12 )
BFME_OFFSET_TAIL_THUNK( Rva003AC4D0, Gen000650B0, 12 )
BFME_OFFSET_TAIL_THUNK( Rva003B70E0, Gen00065090, 12 )
BFME_OFFSET_TAIL_THUNK( Rva003B7110, Gen00065090, 4 )
BFME_OFFSET_TAIL_THUNK( Rva003BCC60, Gen00887C90, 48 )
BFME_OFFSET_TAIL_THUNK( Rva003BD640, Gen00887C90, 4 )
BFME_OFFSET_TAIL_THUNK( Rva003BD650, Gen00887C90, 8 )
BFME_OFFSET_TAIL_THUNK( Rva003BD660, Gen00887C90, 52 )
BFME_OFFSET_TAIL_THUNK( Rva003BD670, Gen00887C90, 64 )
BFME_OFFSET_TAIL_THUNK( Rva003C04F0, Gen003C0060, 192 )
BFME_OFFSET_TAIL_THUNK( Rva003C60D0, Gen003BB000, 64 )
BFME_OFFSET_TAIL_THUNK( Rva003C6FE0, Gen00887C90, 184 )
BFME_OFFSET_TAIL_THUNK( Rva003C6FF0, Gen00887940, 184 )
BFME_OFFSET_TAIL_THUNK( Rva003D1650, Gen003D1380, 8 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva00410680, j_0001fccb, 696 )
BFME_OFFSET_TAIL_THUNK( Rva00416430, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00425060, Gen004247C0, 16 )
BFME_OFFSET_TAIL_THUNK( Rva0042B6E0, Gen0042B5D0, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0042B6F0, Gen0042B5D0, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00436950, Gen008881D0, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0043FBA0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00443590, Gen000FD1D0, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0045C490, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0045E6D0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00466600, Gen00887C90, 588 )
BFME_OFFSET_TAIL_THUNK( Rva0046B2A0, Gen00469DB0, 108 )
BFME_OFFSET_TAIL_THUNK( Rva0046CA30, Gen0046AD10, 148 )
BFME_OFFSET_TAIL_THUNK( Rva0046DBB0, Gen0046BDF0, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0046DD00, Gen0046C090, 28 )
BFME_OFFSET_TAIL_THUNK( Rva0046DE10, Gen0046BDF0, 128 )
BFME_OFFSET_TAIL_THUNK( Rva0046DEF0, Gen0046C330, 48 )
BFME_OFFSET_TAIL_THUNK( Rva00473610, Gen00887940, 12 )
BFME_OFFSET_TAIL_THUNK( Rva0048EC40, Gen008881D0, 16 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva0049CA20, j_0003d294, 1160 )
BFME_OFFSET_TAIL_THUNK( Rva0049D650, Gen00887C90, 12 )
BFME_OFFSET_TAIL_THUNK( Rva004A3BF0, Gen00887940, 104 )
BFME_OFFSET_TAIL_THUNK( Rva004BC6D0, Gen00887940, 28 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva004C1130, j_00046713, 1160 )
BFME_OFFSET_TAIL_THUNK( Rva004C5EE0, Gen004C5EF0, 8 )
BFME_OFFSET_TAIL_THUNK( Rva004C5FF0, Gen004C6000, 8 )
BFME_OFFSET_TAIL_THUNK( Rva004EA1B0, Gen004EA090, 4 )
// Two stack words are inherited by the matched setter
// Gen_00523380::bfmeSetSlot (0x00523380, via ILT 0x00048C89); the matched
// caller LANAPI::OnAccept (0x006889B0) pushes a slot index and a byte value.
class Gen_00523380
{
public:
	void bfmeSetSlot( unsigned short index, unsigned char value );
};
class Rva00516BB0
{
public:
	void bfmeSetSlot( unsigned short index, unsigned char value );
};
void Rva00516BB0::bfmeSetSlot( unsigned short index, unsigned char value )
{
	( (Gen_00523380 *)( (char *)this + 604 ) )->bfmeSetSlot( index, value );
}
BFME_OFFSET_TAIL_THUNK( Rva0052DBF0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva005711D0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva005896F0, Gen00588AD0, 104 )
BFME_OFFSET_TAIL_THUNK( Rva0058C040, Gen0058B840, 104 )
BFME_OFFSET_TAIL_THUNK( Rva0058D150, Gen0058BCD0, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0058D190, Gen0058BC20, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0058D1D0, Gen0058BD70, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0058FD60, Gen0058D820, 8 )
BFME_OFFSET_TAIL_THUNK_ARG1( Rva00594000, Gen00593A30, 340 )
BFME_OFFSET_TAIL_THUNK( Rva005954D0, Gen00594D60, 696 )
BFME_OFFSET_TAIL_THUNK( Rva005B27D0, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva005BE1A0, Gen00887C90, 188 )
BFME_OFFSET_TAIL_THUNK( Rva005C3000, Gen005C21D0, 124 )
BFME_OFFSET_TAIL_THUNK( Rva005E2F40, Gen005EF6C0, 28 )
BFME_OFFSET_TAIL_THUNK( Rva005ECB50, Gen005FE750, 28 )
BFME_OFFSET_TAIL_THUNK( Rva00602C30, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00609180, Gen00064800, 12 )
BFME_OFFSET_TAIL_THUNK( Rva0060A870, Gen00887C90, 172 )
BFME_OFFSET_TAIL_THUNK( Rva00654BA0, Gen000A5150, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00664D80, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00691F40, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK_ILT( Rva006B0CA0, j_0000afc9, 440 )
BFME_OFFSET_TAIL_THUNK( Rva006DB570, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva006E1800, Gen00096F60, 100 )
BFME_OFFSET_TAIL_THUNK( Rva006E1820, Gen00096F60, 116 )
BFME_OFFSET_TAIL_THUNK( Rva00702600, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00707ED0, Gen00706F70, 104 )
BFME_OFFSET_TAIL_THUNK( Rva0071CD70, Gen0090DF10, 5200 )
BFME_OFFSET_TAIL_THUNK( Rva007326F0, Gen0090DF10, 184 )
BFME_OFFSET_TAIL_THUNK( Rva00740960, Gen00887940, 12 )
BFME_OFFSET_TAIL_THUNK( Rva00749770, Gen00887940, 20 )
BFME_OFFSET_TAIL_THUNK( Rva0075BE00, Gen00458400, 376 )
BFME_OFFSET_TAIL_THUNK( Rva0075C040, Gen00458310, 444 )
BFME_OFFSET_TAIL_THUNK( Rva00762EC0, Gen00887940, 8 )
BFME_OFFSET_TAIL_THUNK( Rva00851330, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva00851340, Gen00887940, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0089A380, Gen0089C880, 8 )
BFME_OFFSET_TAIL_THUNK_GET( Rva0089A3C0, Rva0089CC10Object, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089A3D0, Gen0089CC30, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089A600, Gen0089C880, 8 )
BFME_OFFSET_TAIL_THUNK_GET( Rva0089A640, Rva0089CC10Object, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089A650, Gen0089CC30, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089A7A0, Gen0089C880, 8 )
BFME_OFFSET_TAIL_THUNK_GET( Rva0089A7E0, Rva0089CC10Object, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089A7F0, Gen0089CC30, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089A940, Gen0089C880, 8 )
BFME_OFFSET_TAIL_THUNK_GET( Rva0089A980, Rva0089CC10Object, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089A990, Gen0089CC30, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089AAE0, Gen0089C880, 8 )
BFME_OFFSET_TAIL_THUNK_GET( Rva0089AB20, Rva0089CC10Object, 8 )
BFME_OFFSET_TAIL_THUNK( Rva0089AB30, Gen0089CC30, 8 )
BFME_OFFSET_TAIL_THUNK( Rva008AC6B0, Gen008BDE20, 36 )
BFME_OFFSET_TAIL_THUNK( Rva008CBD10, Gen0089C880, 8 )
BFME_OFFSET_TAIL_THUNK_GET( Rva008CBD50, Rva0089CC10Object, 8 )
BFME_OFFSET_TAIL_THUNK( Rva008CBD60, Gen0089CC30, 8 )
class Rva0090C610
{
public:
	void invoke(unsigned int stage);
};

void Rva0090C610::invoke(unsigned int stage)
{
	reinterpret_cast<TextureFilterClass *>(reinterpret_cast<char *>(this) + 28)->Apply(stage);
}
BFME_OFFSET_TAIL_THUNK( Rva00943970, Gen009435A0, 4 )
BFME_OFFSET_TAIL_THUNK( Rva0094F960, Gen00960050, 224 )
BFME_OFFSET_TAIL_THUNK( Rva0094F970, Gen0095FEF0, 224 )
BFME_OFFSET_TAIL_THUNK( Rva00955880, Gen00975020, 232 )
BFME_OFFSET_TAIL_THUNK( Rva009ED2F0, Gen00887940, 8 )
