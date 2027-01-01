// ?rva0042A270@ParticleSystemFXNugget@@IBEXPBUCoord3D@@PBVMatrix3D@@PBVObject@@2@Z
// cl: /O2 /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath
//
// Retail 0x0042A270 (3002 bytes): ParticleSystemFXNugget::reallyDoFX creates the
// nugget's particle systems, places them at the source, a bone or the ground,
// turns them towards the target and sets their target point, life and delay.
// Zero Hour's body plus the bone, aim, land/water and target options; structure
// from Open-BFME-2 ParticleSystemFXNuggetReallyDoFX.cpp. Member names come from the
// FieldParse table at 0x00CF2F80 (ParticleSystemFXNuggetConstructor.cpp).
//
// The thunk table confirms the name reallyDoFX only when Coord3D is a class. The
// project declares it as a struct, so the function has an address-derived name:
// identity_evidence/0042a270-particle-nugget-name.md.

#include <math.h>
#include "../../Include/Common/ScalarTypes.h"
#include "ascii_string.h"
#include "matrix3d.h"
#include "../../../Libraries/Include/Lib/Coord3D.h"

class Object;
class GameClientRandomVariable
{
public:
	enum DistributionType
	{
		CONSTANT
	};
	Real getValue() const;

private:
	Real m_min;
	Real m_max;
	DistributionType m_type;
};
class FXNugget
{
public:
	virtual ~FXNugget();

private:
	unsigned char m_bfmeBaseData[0xB0];
};
struct AsciiHeader
{
	int refs;
	unsigned short length, capacity;
};
static __forceinline bool isEmptyName(const AsciiString &s)
{
	const AsciiHeader *d = *(AsciiHeader *const *)&s;
	return !d || d->length == 0;
}
static __forceinline const char *nameText(const AsciiString &s)
{
	const AsciiHeader *d = *(AsciiHeader *const *)&s;
	return d ? (const char *)(d + 1) : "";
}
class Drawable
{
public:
	bool getCurrentWorldspaceClientBonePositions(const char *, Matrix3D &) const;
};
class ObjectView
{
public:
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void v0c();
	virtual void v10();
	virtual void v14();
	virtual void v18();
	virtual void v1c();
	virtual void v20();
	virtual void v24();
	virtual Drawable *getDrawable() const;
	unsigned char m_pad[0x34];
	Coord3D m_position;
};
class Object : public ObjectView
{
public:
	int getLayer() const;
};
Real GetGameClientRandomValueReal(Real, Real, char *, int);
// Retail 0x005BE1A0 stores the string at +0xBC of the particle system.
class Rva005BE1A0
{
public:
	void setAttachBone005BE1A0(const AsciiString &);
};
class ParticleSystem
{
public:
	void setPosition(const Coord3D *);
	void setLocalTransform(const Matrix3D *);
	void rotateLocalTransformX(Real);
	void rotateLocalTransformY(Real);
	void rotateLocalTransformZ(Real);
	void attachToObject(const Object *);
	void destroy();
	__forceinline void setTarget(const Vector3 &p)
	{
		m_target = p;
		m_hasTarget = true;
	}
	unsigned char m_pad000[0x124];
	unsigned int m_delayLeft;
	unsigned char m_pad128[4];
	int m_systemLifetime;
	unsigned char m_pad130[0x18c - 0x130];
	Vector3 m_target;
	bool m_hasTarget;
};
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
extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}
class BfmeParticleSystemHandle
{
public:
	ParticleSystem *m_system;
	BfmeParticleSystemHandle *m_previous;
	BfmeParticleSystemHandle *m_next;

	~BfmeParticleSystemHandle()
	{
		((TrackingPtr<FXParticleSystem::ParticleSystem> *)this)->~TrackingPtr();
	}
	operator bool() const { return m_system != 0; }
	ParticleSystem *operator->() const { return m_system ? m_system : Make00001B18(); }
};
class ParticleSystemTemplate;
namespace FXParticleSystem
{
class ParticleSystemTemplate;

class ParticleSystemManager
{
public:
	TrackingPtr<ParticleSystem> createParticleSystem( ParticleSystemTemplate *sysTemplate, bool createSlaves );
};
}

