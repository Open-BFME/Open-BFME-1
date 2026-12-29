// Six __thiscall constructors that open with the vftable-plus-zeroed-dword
// head and then copy whole aggregates in behind it.
//
// Read VptrZeroPrefixCtors.cpp's header for the head itself; these are the
// same constructor with sub-objects instead of scalars.  The copies are the
// shape FunctorBindWrapperCtors.cpp landed at sixteen bytes -- an inlined
// __thiscall copy constructor whose `this` is materialised with
// `lea ecx,[eax+<offset>]` and whose dwords then move in declaration order --
// scaled to twenty-four bytes, and, in the two-argument shapes, done twice:
//
//     ...copy N bytes to +0x08... / mov edx,[esp+0xC] / ...copy N bytes to
//     +0x08+N... / pop esi / ret 8
//
// The second argument is read at [esp+0xC] rather than [esp+8] because `push
// esi` has already moved the stack; in the caller's frame the two arguments are
// adjacent dwords, so both are references and neither aggregate is passed by
// value.  The destination offsets confirm the layout: the second sub-object
// begins exactly where the first ends (+0x14 after twelve bytes at +0x08,
// +0x20 after twenty-four), so the head's two dwords and the aggregates account
// for the whole object with no padding.
//
// The aggregates are modelled as plain dword blocks because that is all the
// bytes show -- the copy is memberwise and untyped, and nothing here reveals
// what the dwords mean.  Each body is named for its own address; no class name
// has been recovered.

struct VptrZeroBlock12
{
	unsigned int m_dword_00;
	unsigned int m_dword_04;
	unsigned int m_dword_08;
};

struct VptrZeroBlock24
{
	unsigned int m_dword_00;
	unsigned int m_dword_04;
	unsigned int m_dword_08;
	unsigned int m_dword_0C;
	unsigned int m_dword_10;
	unsigned int m_dword_14;
};

// The six vftables these constructors install are retail's three-slot
// PartitionFilter tables: a deleting destructor, the class's own Allow, and in
// slot 2 the base AllowPlayer through ILT 0x0003B9E4.  The head is therefore
// PartitionFilter with its next pointer cleared; the units that build these
// filters spell the tables the same way.
class Object;
class PartitionFilter
{
public:
	PartitionFilter() : m_next( 0 ) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow( const Object &object ) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *m_next;
};

// Filters whose own Allow is matched under the class's real name: slot 1 of
// their retail tables is that body, so the constructor views inherit it.
class __declspec(novtable) PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	virtual bool Allow( const Object &object ) const;
};
class __declspec(novtable) PartitionFilterRejectByKindOf : public PartitionFilter
{
public:
	// Matched in PartitionFilterRejectByKindOfDestructor.cpp; declared so no second copy is emitted.
	virtual ~PartitionFilterRejectByKindOf();
	virtual bool Allow( const Object &object ) const;
};
class __declspec(novtable) PartitionFilterRejectByObjectStatus : public PartitionFilter
{
public:
	virtual bool Allow( const Object &object ) const;
};

// twenty-four bytes to +0x08, ret 4
#define BFME_VPTR_ZERO_BLOCK24_CTOR( NAME )                                   \
	class NAME : public PartitionFilter                                       \
	{                                                                         \
	public:                                                                   \
		NAME( const VptrZeroBlock24 &block );                                 \
		virtual bool Allow( const Object &object ) const;                     \
                                                                              \
		VptrZeroBlock24 m_block;                                              \
	};                                                                        \
	inline __declspec(noinline) NAME::NAME( const VptrZeroBlock24 &block ) : m_block( block ) {}

// twelve bytes to +0x08 and twelve more to +0x14, ret 8
#define BFME_VPTR_ZERO_BLOCK12_PAIR_CTOR( NAME )                              \
	class NAME : public PartitionFilterRejectByObjectStatus                 \
	{                                                                         \
	public:                                                                   \
		NAME( const VptrZeroBlock12 &first, const VptrZeroBlock12 &second );  \
                                                                              \
		VptrZeroBlock12 m_first;                                              \
		VptrZeroBlock12 m_second;                                             \
	};                                                                        \
	NAME::NAME( const VptrZeroBlock12 &first, const VptrZeroBlock12 &second )  \
		: m_first( first ), m_second( second ) {}

