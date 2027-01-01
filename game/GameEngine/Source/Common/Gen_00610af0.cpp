// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME: retail 0x00610AF0, 167B. STLport-style copy over a 16-byte
// intrusive-list node. Address-derived identity; no W3DAnimationInfo name
// is inferred from a pre-existing pin.

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	unsigned char m_unreconstructed00[ 0x98 ];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;
};
}

// A TrackingPtr and the number that goes with it.
struct GenNode_00610af0 : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
	unsigned int m_extra;
};

GenNode_00610af0 *gen_copy_00610af0(GenNode_00610af0 *first, GenNode_00610af0 *last, GenNode_00610af0 *result)
{
	for (int n = last - first; n > 0; --n)
	{
		*result = *first;
		++first;
		++result;
	}
	return result;
}
