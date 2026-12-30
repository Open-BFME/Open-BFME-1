// cl: /EHsc
//
// Seven 94-byte destructors of a polymorphic class over a polymorphic base:
//
//     mov [esi],<DERIVED VFTABLE>              (compiler-emitted, not source)
//     EH state 1
//     push 0 / push 0 / call <NOTIFY>          (__thiscall, two arguments)
//     mov [esi+0x18],0
//     EH state 0 / lea ecx,[esi+8] / call <SUBOBJECT DTOR>
//     mov [esi],<BASE VFTABLE>                 (the base destructor, inlined)
//
// WHAT THE BYTES SHOW.  Two stores of .rdata addresses to offset 0 of the same
// object.  Both targets are vftables -- 0x00D36058 and 0x00D35D68 each hold six
// dwords that are .text addresses once the image base is taken off, and they
// agree in the first three slots and differ in the last three, which is what a
// derived table looks like next to its base's.  (Reading those dwords as if
// they were already RVAs makes them land in .rdata and disassemble as string
// fragments; that near-miss is what nearly turned this family into a
// "string-table pointer" model.)
//
// THE FIRST STORE IS COMPILER-EMITTED AND THAT IS WHAT FIXES THE SHAPE.  It
// sits BEFORE the EH-state store and before the two argument pushes.  Spelling
// it as a source assignment (`m_names = <table>;`) puts it AFTER them in every
// statement order tried -- three orderings, all wrong at the same offset --
// because the scheduler hoists the pushes past an ordinary store but codegen
// pins a vptr store to the top of the destructor.  So offset 0 is a vptr, the
// class is polymorphic, and its base is too.
//
// THE CLASS IS FLAT.  Inserting an intermediate class -- derived : middle :
// base, with the body in either one -- changes the unwind state numbering from
// retail's 1 then 0 to 0 then 1, and if the middle class's destructor is user
// written the outer destructor degenerates to `store vptr; jmp`.  Retail's 1
// then 0 is two cleanup actions counted down from the body: the subobject at
// +8, then the base.  The base's destructor is INLINE AND NON-TRIVIAL -- it
// compiles to nothing but its own vptr store, which is the last instruction
// before the epilogue; declaring it without a body emits a call instead, and
// omitting it entirely loses the store.
//
// NOTHING VARIES BETWEEN THE SEVEN except the EH handler stub address, a DIR32
// operand copied from retail.  Same vftables, same callees, same offsets.
// WHAT THAT COSTS, STATED PLAINLY: seven distinct function symbols are needed,
// so seven classes are declared, and all seven of their vftable symbols resolve
// to the ONE retail address 0x00D36058.  That is only possible if the seven
// tables were byte-identical and the linker folded them.  The bytes cannot
// distinguish that from some arrangement in which the seven share a table
// outright; what they DO rule out is the derived-reuses-base's-table reading,
// because that is the intermediate-class shape the state numbering refutes.
// Declaring one class instead would be worse -- it could not name seven rows.
//
// IDENTITY IS NOT RECOVERED.  Every name is address-derived.  `notify` and the
// subobject destructor are each called at one address by all seven, so each is
// pinned once and `notify` is placed in the shared base rather than duplicated
// seven times.  The six virtuals are placeholders sized to the retail tables;
// the three overrides exist only so each class owns a table at all.

