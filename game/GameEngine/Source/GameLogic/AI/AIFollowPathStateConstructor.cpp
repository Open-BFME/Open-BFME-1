// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../Libraries/Source/string/StringBase.h"

#include "ascii_string.h"

class StateMachine;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GAIFollowPathState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017FD00Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C120@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?run@FollowPathEntry00178EA0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIFollowWaypointPathExactState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIFollowPathState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?computePath@Rva00178E30State@@QAE_NXZ" )() throw( ... );

class AIInternalMoveToState
{
public:
	AIInternalMoveToState( void *machine, AsciiString name );

	virtual void stateBaseAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void aIInternalMoveToStateSlot01() = 0;
	virtual void aIInternalMoveToStateSlot02() = 0;
	virtual void aIInternalMoveToStateSlot03() = 0;
	virtual void aIInternalMoveToStateSlot04() = 0;
	virtual void aIInternalMoveToStateSlot05() = 0;
	virtual void aIInternalMoveToStateSlot06() = 0;
	virtual void aIInternalMoveToStateSlot07() = 0;
	virtual void aIInternalMoveToStateSlot08() = 0;
	virtual void aIInternalMoveToStateSlot09() = 0;
	virtual void aIInternalMoveToStateSlot10() = 0;
	virtual void aIInternalMoveToStateSlot11() = 0;
	virtual void aIInternalMoveToStateSlot12() = 0;
	virtual void aIInternalMoveToStateSlot13() = 0;
	virtual void aIInternalMoveToStateSlot14() = 0;
	virtual void aIInternalMoveToStateSlot15() = 0;
	virtual void aIInternalMoveToStateSlot16() = 0;
	virtual void aIInternalMoveToStateSlot17() = 0;
};

class AIFollowPathState : public AIInternalMoveToState
{
public:
	AIFollowPathState( StateMachine *machine, AsciiString name );

private:
	// Names and initial values agree with AIStateMachine.h and the BFME layout witness.
	char m_baseFields[ 0x4C ];
	int m_index;
	unsigned char m_adjustFinal;
	unsigned char m_adjustFinalOverride;
	char m_field56And57[ 2 ];
	int m_retryCount;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, AIInternalMoveToState, "??_GAIFollowPathState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot01, AIInternalMoveToState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot02, AIInternalMoveToState, "?name@Rva0017FD00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot03, AIInternalMoveToState, "?bfmeSeed@Gen_0016C120@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot04, AIInternalMoveToState, "?run@FollowPathEntry00178EA0@@QAEHXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot05, AIInternalMoveToState, "?onExit@AIFollowWaypointPathExactState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot06, AIInternalMoveToState, "?update@AIFollowPathState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot07, AIInternalMoveToState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot08, AIInternalMoveToState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot09, AIInternalMoveToState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot10, AIInternalMoveToState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot11, AIInternalMoveToState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot12, AIInternalMoveToState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot13, AIInternalMoveToState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot14, AIInternalMoveToState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot15, AIInternalMoveToState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot16, AIInternalMoveToState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot17, AIInternalMoveToState, "?computePath@Rva00178E30State@@QAE_NXZ" )
};

AIFollowPathState::AIFollowPathState( StateMachine *machine, AsciiString name )
	: AIInternalMoveToState( machine, name ),
	  m_index( 0x0 ),
	  m_adjustFinal( 0x1 ),
	  m_adjustFinalOverride( 0x0 ),
	  m_retryCount( 0xA )
{
}
