// Level three -- the top -- of the constructor chain in
// 0x005E97B0..0x005EA1F0.  Levels one and two are
// game/GameEngine/Source/Common/T4ForwardingCtorChainL1.cpp and
// T4ForwardingCtorChainL2.cpp; the leaves are in T4VtableSetCtors.cpp.  Each
// level is its own translation unit because MSVC 7.1 inlines a callee defined
// alongside its caller and retail keeps a `call`.
//
// Retail, all five rows (39 bytes):
//
//     mov eax,[esp+4] / push esi / push eax / mov esi,ecx
//     call <LEVEL-TWO CTOR>
//     mov [esi],  <V0>
//     mov [esi+4],<V4>
//     mov [esi+N],<VN>          ; N = 8 or 0xC
//     mov eax,esi / pop esi / ret 4
//
// WHAT THE BYTES SHOW.  One dword argument, re-pushed unchanged and never read,
// `mov eax,esi` before `ret 4`: a constructor that forwards its parameter to a
// single base and does nothing else.  Three constant stores, each written once,
// in ascending offset order -- the derived class stamping its own vftables
// after base construction.  No base store survives, so there is exactly one
// base, and the three vptrs are that base's own: the level-two class this row
// calls owns exactly three, at 0, 4 and N.  N AGREES ROW BY ROW with the offset
// its level-two callee adjusted by -- 8 for the three whose second base sits at
// 8, 0xC for the two whose second base sits at 0xC -- which is what makes the
// pairing a reading of the chain rather than a fit.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address; the
// vftable dwords are DIR32 operands copied from retail and say only that the
// five derived classes differ from each other and from their bases.

// ------------------------------- the chain below this level, declared only ---

#include "../../Include/Common/bfme_table_slot.h"

