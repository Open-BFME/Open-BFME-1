// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor keeps a copy of this body that the game target's bulk TU also
// holds: `RandomAlphaKeyframe` is `{ GameClientRandomVariable var; float frame; }`,
// sixteen bytes, and the assignment is one flat block move. The header's
// `GameClientRandomVariable::operator=` is out of line, so the block copy is
// what the retail body does.
#include "fx_particle_system.h"

namespace FXParticleSystem
{

RandomAlphaKeyframe &RandomAlphaKeyframe::operator=(const RandomAlphaKeyframe &that)
{
    struct KeyBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
        unsigned int value3;
    };

    *(KeyBlock *)this = *(const KeyBlock *)&that;
    return *this;
}

}