class ParticleSystemManager
{
public:
	ParticleSystemTemplate *findTemplate(const AsciiString &) const;
};
extern ParticleSystemManager *TheParticleSystemManager;
enum PathfindLayerEnum
{
	LAYER_INVALID,
	LAYER_GROUND
};
class TerrainLogic
{
public:
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void v0c();
	virtual void v10();
	virtual void v14();
	virtual void v18();
	virtual Real getLayerHeight(Real x, Real y, PathfindLayerEnum layer, Coord3D *normal = 0,
	                            bool clip = true) const;
	virtual void v20();
	virtual void v24();
	virtual void v28();
	virtual void v2c();
	virtual void v30();
	virtual void v34();
	virtual void v38();
	virtual void v3c();
	virtual void v40();
	virtual void v44();
	virtual void v48();
	virtual bool isUnderwater(Real x, Real y, Real *waterZ = 0, Real *terrainZ = 0);
	PathfindLayerEnum getLayerForDestination(Object *, const Coord3D *);
};
extern TerrainLogic *TheTerrainLogic;
class Pathfinder
{
public:
	int getLayer(const Coord3D *);
};
class AI
{
public:
	unsigned char m_pad[0xc];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;
static __forceinline long fast_float2long_round(float f)
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}
static __forceinline float fast_float_ceil(float f)
{
	return (float)ceil((double)f);
}