// The same body as a pick-any COMDAT, for a class whose user compiles its own copy.
#define BFME_VPTR_ZERO_BLOCK12_PAIR_CTOR_PICK_ANY( NAME )                              \
	class NAME : public PartitionFilter                                       \
	{                                                                         \
	public:                                                                   \
		NAME( const VptrZeroBlock12 &first, const VptrZeroBlock12 &second );  \
		virtual bool Allow( const Object &object ) const;                     \
                                                                              \
		VptrZeroBlock12 m_first;                                              \
		VptrZeroBlock12 m_second;                                             \
	};                                                                        \
	inline __declspec(noinline) NAME::NAME( const VptrZeroBlock12 &first, const VptrZeroBlock12 &second )  \
		: m_first( first ), m_second( second ) {}

// twenty-four bytes to +0x08 and twenty-four more to +0x20, ret 8
#define BFME_VPTR_ZERO_BLOCK24_PAIR_CTOR( NAME, BASE )                        \
	class NAME : public BASE                                                  \
	{                                                                         \
	public:                                                                   \
		NAME( const VptrZeroBlock24 &first, const VptrZeroBlock24 &second );  \
                                                                              \
		VptrZeroBlock24 m_first;                                              \
		VptrZeroBlock24 m_second;                                             \
	};                                                                        \
	inline __declspec(noinline) NAME::NAME( const VptrZeroBlock24 &first, const VptrZeroBlock24 &second )  \
		: m_first( first ), m_second( second ) {}

BFME_VPTR_ZERO_BLOCK24_CTOR( Rva00251980VptrZeroBlockObject )
BFME_VPTR_ZERO_BLOCK24_CTOR( Rva00410750VptrZeroBlockObject )

BFME_VPTR_ZERO_BLOCK12_PAIR_CTOR( Rva00149EA0VptrZeroBlockObject )
BFME_VPTR_ZERO_BLOCK12_PAIR_CTOR_PICK_ANY( Rva001FC280VptrZeroBlockObject )
// ?forceRva001FC280VptrZeroBlockObject@@YAXABUVptrZeroBlock12@@@Z absent-from-retail
void forceRva001FC280VptrZeroBlockObject( const VptrZeroBlock12 &block ) { Rva001FC280VptrZeroBlockObject value( block, block ); }

BFME_VPTR_ZERO_BLOCK24_PAIR_CTOR( Rva000C3DD0VptrZeroBlockObject, PartitionFilterAcceptByKindOf )
BFME_VPTR_ZERO_BLOCK24_PAIR_CTOR( Rva00160BE0VptrZeroBlockObject, PartitionFilterRejectByKindOf )

// Other units compile pick-any copies of 0x00251980, 0x000C3DD0 and 0x00160BE0.
// No other unit compiles 0x00410750 under this name.
// ?forceVptrZeroBlock24Objects@@YAXABUVptrZeroBlock24@@@Z absent-from-retail
void forceVptrZeroBlock24Objects( const VptrZeroBlock24 &block )
{
	Rva00251980VptrZeroBlockObject single( block );
	Rva00410750VptrZeroBlockObject drawable( block );
	Rva000C3DD0VptrZeroBlockObject accept( block, block );
	Rva00160BE0VptrZeroBlockObject reject( block, block );
}

// Slot 1 of the retail tables 0x010B243C, 0x010F11B4 and 0x010A40B4 holds these
// ILTs; see the pins.
#pragma comment(linker, "/alternatename:?Allow@Rva00251980VptrZeroBlockObject@@UBE_NABVObject@@@Z=?j_00016f7c@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva00410750VptrZeroBlockObject@@UBE_NABVObject@@@Z=?isNotAnyKindOf@Rva001DCD30@@QBEHABVThing@@@Z")
#pragma comment(linker, "/alternatename:?Allow@Rva001FC280VptrZeroBlockObject@@UBE_NABVObject@@@Z=?j_0000cdfb@@YAXXZ")
