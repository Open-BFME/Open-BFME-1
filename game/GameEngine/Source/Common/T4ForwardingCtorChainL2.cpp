// Level two of the constructor chain in 0x005E97B0..0x005EA1F0.  Level one is
// game/GameEngine/Source/Common/T4ForwardingCtorChainL1.cpp; the leaves are in
// T4VtableSetCtors.cpp.  Each level is its own translation unit because MSVC
// 7.1 inlines a callee defined alongside its caller and retail keeps a `call`
// at every step.
//
// Retail, all six rows (62 bytes, or 62 with the wider second base):
//
//     push esi / push edi / mov edi,[esp+0xc] / push edi / mov esi,ecx
//     call <LEVEL-ONE CTOR>                      ; first base, at offset 0
//     test edi,edi / je L / lea eax,[edi+N] / jmp M / L: xor eax,eax
//     M: lea edi,[esi+N] / push eax / mov ecx,edi
//     call <SECOND BASE CTOR>                    ; second base, at offset N
//     mov [edi],  <V_N>                          ; N is 8 or 0xC
//     mov [esi],  <V_0>
//     mov [esi+4],<V_4>
//     mov eax,esi / pop esi / ret 4
//
// WHAT THE BYTES SHOW.  Two constructor calls with the receiver at +0 and at
// +N, and the SAME incoming dword handed to both -- unadjusted to the first,
// adjusted by N through MSVC's null-checked derived-to-base pointer form to the
// second.  That form (`test/je/lea/jmp/xor`) is the one WideSlotSetup.cpp
// measured: it appears for a NAMED base-pointer conversion and not for a plain
// inherited-member access, and it is why the argument is cast here rather than
// declared as a pointer -- the cast is what the bytes show, a declared pointer
// type would be a claim about the caller.
//
// N IS THE SIZE OF THE FIRST BASE and the first base is the level-one class the
// `call` names, so the two agree without being fitted: the three rows whose
// first base is a bare two-vptr level-one class adjust by 8, and the two whose
// first base is 0x005E9F00 -- two vptrs plus the one byte it copies at +8 --
// adjust by 0xC.
//
// THE THREE CONSTANT STORES ARE THE DERIVED CLASS'S OWN VFTABLE STAMPS, one per
// vptr the object owns: +N for the second base, then 0 and 4 for the two the
// first base brought.  Retail emits the +N one first because `edi` already
// holds `this+N` from the call it just made; the other two need `esi`.  No
// base's own store survives, and none should: both bases are `call`s, so their
// stores are inside their own bodies, not here.
//
// TWO OF THE SECOND BASES ARE ALREADY NAMED IN THE LEDGER -- Gen_005e9a20 and
// SimpleVecClass<Vector3> -- and the other four are pinned by address under
// address-derived names.  Every one of the four is a copy constructor by its
// own bytes: it stamps a vftable and then copies a fixed run of dwords out of
// the object the argument points at, which is what fixes both the parameter
// and the subobject's width (0x005E9800 and 0x005E9C70 copy one dword,
// 0x005EA0D0 copies thirteen, 0x005EA240 two dwords and a byte).
//
// IDENTITY IS NOT RECOVERED for anything named Rva* or T4B*; those names come
// from addresses.  The vftable dwords are DIR32 operands copied from retail and
// assert nothing beyond the fact that all six derived classes differ.

// --------------------------------------------- level-one bases, declared only

#include "../../Include/Common/bfme_table_slot.h"

#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005E7EA0Deleting, "??1Rva005E7ED0@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7EA0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E7E90@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?b_005e60b0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E60C0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005FDB60Caller@@QAEXPAVRva005FDB60Target@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7F70Deleting, "??1Rva005E7FA0@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7F70Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E7F60@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E76A0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E76B0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FF940@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E8040Deleting, "??1Rva005E8070@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E8040Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E8030@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E61E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E61F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FE8E0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7A70Deleting, "??1Rva005E7AA0@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7A70Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E7A60@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E79C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e79d0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_006007A0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e5560@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E5550@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?rva005E4C90@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e4ca0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FD140@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e8120@@UAEPAXI@Z")() throw(...);

