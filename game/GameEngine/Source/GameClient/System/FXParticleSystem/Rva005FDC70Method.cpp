// The slot-1 ILT entries at 0x0111282C and 0x01112BAC target retail RVA
// 0x005FDC70.  Constructors at 0x005E8150 and 0x005FE010 install those
// tables, which identifies this method as the tracked particle update.
// The split coordinate sums preserve retail's x87 evaluation order.
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath

#include "../../../../../Libraries/Source/math/MathCoord3D.h"

class BfmeHandleERU;

class BfmeHandleERUOwner
{
public:
	char m_pad[0x98];
	BfmeHandleERU *m_head;
	BfmeHandleERU *m_tail;
};

#include "../../../../../Libraries/Source/templates/templates_trackingptr.h"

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

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class BfmeHandleERU : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
};

class Rva005FDC70Particle
{
public:
	char m_prefix[0x4];
	Coord3D m_at04;
	Coord3D m_at10;
	Coord3D m_pos;
	char m_pad28[0x24];
	BfmeHandleERU m_handle;
};

class Rva005C34D0Owner
{
public:
	float Rva005C34D0() const;
};

class Rva005C34F0
{
public:
	int dispatch() const;
};

class ParticleSystemZA;
ParticleSystemZA *bfmeNullSystemZA();

class Rva005FDC70Owner
{
public:
	void method();

	char m_pad0[4];
	Rva005FDC70Particle *m_particle;
	char m_pad8[8];
	float m_scale;
};

void Rva005FDC70Owner::method()
{
	BfmeHandleERU handle(m_particle->m_handle);
	Rva005FDC70Particle *particle = m_particle;

	Rva005C34D0Owner *source =
		(Rva005C34D0Owner *)((BfmeHandleERUOwner *)handle.m_obj);
	if (source == 0)
		source = (Rva005C34D0Owner *)bfmeNullSystemZA();
	particle->m_at04.z = source->Rva005C34D0();
	Coord3D &position = particle->m_at10;
	const Coord3DBase &delta = particle->m_at04;
	position.x = *(volatile float *)&position.x + delta.x;
	position.y += delta.y;
	position.z = *(volatile float *)&position.z + delta.z;
	particle->m_at10.x *= m_scale;
	particle->m_at10.y *= m_scale;
	particle->m_at10.z *= m_scale;

	Rva005C34F0 *dispatch =
		(Rva005C34F0 *)((BfmeHandleERUOwner *)handle.m_obj);
	if (dispatch == 0)
		dispatch = (Rva005C34F0 *)bfmeNullSystemZA();
	float *vector = (float *)dispatch->dispatch();
	if (vector != 0)
	{
		float vectorX = *(volatile float *)vector;
		float x = vectorX + particle->m_pos.x;
		particle->m_pos.x = x + particle->m_at10.x;
		float y = vector[1] + particle->m_pos.y;
		particle->m_pos.y = y + particle->m_at10.y;
		float z = vector[2] + particle->m_at10.z;
		particle->m_pos.z = z + particle->m_pos.z;
	}

	particle->m_at04.x = 0;
	particle->m_at04.y = 0;
	particle->m_at04.z = 0;
}
