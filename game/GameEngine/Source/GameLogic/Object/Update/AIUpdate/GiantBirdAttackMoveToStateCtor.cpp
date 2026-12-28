// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// GiantBirdAttackMoveToState constructor.  The retail constructor directly
// invokes the State base with the normal-flight name, installs the derived
// vtable, and creates the AIAttackMoveMachine sub-machine.

#include "../../../../../../Libraries/Source/WWVegas/WWLib/string_base.h"

#include "ascii_string.h"

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BF7C0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BBAE0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@GiantBirdAttackMoveToState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoTBB@BfmeThingTBB@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?update@GiantBirdAttackMoveToState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@GiantBirdAttackMoveToState@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase( void *machine, AsciiString name );

	virtual ~Rva000A19E0StateBase();

protected:
	char m_baseGap04[ 0x18 ];
	void *m_machine;
	char m_baseTail20[ 4 ];
public:
	BFME_TABLE_BASE
	virtual void rva000A19E0StateBaseSlot01() = 0;
	virtual void rva000A19E0StateBaseSlot02() = 0;
	virtual void rva000A19E0StateBaseSlot03() = 0;
	virtual void rva000A19E0StateBaseSlot04() = 0;
	virtual void rva000A19E0StateBaseSlot05() = 0;
	virtual void rva000A19E0StateBaseSlot06() = 0;
	virtual void rva000A19E0StateBaseSlot07() = 0;
	virtual void rva000A19E0StateBaseSlot08() = 0;
	virtual void rva000A19E0StateBaseSlot09() = 0;
	virtual void rva000A19E0StateBaseSlot10() = 0;
	virtual void rva000A19E0StateBaseSlot11() = 0;
	virtual void rva000A19E0StateBaseSlot12() = 0;
	virtual void rva000A19E0StateBaseSlot13() = 0;
	virtual void rva000A19E0StateBaseSlot14() = 0;
	virtual void rva000A19E0StateBaseSlot15() = 0;
	virtual void rva000A19E0StateBaseSlot16() = 0;
};

class AIAttackSwoopThenIdleStateMachine
{
public:
	AIAttackSwoopThenIdleStateMachine( void *owner, AsciiString name );
protected:
	virtual ~AIAttackSwoopThenIdleStateMachine();
public:
	virtual void unused04();
	virtual void unused08();
	virtual void unused0c();
	virtual void unused10();
	virtual void unused14();
	virtual void unused18();
	virtual void initDefaultState();

private:
	char m_unreconstructed04[ 0x40 ];
};

class Rva002BF6D0StateMachine
{
private:
	char m_gap00[ 0x10 ];

public:
	void *m_owner;

	void *getOwner() { return m_owner; }
};



// The direct base is GiantBirdNormalFlightState (constructor 0x002BE000), whose
// constructor inlines here: it hands the State base its own name.  The unwind
// funclet 0x00C13860 destroys that base through its pinned destructor ILT
// 0x00022CE6.  novtable suppresses emitting a colliding local
// ??_7GiantBirdNormalFlightState@@6B@ copy; the derived constructor installs
// GiantBirdAttackMoveToState's own vtable.
class __declspec(novtable) GiantBirdNormalFlightState : public Rva000A19E0StateBase
{
public:
	__forceinline GiantBirdNormalFlightState( void *machine )
		: Rva000A19E0StateBase( machine, AsciiString( "GiantBirdNormalFlightState" ) )
	{
	}

	virtual ~GiantBirdNormalFlightState();
};

class GiantBirdAttackMoveToState : public GiantBirdNormalFlightState
{
public:
	GiantBirdAttackMoveToState( void *machine );

	// Declared, not defined here: retail has no such copy in the constructor's
	// own body, and the one the compiler emitted collided with
	// GiantBirdAttackMoveToStateDeletingDestructor.cpp (LNK2005).  The complete
	// destructor belongs to that translation unit.
	virtual ~GiantBirdAttackMoveToState();

private:
	volatile unsigned char m_byte24;
	char m_gap25[ 3 ];
	volatile int m_goalHandle;
	AIAttackSwoopThenIdleStateMachine *m_attackMachine;
	volatile int m_retryCount;
public:
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?name@Rva002BF7C0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?bfmeSeed@Gen_002BBAE0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@GiantBirdAttackMoveToState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?bfmeGoTBB@BfmeThingTBB@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?update@GiantBirdAttackMoveToState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@GiantBirdAttackMoveToState@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

GiantBirdAttackMoveToState::GiantBirdAttackMoveToState( void *machine )
	: GiantBirdNormalFlightState( machine ),
	m_byte24( 0 ),
	m_retryCount( 5 )
{
	// The derived vtable is installed by the polymorphic constructor.
	m_attackMachine = new AIAttackSwoopThenIdleStateMachine(
		((Rva002BF6D0StateMachine *)m_machine)->getOwner(),
		AsciiString( "AIAttackMoveMachine" ) );
	m_attackMachine->initDefaultState();
	m_goalHandle = 0;
}
