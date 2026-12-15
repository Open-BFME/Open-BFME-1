// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
#include "StringInline.h"

#include "../../../Include/Common/ScalarTypes.h"



class StateMachine;

void j_0004a22d();
void j_00026c60();
void j_00009412();
void j_00011630();
void j_00048a95();
void j_0001c6b6();
void j_0004abd3();
void j_0003c808();
void j_00028b87();
void j_00023416();
void j_00015d9d();
void j_000273bd();
void j_0002cb42();
void j_00021a7b();
void j_000351b1();
void j_00007405();
void j_00016b3a();
void j_0000cdb5();

// Retail .rdata 0x0109A4C0, 72 bytes: AIAttackApproachTargetState's 18-slot
// vftable, every slot an ILT thunk (slot 4 onEnter, 5 onExit, 17 computePath).
// @ai-generated
extern const UnsignedInt g_0109A4C0[] =
{
	(UnsignedInt)&::j_0004a22d,
	(UnsignedInt)&::j_00026c60,
	(UnsignedInt)&::j_00009412,
	(UnsignedInt)&::j_00011630,
	(UnsignedInt)&::j_00048a95,
	(UnsignedInt)&::j_0001c6b6,
	(UnsignedInt)&::j_0004abd3,
	(UnsignedInt)&::j_0003c808,
	(UnsignedInt)&::j_00028b87,
	(UnsignedInt)&::j_00023416,
	(UnsignedInt)&::j_00015d9d,
	(UnsignedInt)&::j_000273bd,
	(UnsignedInt)&::j_0002cb42,
	(UnsignedInt)&::j_00021a7b,
	(UnsignedInt)&::j_000351b1,
	(UnsignedInt)&::j_00007405,
	(UnsignedInt)&::j_00016b3a,
	(UnsignedInt)&::j_0000cdb5,
};

class State
{
public:
	State( StateMachine *, AsciiString );
	virtual ~State();

private:
	UnsignedByte m_head[0x20];
};

class AIInternalMoveToState : public State
{
public:
	AIInternalMoveToState( StateMachine *, AsciiString );
	virtual ~AIInternalMoveToState();

private:
	UnsignedByte m_body[0x2c];
};

class AIAttackApproachTargetState : public AIInternalMoveToState
{
public:
	AIAttackApproachTargetState(
		StateMachine *, Bool follow, Bool attackingObject, Bool forceAttacking );

private:
	volatile UnsignedInt m_unreconstructed0050[8];
	volatile Bool m_unreconstructed0070[6];
};

AIAttackApproachTargetState::AIAttackApproachTargetState(
	StateMachine *machine, Bool follow, Bool attackingObject, Bool forceAttacking )
	: AIInternalMoveToState(machine, AsciiString("AIAttackApproachTargetState"))
{
	*(volatile UnsignedInt *)this = (UnsignedInt)g_0109A4C0;
	m_unreconstructed0050[0] = 0;
	m_unreconstructed0050[1] = 0;
	m_unreconstructed0050[2] = 0;
	m_unreconstructed0050[3] = 0;
	m_unreconstructed0050[4] = 0;
	m_unreconstructed0050[5] = 0;
	m_unreconstructed0070[0] = follow;
	Bool force = *(volatile Bool *)&forceAttacking;
	m_unreconstructed0050[6] = 0;
	m_unreconstructed0050[7] = 0;
	m_unreconstructed0070[2] = 0;
	m_unreconstructed0070[5] = 0;
	m_unreconstructed0070[1] = attackingObject;
	m_unreconstructed0070[3] = 1;
	m_unreconstructed0070[4] = force;
}
