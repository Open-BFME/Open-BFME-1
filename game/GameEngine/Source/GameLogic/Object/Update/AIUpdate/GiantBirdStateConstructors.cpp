// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../../../Libraries/Source/string/StringBase.h"

#include "ascii_string.h"

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BE050Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BBA50@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@GiantBirdNormalFlightState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase( void *machine, AsciiString name );

	virtual ~Rva000A19E0StateBase();
	BFME_TABLE_BASE
};

class GiantBirdNormalFlightState : public Rva000A19E0StateBase
{
public:
	GiantBirdNormalFlightState( void *machine, bool initiallyActive );

private:
	char m_gap04[ 0x20 ];
	bool m_initiallyActive;
public:
	virtual ~GiantBirdNormalFlightState();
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
	virtual ~AIGiantBirdAttackState();
	virtual void aIGiantBirdAttackStateSlot01();
	virtual void aIGiantBirdAttackStateSlot02();
	virtual void aIGiantBirdAttackStateSlot03();
	virtual void aIGiantBirdAttackStateSlot04();
	virtual void aIGiantBirdAttackStateSlot05();
	virtual void aIGiantBirdAttackStateSlot06();
	virtual void aIGiantBirdAttackStateSlot07();
	virtual void aIGiantBirdAttackStateSlot08();
	virtual void aIGiantBirdAttackStateSlot09();
	virtual void aIGiantBirdAttackStateSlot10();
	virtual void aIGiantBirdAttackStateSlot11();
	virtual void aIGiantBirdAttackStateSlot12();
	virtual void aIGiantBirdAttackStateSlot13();
	virtual void aIGiantBirdAttackStateSlot14();
	virtual void aIGiantBirdAttackStateSlot15();
	virtual void aIGiantBirdAttackStateSlot16();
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
	virtual ~AIGiantBirdFollowThruState();
	virtual void aIGiantBirdFollowThruStateSlot01();
	virtual void aIGiantBirdFollowThruStateSlot02();
	virtual void aIGiantBirdFollowThruStateSlot03();
	virtual void aIGiantBirdFollowThruStateSlot04();
	virtual void aIGiantBirdFollowThruStateSlot05();
	virtual void aIGiantBirdFollowThruStateSlot06();
	virtual void aIGiantBirdFollowThruStateSlot07();
	virtual void aIGiantBirdFollowThruStateSlot08();
	virtual void aIGiantBirdFollowThruStateSlot09();
	virtual void aIGiantBirdFollowThruStateSlot10();
	virtual void aIGiantBirdFollowThruStateSlot11();
	virtual void aIGiantBirdFollowThruStateSlot12();
	virtual void aIGiantBirdFollowThruStateSlot13();
	virtual void aIGiantBirdFollowThruStateSlot14();
	virtual void aIGiantBirdFollowThruStateSlot15();
	virtual void aIGiantBirdFollowThruStateSlot16();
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
	virtual ~GiantBirdFollowWaypointPathState();
	virtual void stateSlot01();
	virtual void stateSlot02();
	virtual void stateSlot03();
	virtual void stateSlot04();
	virtual void stateSlot05();
	virtual void stateSlot06();
	virtual void stateSlot07();
	virtual void stateSlot08();
	virtual void stateSlot09();
	virtual void stateSlot10();
	virtual void stateSlot11();
	virtual void stateSlot12();
	virtual void stateSlot13();
	virtual void stateSlot14();
	virtual void stateSlot15();
	virtual void stateSlot16();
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
	virtual ~AIGiantBirdSwoopState();
	virtual void aIGiantBirdSwoopStateSlot01();
	virtual void aIGiantBirdSwoopStateSlot02();
	virtual void aIGiantBirdSwoopStateSlot03();
	virtual void aIGiantBirdSwoopStateSlot04();
	virtual void aIGiantBirdSwoopStateSlot05();
	virtual void aIGiantBirdSwoopStateSlot06();
	virtual void aIGiantBirdSwoopStateSlot07();
	virtual void aIGiantBirdSwoopStateSlot08();
	virtual void aIGiantBirdSwoopStateSlot09();
	virtual void aIGiantBirdSwoopStateSlot10();
	virtual void aIGiantBirdSwoopStateSlot11();
	virtual void aIGiantBirdSwoopStateSlot12();
	virtual void aIGiantBirdSwoopStateSlot13();
	virtual void aIGiantBirdSwoopStateSlot14();
	virtual void aIGiantBirdSwoopStateSlot15();
	virtual void aIGiantBirdSwoopStateSlot16();
};

AIGiantBirdSwoopState::AIGiantBirdSwoopState( void *machine, int targetID, bool enabled )
	: Rva000A19E0StateBase( machine, AsciiString( "AIGiantBirdSwoopState" ) )
{
	m_targetID = targetID;
	m_enabled = enabled;
	m_counter = 0;
	m_scale = 1.0f;
}
