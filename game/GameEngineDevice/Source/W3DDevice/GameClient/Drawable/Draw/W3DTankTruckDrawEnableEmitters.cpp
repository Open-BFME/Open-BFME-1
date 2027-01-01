// cl: /O2 /Ob2 /GR- /EHsc- /MD /DNDEBUG /DWIN32 /D_WINDOWS
// Open-BFME BFME-layout reconstruction of W3DTankTruckDraw::enableEmitters.

class ParticleSystem
{
public:
	void start();
	void stop();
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
	operator bool() const { return m_obj != 0; }

	ParticleSystem *operator->() const
	{
		if( !m_obj )
			return Make00001B18();
		return (ParticleSystem *)m_obj;
	}

};

class W3DTankTruckDraw
{
private:
	unsigned char m_unreconstructed_000[ 0x27c ];
	unsigned char m_effectsInitialized;
	unsigned char m_unreconstructed_27d[ 3 ];
	BfmeTankTruckParticlePtr m_dustEffect;
	BfmeTankTruckParticlePtr m_dirtEffect;
	BfmeTankTruckParticlePtr m_powerslideEffect;

protected:
	void createEmitters();
	void enableEmitters( bool enable );
};

// ?enableEmitters@W3DTankTruckDraw@@IAEX_N@Z 0x007800A0
void W3DTankTruckDraw::enableEmitters( bool enable )
{
	createEmitters();
	m_effectsInitialized = true;
	if( m_dustEffect )
	{
		if( enable )
			m_dustEffect->start();
		else
			m_dustEffect->stop();
	}
	if( m_dirtEffect )
	{
		if( enable )
			m_dirtEffect->start();
		else
			m_dirtEffect->stop();
	}
	if( m_powerslideEffect && !enable )
		m_powerslideEffect->stop();
}