#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005E7F00Deleting, "??1Rva005E7F30@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7F00Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005E9970@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?create@V3HostRva005E76E0@@QAEPAVRva005E76E0Object@@PAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E76C0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E76A0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E76B0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FF940@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7FD0Deleting, "??1Rva005E8000@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7FD0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005E9BC0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?create@V3HostRva005E82A0@@QAEPAVRva005E82A0Object@@PAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6200@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E61E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E61F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FE8E0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e80a0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005E9DE0@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?createModule@Rva005E6350Template@@QAEPAXPAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
BFME_DELETING_BODY( Rva005E7A00Deleting, "??1Rva005E7A30@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7A00Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005EA020@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?create@V3HostRva005E7AD0@@QAEPAVRva005E7AD0Object@@PAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E79E0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E79C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e79d0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_006007A0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e54b0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@Rva005EA190@@QBEPAV1@XZ")() throw(...);
extern "C" void __identifier("?createModule@Rva005E5590Template@@QAEPAXPAX@Z")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E4CB0@@WM@AEXXZ")() throw(...);
extern "C" void __identifier("?rva005E4C90@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e4ca0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FD140@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);

#define Rva005E99A0_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9AE0, "?destroy@?$Rva005E7F00Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( m1, T4P0_Rva005E9AE0, "?clone@Rva005E9970@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( m2, T4P0_Rva005E9AE0, "?create@V3HostRva005E76E0@@QAEPAVRva005E76E0Object@@PAX@Z" ) \
	BFME_TABLE_SLOT( s0, T4A2_0110F9E8, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( t0, Gen_005e9a20, "?handle@Rva005E76C0@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, Gen_005e9a20, "?Rva005E76A0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, Gen_005e9a20, "?name@Rva005E76B0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, Gen_005e9a20, "?bfmeSeed@Gen_005FF940@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Rva005E9BF0_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9D00, "?destroy@?$Rva005E7FD0Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( m1, T4P0_Rva005E9D00, "?clone@Rva005E9BC0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( m2, T4P0_Rva005E9D00, "?create@V3HostRva005E82A0@@QAEPAVRva005E82A0Object@@PAX@Z" ) \
	BFME_TABLE_SLOT( s0, T4A2_0110FA14, "?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( t0, T4B005E9C70, "?handle@Rva005E6200@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, T4B005E9C70, "?Rva005E61E0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, T4B005E9C70, "?name@Rva005E61F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, T4B005E9C70, "?bfmeSeed@Gen_005FE8E0@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Rva005E9E10_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9F40, "??_GGen_dtor_005e80a0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( m1, T4P0_Rva005E9F40, "?clone@Rva005E9DE0@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( m2, T4P0_Rva005E9F40, "?createModule@Rva005E6350Template@@QAEPAXPAX@Z" ) \
	BFME_TABLE_SLOT( s0, T4A2_0107375C, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" )

#define Rva005EA050_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9AE0, "?destroy@?$Rva005E7A00Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( m1, T4P0_Rva005E9AE0, "?clone@Rva005EA020@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( m2, T4P0_Rva005E9AE0, "?create@V3HostRva005E7AD0@@QAEPAVRva005E7AD0Object@@PAX@Z" ) \
	BFME_TABLE_SLOT( s0, T4A2_0110F9E8, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( t0, T4B005EA0D0, "?handle@Rva005E79E0@@W7AEXXZ" ) \
	BFME_TABLE_SLOT( t1, T4B005EA0D0, "?Rva005E79C0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( t2, T4B005EA0D0, "?m@Gen_005e79d0@@QAEIXZ" ) \
	BFME_TABLE_SLOT( t3, T4B005EA0D0, "?bfmeSeed@Gen_006007A0@@QAEXPAVBfmeSeedTarget@@@Z" )

#define Rva005EA1C0_SLOTS \
	BFME_TABLE_SLOT( m0, T4P0_Rva005E9F40, "??_GGen_dtor_005e54b0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( m1, T4P0_Rva005E9F40, "?clone@Rva005EA190@@QBEPAV1@XZ" ) \
	BFME_TABLE_SLOT( m2, T4P0_Rva005E9F40, "?createModule@Rva005E5590Template@@QAEPAXPAX@Z" ) \
	BFME_TABLE_SLOT( s0, T4A2_0107375C, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( t0, T4B005EA240, "?handle@Rva005E4CB0@@WM@AEXXZ" ) \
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

T4_SECOND_BASE( 0110F9E8 )
T4_SECOND_BASE( 0110FA14 )
T4_SECOND_BASE( 0107375C )

T4_TWO_VPTR_LEAF( Rva005E9AE0, 0110F9E8 )
T4_TWO_VPTR_LEAF( Rva005E9D00, 0110FA14 )
T4_TWO_VPTR_LEAF( Rva005E9F40, 0107375C )

#define T4_CHAIN_FORWARD_DECL( ROW, BASE )                                    \
	class Rva##ROW : public BASE                                              \
	{                                                                         \
	public:                                                                   \
		Rva##ROW( unsigned int a );                                           \
	};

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

T4_SECOND_BASE_1DWORD( 005E9C70 )

class T4B005EA0D0
{
public:
	T4B005EA0D0( const T4B005EA0D0 &other );
	BFME_TABLE_BASE
	virtual void t0() = 0;
	virtual void t1() = 0;
	virtual void t2() = 0;
	virtual void t3() = 0;
	void *m_field[ 13 ];
};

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

#define T4_TWO_BASE_FORWARD_DECL( ROW, BASE0, BASE2 )                         \
	class Rva##ROW : public BASE0, public BASE2                               \
	{                                                                         \
	public:                                                                   \
		Rva##ROW( unsigned int a );                                           \
	};

T4_TWO_BASE_FORWARD_DECL( 005E99D0, Rva005E9AB0, Gen_005e9a20 )
T4_TWO_BASE_FORWARD_DECL( 005E9C20, Rva005E9CD0, T4B005E9C70 )
T4_TWO_BASE_FORWARD_DECL( 005EA080, Rva005E9AB0, T4B005EA0D0 )
T4_TWO_BASE_FORWARD_DECL( 005EA1F0, Rva005E9F00, T4B005EA240 )
T4_TWO_BASE_FORWARD_DECL( 005E9E40, Rva005E9F00, SimpleVecClass< Vector3 > )

// ------------------------------------------------------------------ the rows

#define T4_CHAIN_FORWARD( ROW, BASE )                                         \
	class Rva##ROW : public BASE                                              \
	{                                                                         \
	public:                                                                   \
		Rva##ROW##_SLOTS                                                  \
		Rva##ROW( unsigned int a );                                           \
	};                                                                        \
	Rva##ROW::Rva##ROW( unsigned int a ) : BASE( a )                          \
	{                                                                         \
	}

T4_CHAIN_FORWARD( 005E99A0, Rva005E99D0 )
T4_CHAIN_FORWARD( 005E9BF0, Rva005E9C20 )
T4_CHAIN_FORWARD( 005E9E10, Rva005E9E40 )
T4_CHAIN_FORWARD( 005EA050, Rva005EA080 )
T4_CHAIN_FORWARD( 005EA1C0, Rva005EA1F0 )
