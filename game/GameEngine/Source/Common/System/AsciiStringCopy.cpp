// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

class AsciiString;

// The retail thunk goes to the same function for EA's TrackingPtr, at 0x006FA270.
#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

typedef TrackingPtr<FXParticleSystem::ParticleSystem> ParticleSystemPtr;

namespace _STL
{
struct random_access_iterator_tag {};

template <class In, class Out, class Distance>
Out __copy(In, In, Out, const random_access_iterator_tag &, Distance *);

template <>
ParticleSystemPtr *__copy(ParticleSystemPtr *, ParticleSystemPtr *, ParticleSystemPtr *,
    const random_access_iterator_tag &, int *);

template <class In, class Out, class Distance>
Out __copy(In first, In last, Out result, const random_access_iterator_tag &tag, Distance *n)
{
    return (Out)__copy((ParticleSystemPtr *)first, (ParticleSystemPtr *)last,
        (ParticleSystemPtr *)result, tag, (int *)n);
}

template AsciiString *__copy<AsciiString *, AsciiString *, int>(AsciiString *, AsciiString *, AsciiString *, const random_access_iterator_tag &, int *);
}
