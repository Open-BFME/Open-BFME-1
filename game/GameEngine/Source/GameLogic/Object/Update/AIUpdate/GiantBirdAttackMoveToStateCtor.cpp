// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// GiantBirdAttackMoveToState constructor.  The retail constructor directly
// invokes the State base with the normal-flight name, installs the derived
// vtable, and creates the AIAttackMoveMachine sub-machine.

#include "../../../../../../Libraries/Source/WWVegas/WWLib/string_base.h"

#include "ascii_string.h"

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase( void *machine, AsciiString name );

	virtual ~Rva000A19E0StateBase();

protected:
	char m_baseGap04[ 0x18 ];
	void *m_machine;
	char m_baseTail20[ 4 ];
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
// 0x00022CE6.
extern "C" const void *__identifier("??_7GiantBirdNormalFlightState@@6B@")[];

class __declspec(novtable) GiantBirdNormalFlightStateView : public Rva000A19E0StateBase
{
public:
	__forceinline GiantBirdNormalFlightStateView( void *machine )
		: Rva000A19E0StateBase( machine, AsciiString( "GiantBirdNormalFlightState" ) )
	{
		*(const void ***)this = __identifier("??_7GiantBirdNormalFlightState@@6B@");
	}

	virtual ~GiantBirdNormalFlightStateView();
};

class GiantBirdAttackMoveToState : public GiantBirdNormalFlightStateView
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
};

GiantBirdAttackMoveToState::GiantBirdAttackMoveToState( void *machine )
	: GiantBirdNormalFlightStateView( machine ),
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
