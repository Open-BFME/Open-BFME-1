class Object;
#include "../command_source_type.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AI.h
class AIGroup
{
    void groupAttackObjectPrivate(bool, Object *, int, CommandSourceType);
};

// The matched body at 0x00155DA0, by its ledger name.
extern "C" void __cdecl __identifier("?attack00155DA0@AIGroupGroupAttackObjectPrivateShim@@QAEX_NPAVObject@@HW4CommandSourceType@@@Z")();

class AIGroupGroupAttackObjectPrivateShim
{
public:
    void attack(bool forced, Object *target, int maxShots, CommandSourceType source);
};

void AIGroup::groupAttackObjectPrivate(bool forced, Object *target, int maxShots, CommandSourceType source)
{
    union {
        void (__cdecl *asFunction)(void);
        void (AIGroupGroupAttackObjectPrivateShim::*asMember)(bool, Object *, int, CommandSourceType);
    } targetCall;
    targetCall.asFunction = &__identifier("?attack00155DA0@AIGroupGroupAttackObjectPrivateShim@@QAEX_NPAVObject@@HW4CommandSourceType@@@Z");
    (((AIGroupGroupAttackObjectPrivateShim *)this)->*targetCall.asMember)(
        forced, target, maxShots, source);
}
