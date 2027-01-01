// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WWMath /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Common /Igame/GameEngine/Source/GameClient/System/FXParticleSystem
//
// Position callback of the lightning emission module, primary vtable slot 6
// (ILT 0x000285CE in the tables the module constructors install). The bolt is
// a line from start to end, bent sideways by three sine waves. All its points
// are computed when the first one is asked for and kept in a static array.
//
// The statements follow Open BFME 2's twin at 0x0055DDD1. The method name stays
// address-derived: the thunk order does not support the name the draft used.

#include "../../../../../Libraries/Source/math/MathCoord3D.h"
#include "fx_particle_system.h"
#include "matrix3d.h"
#include <string.h>

extern "C" const float __identifier("?g_rva01075350@@3MB");
#define Rva00C75350Zero __identifier("?g_rva01075350@@3MB")
extern float g_bfmeDefaultBU;
extern "C" const float __identifier("?g_rva0107533C@@3MB");
#define g_bfmeK1253 __identifier("?g_rva0107533C@@3MB")

class Rva005FB4D0Host;
class ParticleSystemZA;
ParticleSystemZA *bfmeNullSystemZA();

// Tracking pointer to the particle system that owns a module.
#include "../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class BfmeHandleERU : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	ParticleSystemZA *operator->() const
	{
		return m_obj == 0 ? bfmeNullSystemZA() : (ParticleSystemZA *)((Rva005FB4D0Host *)m_obj);
	}
};

class Rva005FB4D0Owner
{
public:
	BfmeHandleERU makeHandle() throw();

	int m_bfmePad000;
	Rva005FB4D0Host *m_host;
};

inline Coord3D::Coord3D(const Coord3DBase &that)
{
	struct Raw { unsigned int x, y, z; };
	*(Raw *)this = *(const Raw *)&that;
}

// The explicit cast on the last sum keeps retail's order of the stores.
static __forceinline void inverseRotateVector(const Matrix3D &matrix, const Vector3 &in, Vector3 *out)
{
	Vector3 tmp;
	Vector3 *v;
	if (out == &in) {
		tmp = in;
		v = &tmp;
	} else {
		v = (Vector3 *)&in;
	}
	out->X = matrix[0][0] * v->X + (matrix[1][0] * v->Y + matrix[2][0] * v->Z);
	out->Y = matrix[0][1] * v->X + (matrix[1][1] * v->Y + matrix[2][1] * v->Z);
	out->Z = (float)(matrix[0][2] * v->X + matrix[1][2] * v->Y + matrix[2][2] * v->Z);
}

static __forceinline void inverseTransform(const Matrix3D &matrix, const Vector3 &in, Vector3 *out)
{
	Vector3 tmp;
	Vector3 *v;
	if (out == &in) {
		tmp = in;
		v = &tmp;
	} else {
		v = (Vector3 *)&in;
	}
	Vector3 diff(v->X - matrix[0][3], v->Y - matrix[1][3], v->Z - matrix[2][3]);
	inverseRotateVector(matrix, diff, out);
}

inline __declspec(noinline) void Coord3D::normalize()
{
	float len = (float)sqrt(x * x + y * y + z * z);
	if (len != Rva00C75350Zero) {
		float scale = g_bfmeDefaultBU / len;
		x *= scale;
		y *= scale;
		z *= scale;
	}
}

class ParticleSystemZA
{
public:
	unsigned char m_beforeTransform[0xc0];
	Matrix3D m_localTransform;
	unsigned char m_betweenFlags[0x18c - 0xf0];
	float m_anchorX;
	float m_anchorY;
	float m_anchorZ;
	unsigned char m_isLocalIdentity;
};

// The module as this body reads it: the end points and the nine random
// variables of the lightning emission info.
struct Rva005FB530Layout
{
	unsigned char m_prefix[0x24];
	Coord3DBase m_start;
	Coord3DBase m_end;
	GameClientRandomVariable m_random[9];
};
typedef char Rva005FB530LayoutSize[sizeof(Rva005FB530Layout) == 0xa8 ? 1 : -1];