#define Rva005E97B0_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9890, "?destroy@?$Rva005E7EA0Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void m1() = 0; \
	virtual void m2() = 0; \
	virtual void s0() = 0; \
	BFME_TABLE_SLOT( t0, Rva005E9800, "?handle@Rva005E7E90@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, Rva005E9800, "?b_005e60b0@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, Rva005E9800, "?name@Rva005E60C0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, Rva005E9800, "?invoke@Rva005FDB60Caller@@QAEXPAVRva005FDB60Target@@@Z" )

#define Rva005E99D0_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9AE0, "?destroy@?$Rva005E7F70Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void m1() = 0; \
	virtual void m2() = 0; \
	virtual void s0() = 0; \
	BFME_TABLE_SLOT( t0, Gen_005e9a20, "?handle@Rva005E7F60@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, Gen_005e9a20, "?Rva005E76A0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, Gen_005e9a20, "?name@Rva005E76B0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, Gen_005e9a20, "?bfmeSeed@Gen_005FF940@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Rva005E9C20_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9D00, "?destroy@?$Rva005E8040Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void m1() = 0; \
	virtual void m2() = 0; \
	virtual void s0() = 0; \
	BFME_TABLE_SLOT( t0, Rva005E9C70, "?handle@Rva005E8030@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, Rva005E9C70, "?Rva005E61E0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, Rva005E9C70, "?name@Rva005E61F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, Rva005E9C70, "?bfmeSeed@Gen_005FE8E0@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Rva005EA080_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9AE0, "?destroy@?$Rva005E7A70Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void m1() = 0; \
	virtual void m2() = 0; \
	virtual void s0() = 0; \
	BFME_TABLE_SLOT( t0, Rva005EA0D0, "?handle@Rva005E7A60@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, Rva005EA0D0, "?Rva005E79C0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, Rva005EA0D0, "?m@Gen_005e79d0@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, Rva005EA0D0, "?bfmeSeed@Gen_006007A0@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Rva005EA1F0_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9F40, "??_GGen_dtor_005e5560@@UAEPAXI@Z" ) \
	virtual void m1() = 0; \
	virtual void m2() = 0; \
	virtual void s0() = 0; \
	BFME_TABLE_SLOT( t0, T4B005EA240, "?handle@Rva005E5550@@WM@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, T4B005EA240, "?rva005E4C90@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, T4B005EA240, "?m@Gen_005e4ca0@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, T4B005EA240, "?bfmeSeed@Gen_005FD140@@QAEXPAVBfmeSeedTarget@@@Z" )

#define T4_SECOND_BASE( VT )                                                  \
	class T4A2_##VT { public: BFME_TABLE_BASE virtual void s0() = 0; };

#define T4_TWO_VPTR_LEAF( NAME, VT )                                          \
	class T4P0_##NAME { public: BFME_TABLE_BASE virtual void m0() = 0; virtual void m1() = 0; virtual void m2() = 0; };                         \
	class NAME : public T4P0_##NAME, public T4A2_##VT                         \
	{                                                                         \
	public:                                                                   \
		NAME( unsigned int a );                                               \
	};

T4_SECOND_BASE( 0110F9E4 )
T4_SECOND_BASE( 0110F9E8 )
T4_SECOND_BASE( 0110FA14 )
T4_SECOND_BASE( 0107375C )

T4_TWO_VPTR_LEAF( Rva005E9890, 0110F9E4 )
T4_TWO_VPTR_LEAF( Rva005E9AE0, 0110F9E8 )
T4_TWO_VPTR_LEAF( Rva005E9D00, 0110FA14 )
T4_TWO_VPTR_LEAF( Rva005E9F40, 0107375C )

#define T4_CHAIN_FORWARD_DECL( ROW, BASE )                                    \
	class Rva##ROW : public BASE                                              \
	{                                                                         \
	public:                                                                   \
		Rva##ROW( unsigned int a );                                           \
	};

T4_CHAIN_FORWARD_DECL( 005E9860, Rva005E9890 )
T4_CHAIN_FORWARD_DECL( 005E9AB0, Rva005E9AE0 )
T4_CHAIN_FORWARD_DECL( 005E9CD0, Rva005E9D00 )

class T4Flag005E9F00
{
public:
	T4Flag005E9F00( const T4Flag005E9F00 *source );
	unsigned char m_flag;
};

class Rva005E9F00 : public Rva005E9F40, public T4Flag005E9F00
{
public:
	Rva005E9F00( unsigned int a );
};

// ------------------------------------------------ second bases, declared only

// One dword after the vptr; copy constructor at 0x005E9800 / 0x005E9C70.
#define T4_SECOND_BASE_1DWORD( ADDR )                                         \
	class T4B##ADDR                                                           \
	{                                                                         \
	public:                                                                   \
		T4B##ADDR( const T4B##ADDR &other );                                  \
		BFME_TABLE_BASE \
		virtual void t0() = 0; \
		virtual void t1() = 0; \
		virtual void t2() = 0; \
		virtual void t3() = 0;                                                    \
		void *m_field04;                                                      \
	};

// Matched under its address name.
class Rva005E9800
{
public:
	Rva005E9800( const Rva005E9800 &other );
	BFME_TABLE_BASE
	virtual void t0() = 0;
	virtual void t1() = 0;
	virtual void t2() = 0;
	virtual void t3() = 0;
	void *m_field04;
};
// Matched under its address name.
class Rva005E9C70
{
public:
	Rva005E9C70( const Rva005E9C70 &other );
	BFME_TABLE_BASE
	virtual void t0() = 0;
	virtual void t1() = 0;
	virtual void t2() = 0;
	virtual void t3() = 0;
	void *m_field04;
};

// Thirteen dwords after the vptr; copy constructor at 0x005EA0D0.
class Rva005EA0D0
{
public:
	Rva005EA0D0( const Rva005EA0D0 &other );
	BFME_TABLE_BASE
	virtual void t0() = 0;
	virtual void t1() = 0;
	virtual void t2() = 0;
	virtual void t3() = 0;
	void *m_field[ 13 ];
};

// Two dwords and a byte after the vptr; copy constructor at 0x005EA240.
class T4B005EA240
{
public:
	T4B005EA240( const T4B005EA240 &other );
	BFME_TABLE_BASE
	virtual void t0() = 0;
	virtual void t1() = 0;
	virtual void t2() = 0;
	virtual void t3() = 0;
	void *m_field04;
	void *m_field08;
	unsigned char m_field0C;
};

// Already in the ledger: the copy constructor at 0x005E9A20, whose class
// game/GameEngine/Source/GameClient/Gen_005e9a20.cpp sizes at 0x20.
class Gen_005e9a20
{
public:
	Gen_005e9a20( const Gen_005e9a20 &other );
	BFME_TABLE_BASE
	virtual void t0() = 0;
	virtual void t1() = 0;
	virtual void t2() = 0;
	virtual void t3() = 0;
	int m_field[ 7 ];
};

// Already in the ledger: the copy constructor at 0x005E9E90, from
// game/Libraries/Source/WWVegas/WW3D2/segline.cpp.  Declared here rather than
// included because the header's own copy constructor is implicit and would be
// inlined; retail's `call` proves this one is not.
class Vector3;

template < class T > class SimpleVecClass
{
public:
	SimpleVecClass( const SimpleVecClass< T > &other );
	virtual ~SimpleVecClass();
	virtual bool Resize( int newsize );
	virtual bool Uninitialised_Grow( int newsize );
protected:
	T *Vector;
	int VectorMax;
};

// ------------------------------------------------------------------ the rows

#define T4_TWO_BASE_FORWARD( ROW, BASE0, BASE2 )                              \
	class Rva##ROW : public BASE0, public BASE2                               \
	{                                                                         \
	public:                                                                   \
		Rva##ROW##_SLOTS                                                  \
		Rva##ROW( unsigned int a );                                           \
	};                                                                        \
	Rva##ROW::Rva##ROW( unsigned int a )                                      \
		: BASE0( a ),                                                         \
		  BASE2( *(const BASE2 *)(const Rva##ROW *)a )                        \
	{                                                                         \
	}

T4_TWO_BASE_FORWARD( 005E97B0, Rva005E9860, Rva005E9800 )
T4_TWO_BASE_FORWARD( 005E99D0, Rva005E9AB0, Gen_005e9a20 )
T4_TWO_BASE_FORWARD( 005E9C20, Rva005E9CD0, Rva005E9C70 )
T4_TWO_BASE_FORWARD( 005EA080, Rva005E9AB0, Rva005EA0D0 )
T4_TWO_BASE_FORWARD( 005EA1F0, Rva005E9F00, T4B005EA240 )

class Rva005E9E40 : public Rva005E9F00, public SimpleVecClass< Vector3 >
{
public:
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9F40, "??_GGen_dtor_005e8120@@UAEPAXI@Z" )
	virtual void m1() = 0;
	virtual void m2() = 0;
	virtual void s0() = 0;
	Rva005E9E40( unsigned int a );
};

Rva005E9E40::Rva005E9E40( unsigned int a )
	: Rva005E9F00( a ),
	  SimpleVecClass< Vector3 >(
		  *(const SimpleVecClass< Vector3 > *)(const Rva005E9E40 *)a )
{
}
