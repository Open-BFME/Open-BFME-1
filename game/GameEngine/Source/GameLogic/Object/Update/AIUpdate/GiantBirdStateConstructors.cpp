// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../../../Libraries/Source/WWVegas/WWLib/string_base.h"

#include "ascii_string.h"

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GAIGiantBirdFollowThruState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002bec50@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BEC60@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@BfmeGiantBirdFollowThruState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIGiantBirdFollowThruState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIGiantBirdFollowThruState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002BECC0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GGiantBirdNormalFlightState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BE050Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BBA50@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@GiantBirdNormalFlightState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "??_GAIGiantBirdSwoopState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BE290Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BE2A0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIGiantBirdSwoopState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIGiantBirdSwoopState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@GiantBirdSwoopState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "??_GAIGiantBirdAttackState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BE450Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BE460@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@GiantBirdAttackState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIGiantBirdAttackState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIGiantBirdAttackState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "??_GGiantBirdFollowWaypointPathState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BEFF0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BF000@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@GiantBirdFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@GiantBirdFollowWaypointPathState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@GiantBirdFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase( void *machine, AsciiString name );

	virtual void stateBaseAnchor() = 0;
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

class GiantBirdNormalFlightState : public Rva000A19E0StateBase
{
public:
	GiantBirdNormalFlightState( void *machine, bool initiallyActive );

private:
	char m_gap04[ 0x20 ];
	bool m_initiallyActive;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, Rva000A19E0StateBase, "??_GGiantBirdNormalFlightState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?name@Rva002BE050Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?bfmeSeed@Gen_002BBA50@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?onExit@GiantBirdNormalFlightState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?update@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

GiantBirdNormalFlightState::GiantBirdNormalFlightState( void *machine, bool initiallyActive )
	: Rva000A19E0StateBase( machine, AsciiString( "GiantBirdNormalFlightState" ) )
{
	m_initiallyActive = initiallyActive;
}

class AIGiantBirdAttackState : public Rva000A19E0StateBase
{
public:
	AIGiantBirdAttackState( void *machine, int mode );

private:
	char m_gap04[ 0x20 ];
	int m_mode;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, Rva000A19E0StateBase, "??_GAIGiantBirdAttackState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?name@Rva002BE450Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?bfmeSeed@Gen_002BE460@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@GiantBirdAttackState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?onExit@AIGiantBirdAttackState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?update@AIGiantBirdAttackState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

AIGiantBirdAttackState::AIGiantBirdAttackState( void *machine, int mode )
	: Rva000A19E0StateBase( machine, AsciiString( "AIGiantBirdAttackState" ) )
{
	m_mode = mode;
}

class AIGiantBirdFollowThruState : public Rva000A19E0StateBase
{
public:
	AIGiantBirdFollowThruState( void *machine, bool enabled );

private:
	char m_gap04[ 0x20 ];
	bool m_enabled;
	char m_gap25[ 3 ];
	int m_counter;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, Rva000A19E0StateBase, "??_GAIGiantBirdFollowThruState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?m@Gen_002bec50@@QAEIXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?bfmeSeed@Gen_002BEC60@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@BfmeGiantBirdFollowThruState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?onExit@AIGiantBirdFollowThruState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?update@AIGiantBirdFollowThruState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?Rva002BECC0@@YA_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

AIGiantBirdFollowThruState::AIGiantBirdFollowThruState( void *machine, bool enabled )
	: Rva000A19E0StateBase( machine, AsciiString( "AIGiantBirdFollowThruState" ) )
{
	m_enabled = enabled;
	m_counter = 0;
}

class GiantBirdFollowWaypointPathState : public Rva000A19E0StateBase
{
public:
	GiantBirdFollowWaypointPathState( void *machine, bool enabled );

private:
	char m_gap04[ 0x20 ];
	int m_counter;
	bool m_enabled;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, Rva000A19E0StateBase, "??_GGiantBirdFollowWaypointPathState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?name@Rva002BEFF0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?bfmeSeed@Gen_002BF000@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@GiantBirdFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?onExit@GiantBirdFollowWaypointPathState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?update@GiantBirdFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

GiantBirdFollowWaypointPathState::GiantBirdFollowWaypointPathState( void *machine, bool enabled )
	: Rva000A19E0StateBase( machine, AsciiString( "GiantBirdFollowWaypointPathState" ) )
{
	m_enabled = enabled;
	m_counter = 0;
}

class AIGiantBirdSwoopState : public Rva000A19E0StateBase
{
public:
	AIGiantBirdSwoopState( void *machine, int targetID, bool enabled );

private:
	char m_gap04[ 0x20 ];
	int m_targetID;
	char m_gap28[ 0x0C ];
	bool m_enabled;
	char m_gap35[ 3 ];
	int m_counter;
	float m_scale;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, Rva000A19E0StateBase, "??_GAIGiantBirdSwoopState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?name@Rva002BE290Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?bfmeSeed@Gen_002BE2A0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@AIGiantBirdSwoopState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?onExit@AIGiantBirdSwoopState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?update@GiantBirdSwoopState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

AIGiantBirdSwoopState::AIGiantBirdSwoopState( void *machine, int targetID, bool enabled )
	: Rva000A19E0StateBase( machine, AsciiString( "AIGiantBirdSwoopState" ) )
{
	m_targetID = targetID;
	m_enabled = enabled;
	m_counter = 0;
	m_scale = 1.0f;
}
