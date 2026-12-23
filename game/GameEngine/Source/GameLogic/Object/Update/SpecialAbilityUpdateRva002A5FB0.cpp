// ?adjust002A5FB0@SpecialAbilityUpdate@@QAE_NPAUCoord3D@@M@Z
// cl: /DNDEBUG /MD
//
// Retail RVA 0x002A5FB0, 367 bytes, ret 8 at +0x16C.
//
// Steps the output position back toward the object in 10-unit strides until
// the terrain layer is ground and the object can path there. The output stays
// unchanged when no stride qualifies.
//
// BFME 1 evidence: the only call is at 0x002A927E, inside the body at
// 0x002A9000 that SpecialAbilityUpdate's vtable (0x010C37B8, slot 12) reaches,
// with the caller's own this, a stack Coord3D and module data +0x1EC
// (m_startAbilityRange). The Object is read at +0x08, as in the matched
// SpecialAbilityUpdate methods. The method name is descriptive only.
// Structure from Open-BFME-2 SpecialAbilityUpdate::rva0044E85E.
//
// The named Pathfinder pointer decides the callee-saved registers: with
// TheAI->pathfinder used directly in the call, VC7.1 gives the object EBX
// instead of ESI and rotates all four.

#include <math.h>
#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

static inline void subtract(Coord3D &a, const Coord3D &b)
{
	a.x -= b.x;
	a.y -= b.y;
	a.z -= b.z;
}

static inline void scale(Coord3D &a, Real factor)
{
	a.x *= factor;
	a.y *= factor;
	a.z *= factor;
}

static inline Real length(const Coord3D &a)
{
	return (Real)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

static inline Real normalize(Coord3D &a)
{
	const Real len = length(a);
	const Real inverse = 1.0f / len;
	a.x *= inverse;
	a.y *= inverse;
	a.z *= inverse;
	return len;
}

enum ObjectID { INVALID_ID = 0 };
enum PathfindLayerEnum { LAYER_GROUND = 1 };

class Object
{
public:
	Int getLayer() const;
	const Coord3D *getPosition() const { return &m_position; }
	const void *getAI() const { return m_ai; }

private:
	unsigned char m_pad000[0x38];
	Coord3D m_position;
	unsigned char m_pad044[0x204 - 0x44];
	void *m_ai;
};

class Pathfinder
{
public:
	Bool slowDoesPathExistRva003EDF90(Object *obj, const Coord3D *from, const Coord3D *to, ObjectID ignoreObject);
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }

private:
	unsigned char pad0[0x0c];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos);
};
extern TerrainLogic *TheTerrainLogic;

class SpecialAbilityUpdate
{
public:
	Bool adjust002A5FB0(Coord3D *pos, Real range);

private:
	unsigned char pad0[0x08];
	Object *m_object;
};

Bool SpecialAbilityUpdate::adjust002A5FB0(Coord3D *pos, Real range)
{
	Object *object = m_object;
	if (object->getLayer() > LAYER_GROUND)
		return true;
	if (!object->getAI())
		return false;

	Coord3D dir = *pos;
	Coord3D result = { pos->x, pos->y, pos->z };
	const Coord3D *objectPos = object->getPosition();
	subtract(dir, *objectPos);
	dir.z = 0.0f;
	Int steps = -1 - (Int)(range * -0.1f);
	normalize(dir);
	scale(dir, 10.0f);

	for (Int i = 0; i < steps; ++i)
	{
		subtract(result, dir);
		if (TheTerrainLogic->getLayerForDestination(object, &result) != LAYER_GROUND)
			continue;
		Pathfinder *finder = TheAI->pathfinder();
		if (finder->slowDoesPathExistRva003EDF90(object, objectPos, &result, INVALID_ID))
		{
			*pos = result;
			return true;
		}
	}
	return false;
}
