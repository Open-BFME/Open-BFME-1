// cl: /O2 /Ob2 /GR- /EHsc- /MD /DNDEBUG /DWIN32 /D_WINDOWS
// BFME-layout reconstruction of W3DTankTruckDraw::setHidden at 0x00781390.
// The inherited hide step and the emitter fields are established by the
// retail W3DTankTruckDraw header/source and the matched enableEmitters body.

class ParticleSystem
{
public:
	void stop(void);
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

#include "../../../../../../Libraries/Source/templates/templates_trackingptr.h"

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

class BfmeTankTruckParticlePtr : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	operator bool(void) const { return m_obj != 0; }

	ParticleSystem *operator->(void) const
	{
		if (!m_obj)
			return Make00001B18();
		return (ParticleSystem *)m_obj;
	}

};

// The base setHidden at 0x00762640 is ledgered as W3DModelDraw::setHidden.
class W3DModelDraw
{
public:
	void setHidden(unsigned char hidden);
};

class BfmeA1035
{
public:
	virtual void unusedVirtual(void);
	void bfmeStep1035(char hidden) { ((W3DModelDraw *)this)->setHidden((unsigned char)hidden); }
};

class W3DTankTruckDraw : public BfmeA1035
{
private:
	unsigned char m_unreconstructed_004[0x278];
	unsigned char m_effectsInitialized;
	unsigned char m_unreconstructed_27d[3];
	BfmeTankTruckParticlePtr m_dustEffect;
	BfmeTankTruckParticlePtr m_dirtEffect;
	BfmeTankTruckParticlePtr m_powerslideEffect;

public:
	virtual void setHidden(bool hidden);

protected:
	void createEmitters(void);
};

void W3DTankTruckDraw::setHidden(bool hidden)
{
	BfmeA1035::bfmeStep1035(hidden);
	if (!hidden)
		return;

	createEmitters();
	m_effectsInitialized = 1;
	if (m_dustEffect)
		m_dustEffect->stop();
	if (m_dirtEffect)
		m_dirtEffect->stop();
	if (m_powerslideEffect)
		m_powerslideEffect->stop();
}
