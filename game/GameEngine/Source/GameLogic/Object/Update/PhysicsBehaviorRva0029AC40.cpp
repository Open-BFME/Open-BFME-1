// ?rva0029AC40@PhysicsBehavior@@QAEXPBUCoord3D@@@Z
// cl: /DNDEBUG /MD /EHsc
// PhysicsBehavior launch toward a landing point.
//
// The argument is a velocity. The body simulates how many frames the object
// stays airborne under gravity, moves the object's position along the
// horizontal velocity for that long, lets the pathfinder pull the end point
// back to reachable ground, and hands the landing point, arc height and flight
// speed to rva0029AB10. Zero Hour's applyMotiveForce is a short wrapper and is
// not this body, so the method keeps its address for a name. Evidence:
// targets/game/reverse/identity_evidence/0002a284-physics-force-pin.md and
// 00132ae0-0029ac40-contracts.md.
#include <math.h>

#include "../../../../../Libraries/Include/Lib/Coord3D.h"

typedef float Real;

// Coord3D's inline arithmetic from Zero Hour's BaseType.h; the canonical header
// carries the layout only.
inline Real length(const Coord3D *v) { return (Real)sqrt(v->x * v->x + v->y * v->y + v->z * v->z); }
inline void set(Coord3D *v, const Coord3D *a) { v->x = a->x; v->y = a->y; v->z = a->z; }
inline void add(Coord3D *v, const Coord3D *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
inline void scale(Coord3D *v, Real scale) { v->x *= scale; v->y *= scale; v->z *= scale; }

struct Rva0029AB10Coord3D;
class Object;
enum PathfindLayerEnum { LAYER_INVALID = 0 };
enum CommandSourceType { CMD_FROM_PLAYER = 0, CMD_FROM_SCRIPT, CMD_FROM_AI };

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	// Recursive and inline, as in Zero Hour. The caller's register allocation
	// depends on the body being visible.
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	void *m_vtbl;
	Overridable *m_nextOverride;
};

class Rva0029AC40Template : public Overridable
{
public:
	char m_pad08[0xd4 - 0x08];
	unsigned int m_flagsD4;
};

class AICommandInterface
{
public:
	void aiIdle(CommandSourceType source);
};

class BfmeThingEW
{
public:
	void bfmeSwapEW();
};

#define SLOT4(n) virtual void s##n##0(); virtual void s##n##1(); virtual void s##n##2(); virtual void s##n##3();
class Rva0029AC40AI
{
public:
	SLOT4(00) SLOT4(01) SLOT4(02) SLOT4(03) SLOT4(04) SLOT4(05) SLOT4(06) SLOT4(07) SLOT4(08) SLOT4(09)
	SLOT4(10) SLOT4(11) SLOT4(12) SLOT4(13) SLOT4(14) SLOT4(15) SLOT4(16) SLOT4(17) SLOT4(18)
	virtual void s190();
	virtual bool slot134();
};

class TerrainLogic
{
public:
	SLOT4(00)
	virtual void s010(); virtual void s011(); virtual void s012();
	virtual Real getLayerHeight(Real x, Real y, PathfindLayerEnum layer, Coord3D *normal = 0, bool clip = true) const;
	PathfindLayerEnum getLayerForDestination(Object *object, const Coord3D *position);
};
extern TerrainLogic *TheTerrainLogic;

class Pathfinder
{
public:
	void tightenLine(Object *object, const Coord3D *from, Coord3D *to);
};

class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }

	char m_pad00[0x0c];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

class GlobalData
{
public:
	char m_pad00[0x1ac];
	Real m_gravity;
};
extern "C" GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")

