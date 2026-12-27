// cl: /DNDEBUG /MD
// AIAttackMeleeHordeWaitPathState::onEnter at retail 0x00175C00 (EA's name; the
// ILT slot confirms it): enter the state using the machine goal and current frame.

#include "../../../Include/Common/Enums/StateReturnType.h"






// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
    char m_unknown[0x3c];

public:
    int m_frame;
};

extern GameLogic *TheGameLogic;

struct Rva00175C00AIUpdate
{
    char m_unknown[0x33a];
    unsigned char m_playerIdle;
};

struct Rva00175C00Object
{
    char m_unknown[0x98];
    unsigned char m_statusFlag;
    char m_gap99[0x204 - 0x99];
    Rva00175C00AIUpdate *m_ai;
};

struct Rva00175C00StateMachine
{
    char m_unknown[0x10];
    Rva00175C00Object *m_owner;
};

class AIAttackMeleeHordeWaitPathState
{
    char m_unknown[0x18];
    Rva00175C00StateMachine *m_machine;
    char m_gap20[4];
    int m_goalFrame;
    int m_unknown28;

public:
    virtual StateReturnType onEnter();
};

void j_0000432c();
extern "C" void __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ")() throw(...);

typedef unsigned char (__fastcall *Rva00175C00IsGoalDestroyed)(Rva00175C00StateMachine *);
typedef void *(__fastcall *Rva00175C00GetGoalObject)(Rva00175C00StateMachine *);

StateReturnType AIAttackMeleeHordeWaitPathState::onEnter()
{
    m_unknown28 = 0;

    if (((Rva00175C00IsGoalDestroyed)j_0000432c)(m_machine))
        return STATE_SUCCESS;
    if (!((Rva00175C00GetGoalObject)__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"))(m_machine))
        return STATE_SUCCESS;

    m_goalFrame = TheGameLogic->m_frame;
    if ((m_machine->m_owner->m_statusFlag & 8) ||
        m_machine->m_owner->m_ai->m_playerIdle)
        m_goalFrame += 7;

    return STATE_CONTINUE;
}