// FXList.cpp's adjustVector, 0x00429350. With its body visible the compiler knows
// that the offset does not escape.
void adjustVector(Coord3D *vec, const Matrix3D *mtx)
{
	if (mtx)
	{
		Vector3 rotatedVector;
		rotatedVector.X = vec->x;
		rotatedVector.Y = vec->y;
		rotatedVector.Z = vec->z;
		rotatedVector = mtx->Rotate_Vector(rotatedVector);
		vec->x = rotatedVector.X;
		vec->y = rotatedVector.Y;
		vec->z = rotatedVector.Z;
	}
}
class ParticleSystemFXNugget : public FXNugget
{
public:
	virtual ~ParticleSystemFXNugget();
	friend struct Rva0042A270Caller;

protected:
	// Defined in the class, as in Zero Hour: only an inline function calls the
	// Vector4 constructor iterator for every Matrix3D.
	void rva0042A270(const Coord3D *primary, const Matrix3D *mtx, const Object *thingToAttachTo,
	                 const Object *secondary) const
	{
		Coord3D offset;
		offset.x = m_offset.x;
		offset.y = m_offset.y;
		offset.z = m_offset.z;
		if (mtx)
			adjustVector(&offset, mtx);
		const ParticleSystemTemplate *particleTemplate = TheParticleSystemManager->findTemplate(m_name);
		if (particleTemplate)
			for (int i = 0; i < m_count; ++i)
			{
				TrackingPtr<FXParticleSystem::ParticleSystem> created = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->createParticleSystem( (FXParticleSystem::ParticleSystemTemplate *)particleTemplate, true );
				BfmeParticleSystemHandle &sys = (BfmeParticleSystemHandle &)created;
				if (sys)
				{
					Coord3D newPos;
					Real rad = m_radius.getValue();
					Real angle = GetGameClientRandomValueReal(
					    0, 6.28318530717958647692f,
					    "F:\\bfme\\Code\\gameengine\\Source\\GameClient\\FXList.cpp", 0x681);
					bool needsHeight = true;
					if (!isEmptyName(m_createBoneOverride) && thingToAttachTo)
					{
						Matrix3D boneTransform(true);
						if (m_createBoneAtTarget && secondary)
							secondary->getDrawable()->getCurrentWorldspaceClientBonePositions(
							    nameText(m_createBoneOverride), boneTransform);
						else
							thingToAttachTo->getDrawable()->getCurrentWorldspaceClientBonePositions(
							    nameText(m_createBoneOverride), boneTransform);
						newPos.x = boneTransform.Get_X_Translation();
						newPos.y = boneTransform.Get_Y_Translation();
						newPos.z = boneTransform.Get_Z_Translation();
						needsHeight = false;
					}
					else
					{
						newPos.x = rad * (Real)cos(angle) + primary->x + offset.x;
						newPos.y = rad * (Real)sin(angle) + primary->y + offset.y;
					}
					if (m_createAtGroundHeight && TheTerrainLogic)
					{
						if (needsHeight)
						{
							PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination(0, &newPos);
							newPos.z = TheTerrainLogic->getLayerHeight(newPos.x, newPos.y, layer);
						}
					}
					else if (needsHeight)
						newPos.z = m_height.getValue() + primary->z + offset.z;
					if (m_orientToObject && mtx)
					{
						Matrix3D orientation = *mtx;
						if (m_setTargetMatrix && secondary)
						{
							const Coord3D *targetPos = &secondary->m_position;
							Vector3 delta;
							Vector3::Add(Vector3(-newPos.x, -newPos.y, -newPos.z),
							             Vector3(targetPos->x, targetPos->y, targetPos->z), &delta);
							Matrix3D rotation(true);
							Real distance = Vector2(delta.X, delta.Y).Length();
							Real angleToTarget = atan2(delta.Z + 10.0f, distance);
							rotation.Rotate_Y(3.1415927f - angleToTarget);
							orientation.postMul(rotation);
						}
						sys->setLocalTransform(&orientation);
					}
					if (m_rotateX != 0)
						sys->rotateLocalTransformX(m_rotateX);
					if (m_rotateY != 0)
						sys->rotateLocalTransformY(m_rotateY);
					if (m_rotateZ != 0)
						sys->rotateLocalTransformZ(m_rotateZ);
					if (m_onlyIfOnLand)
					{
						bool water = TheTerrainLogic->isUnderwater(newPos.x, newPos.y);
						if (water && TheAI && TheAI->m_pathfinder &&
						    TheAI->m_pathfinder->getLayer(&newPos) != LAYER_GROUND)
							water = false;
						if (thingToAttachTo && thingToAttachTo->getLayer() != LAYER_GROUND)
							water = false;
						if (water)
						{
							sys->destroy();
							continue;
						}
					}
					else if (m_onlyIfOnWater)
					{
						bool water = TheTerrainLogic->isUnderwater(newPos.x, newPos.y);
						if (water && TheAI && TheAI->m_pathfinder &&
						    TheAI->m_pathfinder->getLayer(&newPos) != LAYER_GROUND)
							water = false;
						if (thingToAttachTo && thingToAttachTo->getLayer() != LAYER_GROUND)
							water = false;
						if (!water)
						{
							sys->destroy();
							continue;
						}
					}
					if (m_attachToObject && thingToAttachTo)
						sys->attachToObject(thingToAttachTo);
					else
						sys->setPosition(&newPos);
					if (!isEmptyName(m_attachToBone))
						((Rva005BE1A0 *)sys.operator->())->setAttachBone005BE1A0(m_attachToBone);
					if (!isEmptyName(m_targetBoneOverride) && secondary)
					{
						Matrix3D boneTransform(true);
						Vector3 p;
						if (secondary->getDrawable()->getCurrentWorldspaceClientBonePositions(
						        nameText(m_targetBoneOverride), boneTransform))
							p = boneTransform.Get_Translation();
						else
						{
							const Coord3D *targetPos = &secondary->m_position;
							p.Set(targetPos->x, targetPos->y, targetPos->z);
						}
						sys->setTarget(p);
					}
					if (m_useTargetOffset)
					{
						Vector3 p(m_targetOffset.x + newPos.x, m_targetOffset.y + newPos.y,
						          m_targetOffset.z + newPos.z);
						sys->setTarget(p);
					}
					if (m_systemLife >= 0)
					{
						ParticleSystem *system = sys.operator->();
						int life = m_systemLife;
						system->m_systemLifetime = life;
					}
					Real delayInMsec = m_delay.getValue();
					if (delayInMsec >= 0.0f)
					{
						Real frames = delayInMsec * 0.005f;
						frames = fast_float_ceil(frames);
						sys->m_delayLeft = fast_float2long_round(frames);
					}
				}
			}
	}
	AsciiString m_name;
	int m_count;
	Coord3D m_offset;
	GameClientRandomVariable m_radius;
	GameClientRandomVariable m_height;
	GameClientRandomVariable m_delay;
	Real m_rotateX;
	Real m_rotateY;
	Real m_rotateZ;
	bool m_orientToObject;
	bool m_attachToObject;
	unsigned char m_padFA[2];
	AsciiString m_attachToBone;
	bool m_createAtGroundHeight;
	bool m_ricochet;
	unsigned char m_pad102[2];
	AsciiString m_createBoneOverride;
	AsciiString m_targetBoneOverride;
	bool m_createBoneAtTarget;
	unsigned char m_pad10D[3];
	Real m_targetCoeff;
	int m_systemLife;
	bool m_useTargetOffset;
	bool m_setTargetMatrix;
	bool m_onlyIfOnLand;
	bool m_onlyIfOnWater;
	Coord3D m_targetOffset;
};

// Retail calls this function from the virtual doFXPos and doFXObj of FXList.cpp. This
// virtual caller makes the compiler emit the in-class function the same way.
// ?doFX@Rva0042A270Caller@@UAEXPBVParticleSystemFXNugget@@PBVObject@@@Z absent-from-retail
struct Rva0042A270Caller
{
	virtual void doFX(const ParticleSystemFXNugget *nugget, const Object *object)
	{
		nugget->rva0042A270(0, 0, object, object);
	}
};

// ?Rva0042A270MakeCaller@@YA?AURva0042A270Caller@@XZ absent-from-retail
Rva0042A270Caller Rva0042A270MakeCaller()
{
	return Rva0042A270Caller();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?setAttachBone005BE1A0@Rva005BE1A0@@QAEXABVAsciiString@@@Z=?j_00005056@@YAXXZ")