class Object
{
public:
	int getLayer() const;
	void bfmeAbortActiveSpecialAbilities() const;
	const Coord3D *getPosition() const { return &m_position; }
	const Rva0029AC40Template *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (const Rva0029AC40Template *)m_template->getFinalOverride();
	}

	char m_pad00[4];
	const Rva0029AC40Template *m_template;
	char m_pad08[0x38 - 0x08];
	Coord3D m_position;
	char m_pad44[0x98 - 0x44];
	unsigned int m_flags98;
	char m_pad9c[0x204 - 0x9c];
	Rva0029AC40AI *m_ai;
	char m_pad208[0x214 - 0x208];
	Object *m_containedBy;
};

class UpdateModule
{
protected:
	void setWakeFrame(Object *object, UpdateSleepTime when);
	friend class PhysicsBehavior;
};

struct Rva0029AC40ModuleData
{
	char m_pad00[0x4c];
	Real m_gravityMult;
};

class PhysicsBehavior
{
public:
	void rva0029AC40(const Coord3D *velocity);
	void rva0029AB10(const Rva0029AB10Coord3D *where, float strength, unsigned int when);

	char m_pad00[4];
	const Rva0029AC40ModuleData *m_moduleData;
	Object *m_object;
};

void PhysicsBehavior::rva0029AC40(const Coord3D *velocity)
{
	Object *object = m_object;
	const Rva0029AC40ModuleData *data = m_moduleData;

	Object *containedBy = object->m_containedBy;
	if (containedBy)
	{
		if ((containedBy->getTemplate()->m_flagsD4 & 0x1000) == 0)
		{
			reinterpret_cast<UpdateModule *>(this)->UpdateModule::setWakeFrame(object, UPDATE_SLEEP_FOREVER);
			return;
		}
	}

	if (object->m_flags98 & 0x20)
		object->bfmeAbortActiveSpecialAbilities();

	Rva0029AC40AI *ai = object->m_ai;
	if (ai && !ai->slot134())
	{
		reinterpret_cast<BfmeThingEW *>(ai)->bfmeSwapEW();
		reinterpret_cast<AICommandInterface *>((char *)ai + 0x20)->aiIdle(CMD_FROM_AI);
	}

	reinterpret_cast<UpdateModule *>(this)->UpdateModule::setWakeFrame(object, UPDATE_SLEEP_NONE);

	Coord3D start;
	set(&start, object->getPosition());
	Real height = start.z - TheTerrainLogic->getLayerHeight(start.x, start.y,
		(PathfindLayerEnum)object->getLayer());
	if (height < 0.0f)
		height = 0.0f;

	int step;
	Real falling = height;
	for (step = 0; step < 15; ++step)
	{
		if (!(falling > 0.0f))
			break;
		Real fallSpeed = step * data->m_gravityMult;
		falling += fallSpeed * TheGlobalData->m_gravity;
	}

	Real rise = velocity->z;
	if (rise < length(velocity) * 0.25f && step < 2)
		rise = length(velocity) * 0.25f;

	unsigned int frames = (unsigned int)fabs((rise + rise) / (data->m_gravityMult * TheGlobalData->m_gravity));
	if (frames < 1)
		frames = 1;
	frames += step;

	Real arc = (rise * 0.5f) * (frames * 0.5f);
	if (arc < 0.0f)
		arc = 0.0f;

	Coord3D travel;
	set(&travel, velocity);
	travel.z = 0.0f;
	scale(&travel, frames);
	Coord3D landing;
	landing = *object->getPosition();
	add(&landing, &travel);
	TheAI->pathfinder()->tightenLine(object, object->getPosition(), &landing);

	landing.z += 10.0f;
	landing.z = TheTerrainLogic->getLayerHeight(landing.x, landing.y,
		TheTerrainLogic->getLayerForDestination(0, &landing));

	Real speed = (length(&travel) + arc * 2.0f + height) / frames;
	if (speed < -TheGlobalData->m_gravity)
		speed = -TheGlobalData->m_gravity;

	// The callee's third parameter is an integer slot that receives the float's bits.
	rva0029AB10((const Rva0029AB10Coord3D *)&landing, arc, *(unsigned int *)&speed);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