#include "../../Include/Common/bfme_table_slot.h"
// Bodies in the retail tables, read slot by slot.  Slots 3 and 4 of the base table
// at 0x01135D68 hold __purecall (0x0088C500).
extern "C" void __identifier( "?bfmeBump@Gen_008991B0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?release@Rva00899560Value@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00891810Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891830False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891840Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891850Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00891860Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891870False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Init@CComModule@@QAEJPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva008918A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GMemoryPoolObject@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008918B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva008918C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00899480True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva00899490FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?getBit8@Rva008993E0Owner@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setBit8@Rva008993E0Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva008994A0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?process@Rva00899460Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )() throw( ... );
extern "C" void __identifier( "?contains@Rva008994D0@@QAE_NPAI@Z" )() throw( ... );

class Q4Sub00C9CC70
{
public:
	~Q4Sub00C9CC70();
};

class Q4Base00D35D68
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( v0, Q4Base00D35D68, "?bfmeBump@Gen_008991B0@@QAEXXZ" )
	BFME_TABLE_SLOT( v1, Q4Base00D35D68, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( v2, Q4Base00D35D68, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void v3() = 0;
	virtual void v4() = 0;
	BFME_TABLE_SLOT( v5, Q4Base00D35D68, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( v6, Q4Base00D35D68, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( v7, Q4Base00D35D68, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( v8, Q4Base00D35D68, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( v9, Q4Base00D35D68, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( v10, Q4Base00D35D68, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( v11, Q4Base00D35D68, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( v12, Q4Base00D35D68, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( v13, Q4Base00D35D68, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( v14, Q4Base00D35D68, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( v15, Q4Base00D35D68, "?Rva008918C0Noop@@YAXXZ" )
	void notify( int a, int b );
	~Q4Base00D35D68() { }
};

// The body of BFME_TABLE_SLOT for a virtual declared in the class above it.
#define Q4_SLOT_BODY( NAME, METHOD, SYMBOL ) \
	inline void NAME::METHOD() \
	{ \
		struct __single_inheritance Body {}; \
		union { void (*symbol)(); void (Body::*member)(); } call; \
		call.symbol = &__identifier( SYMBOL ); \
		(reinterpret_cast<Body *>(tableSelf())->*call.member)(); \
	}

// The derived table is 0x01136058, nineteen slots.
#define Q4_TABLE_DTOR( NAME ) \
	class NAME : public Q4Base00D35D68 \
	{ \
	public: \
		virtual void v3(); \
		virtual void v4(); \
		virtual void v5(); \
		BFME_TABLE_SLOT( v6, Q4Base00D35D68, "?field@Rva00899490FieldAddress@@QAEPAHXZ" ) \
		BFME_TABLE_SLOT( v7, Q4Base00D35D68, "?getBit8@Rva008993E0Owner@@QAEHXZ" ) \
		BFME_TABLE_SLOT( v8, Q4Base00D35D68, "?setBit8@Rva008993E0Owner@@QAEXH@Z" ) \
		BFME_TABLE_SLOT( v9, Q4Base00D35D68, "?value@Rva008994A0True@@QBE_NXZ" ) \
		BFME_TABLE_SLOT( v10, Q4Base00D35D68, "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" ) \
		BFME_TABLE_SLOT( v13, Q4Base00D35D68, "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" ) \
		BFME_TABLE_SLOT( v15, Q4Base00D35D68, "?process@Rva00899460Object@@QAEXXZ" ) \
		virtual void v16( int a, int b ) { notify( a, b ); } \
		BFME_TABLE_SLOT( v17, Q4Base00D35D68, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" ) \
		BFME_TABLE_SLOT( v18, Q4Base00D35D68, "?contains@Rva008994D0@@QAE_NPAI@Z" ) \
		~NAME(); \
 \
		char m_gap0[ 8 - 4 ]; \
		Q4Sub00C9CC70 m_sub; \
		char m_gap1[ 0x18 - 9 ]; \
		int m_flag; \
	}; \
	Q4_SLOT_BODY( NAME, v3, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" ) \
	Q4_SLOT_BODY( NAME, v4, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" ) \
	Q4_SLOT_BODY( NAME, v5, "?value@Rva00899480True@@QBE_NXZ" ) \
	NAME::~NAME() \
	{ \
		notify( 0, 0 ); \
		m_flag = 0; \
	}

Q4_TABLE_DTOR( Rva0089A010 )
Q4_TABLE_DTOR( Rva0089A4E0 )
Q4_TABLE_DTOR( Rva008A5500 )
Q4_TABLE_DTOR( Rva008B58E0 )
Q4_TABLE_DTOR( Rva008CBA20 )
Q4_TABLE_DTOR( Rva008CBAD0 )
Q4_TABLE_DTOR( Rva008D5F70 )

class __declspec( novtable ) Q4NotifyItem
{
	public:
	virtual void retain();
	virtual void release();
};

extern "C" void (*__identifier("?g_bfmeFreeDWF@@3P6AXPAX@ZA"))( void * );

struct Q4NotifyState
{
	char m_gap[ 0x18 ];
	Q4NotifyItem **m_items;
	unsigned char m_count;
};

void Q4Base00D35D68::notify( int a, int b )
{
	Q4NotifyState *state = (Q4NotifyState *)this;
	unsigned int index;
	for ( index = 0; index < ( (*(unsigned int *)&state->m_count) & 0xff ); ++index )
	{
		state->m_items[ index ]->release();
	}

	__identifier("?g_bfmeFreeDWF@@3P6AXPAX@ZA")( state->m_items );
	state->m_count = (unsigned char)b;
	state->m_items = (Q4NotifyItem **)a;

	for ( index = 0; index < ( (*(unsigned int *)&state->m_count) & 0xff ); ++index )
	{
		state->m_items[ index ]->retain();
	}
}