namespace FXParticleSystem
{

class T1A1_005DD290
{
public:
	virtual void unusedVirtual();

protected:
	unsigned int m_storage[4];
};

class ParticleModuleCategorySlice
{
public:
	virtual void unusedVirtual();
};

class ParticleModuleSnapshotSlice
{
public:
	virtual void unusedVirtual();
};

template <int Category>
class DefaultParticleModule
	: public T1A1_005DD290,
	  public ParticleModuleCategorySlice,
	  public ParticleModuleSnapshotSlice
{
};

class LightningEmissionModule
	: public DefaultParticleModule<5>, public LightningEmissionInfo
{
public:
	virtual Coord3D rva005FB530(float, float, int index, int count);
};

typedef char DefaultParticleModuleLayout[
	(sizeof(DefaultParticleModule<5>) == 0x1c) ? 1 : -1];
typedef char LightningEmissionInfoLayout[
	(sizeof(LightningEmissionInfo) == 0x8c) ? 1 : -1];

Coord3D LightningEmissionModule::rva005FB530(float, float, int index, int count)
{
	Coord3D result;
	if (count > 1 && count < 30)
	{
		static Coord3D points[30];
		if (index == 0)
		{
			const Rva005FB530Layout *module = (const Rva005FB530Layout *)this;
			Coord3D start = module->m_start;
			Coord3D end = module->m_end;
			BfmeHandleERU node = ((Rva005FB4D0Owner *)this)->makeHandle();
			if (node->m_isLocalIdentity)
			{
				const Matrix3D &transform = node->m_localTransform;
				Vector3 localStart;
				inverseTransform(transform, transform.Get_Translation(), &localStart);
				start.x = localStart.X;
				start.y = localStart.Y;
				start.z = localStart.Z;

				ParticleSystemZA *system = node.operator->();
				Vector3 localEnd;
				inverseTransform(transform, Vector3(system->m_anchorX, system->m_anchorY, system->m_anchorZ), &localEnd);
				end.x = localEnd.X;
				end.y = localEnd.Y;
				end.z = localEnd.Z;
			}

			Coord3D delta;
			delta.x = end.x - start.x;
			delta.y = end.y - start.y;
			delta.z = end.z - start.z;

			float amplitude1 = module->m_random[0].getValue();
			float frequency1 = module->m_random[1].getValue();
			float phase1 = module->m_random[2].getValue();
			float amplitude2 = module->m_random[3].getValue();
			float frequency2 = module->m_random[4].getValue();
			float phase2 = module->m_random[5].getValue();
			float amplitude3 = module->m_random[6].getValue();
			float frequency3 = module->m_random[7].getValue();
			float phase3 = module->m_random[8].getValue();

			Coord3D along = delta;
			along.normalize();
			Vector3 lateral(Rva00C75350Zero * along.z - along.y,
				along.x - Rva00C75350Zero * along.z,
				Rva00C75350Zero * along.y - Rva00C75350Zero * along.x);

			float step = g_bfmeDefaultBU / (float)(count - 1);
			float fraction = 0.0f;
			Coord3D *point = points;
			for (int i = count; i > 0; --i, ++point)
			{
				// The waves fade out towards both ends of the bolt.
				float envelope = g_bfmeK1253 - WWMath::Fabs(g_bfmeK1253 - fraction);
				float wave1 = WWMath::Sin(fraction * frequency1 + phase1) * envelope * amplitude1;
				float wave2 = WWMath::Sin(fraction * frequency2 + phase2) * envelope * amplitude2;
				float sine3 = WWMath::Sin(fraction * frequency3 + phase3);
				float faded3 = sine3 * envelope;
				float wave3 = faded3 * amplitude3;
				point->x = lateral.X * wave3 + (lateral.X * wave2 + (lateral.X * wave1 + (fraction * delta.x + start.x)));
				point->y = lateral.Y * wave3 + (lateral.Y * wave2 + (lateral.Y * wave1 + (fraction * delta.y + start.y)));
				point->z = lateral.Z * wave3 + (lateral.Z * wave2 + (lateral.Z * wave1 + (fraction * delta.z + start.z)));
				fraction += step;
			}
		}
		result.x = points[index].x;
		result.y = points[index].y;
		result.z = points[index].z;
	}
	return result;
}

}
