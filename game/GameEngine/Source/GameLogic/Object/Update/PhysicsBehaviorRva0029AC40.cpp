// ?rva0029AC40@PhysicsBehavior@@QAEXPBUCoord3D@@@Z
// cl: /DNDEBUG /MD /EHsc
#include <math.h>
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

struct Rva0029AB10Coord3D
{
	float x, y, z;
};

// class-gate: allow Coord3D the canonical header has no inline vector members, and the body needs them
struct Coord3D
{
	float x, y, z;

	Coord3D() {}
	Coord3D(const Coord3D &o) : x(o.x), y(o.y), z(o.z) {}
	void set(const Coord3D *a) { x = a->x; y = a->y; z = a->z; }
	float length() const { return (float)sqrt(x * x + y * y + z * z); }
	void scale(float s) { x *= s; y *= s; z *= s; }
	void add(const Coord3D *a) { x += a->x; y += a->y; z += a->z; }
};

enum CommandSourceType { CMD_FROM_PLAYER = 0, CMD_FROM_SCRIPT, CMD_FROM_AI };
enum PathfindLayerEnum { LAYER_INVALID = 0 };

class Overridable
{
public:
	// The recursive body has to be visible: retail inlines one level and keeps
	// members of the caller in registers across the remaining call.
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	char m_pad00[4];
	const Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	char m_pad08[0xd4 - 8];
	unsigned int m_kindOfWord3;
};

class AICommandInterface
{
public:
	void aiIdle(CommandSourceType source);
};

class AIUpdateInterface
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
	virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
	virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
	virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
	virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
	virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
	virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
	virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
	virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
	virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
	virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
	virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
	virtual void v76();
	virtual bool rvaSlot134();
	char m_pad04[0x20 - 4];
	AICommandInterface m_commands;
};

class BfmeThingEW
{
public:
	void bfmeSwapEW();
};

class Object
{
public:
	void bfmeAbortActiveSpecialAbilities() const;
	int getLayer() const;
	const ThingTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (const ThingTemplate *)m_template->getFinalOverride();
	}
	const Coord3D *getPosition() const { return &m_position; }

	char m_pad00[4];
	const ThingTemplate *m_template;
	char m_pad08[0x38 - 8];
	Coord3D m_position;
	char m_pad44[0x98 - 0x44];
	unsigned char m_status98;
	char m_pad99[0x204 - 0x99];
	AIUpdateInterface *m_ai;
	char m_pad208[0x214 - 0x208];
	Object *m_containedBy;
};

class TerrainLogic
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06();
	virtual float getLayerHeight(float x, float y, PathfindLayerEnum layer, Coord3D *normal, bool clip) const;
	PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos);
};
extern TerrainLogic *TheTerrainLogic;

class Pathfinder
{
public:
	void tightenLine(Object *obj, const Coord3D *from, Coord3D *to);
};
class AI
{
public:
	char m_pad00[0xc];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

class GlobalData
{
public:
	char m_pad00[0x1ac];
	float m_gravity;
};
extern GlobalData *TheWritableGlobalData;

class UpdateModule
{
protected:
	void setWakeFrame(Object *object, UpdateSleepTime when);
	friend class PhysicsBehavior;
};

struct Rva0029AC40ModuleData
{
	char m_pad00[0x4c];
	float m_gravityFactor;
};

class PhysicsBehavior : public UpdateModule
{
public:
	void rva0029AB10(const Rva0029AB10Coord3D *where, float strength, unsigned int when);
	void rva0029AC40(const Coord3D *force);

	char m_pad00[4];
	const Rva0029AC40ModuleData *m_moduleData;
	Object *m_object;
};

// Retail passes the last argument as float bits to the existing uint slot.
typedef void (PhysicsBehavior::*Rva0029AB10FloatWhen)(const Rva0029AB10Coord3D *, float, float);

void PhysicsBehavior::rva0029AC40(const Coord3D *force)
{
	Object *obj = m_object;
	const Rva0029AC40ModuleData *moduleData = m_moduleData;
	if (obj->m_containedBy && !(obj->m_containedBy->getTemplate()->m_kindOfWord3 & 0x1000))
	{
		setWakeFrame(obj, UPDATE_SLEEP_FOREVER);
		return;
	}
	if (obj->m_status98 & 0x20)
		obj->bfmeAbortActiveSpecialAbilities();
	AIUpdateInterface *ai = obj->m_ai;
	if (ai && !ai->rvaSlot134())
	{
		((BfmeThingEW *)ai)->bfmeSwapEW();
		ai->m_commands.aiIdle(CMD_FROM_AI);
	}
	setWakeFrame(obj, UPDATE_SLEEP_NONE);

	const Coord3D *start = obj->getPosition();
	Coord3D pos = *start;
	float height = pos.z - TheTerrainLogic->getLayerHeight(pos.x, pos.y,
		(PathfindLayerEnum)obj->getLayer(), 0, true);
	if (height < 0.0f)
		height = 0.0f;
	float sim = height;
	int i;
	for (i = 0; i < 15 && sim > 0.0f; ++i)
		sim += TheWritableGlobalData->m_gravity * (moduleData->m_gravityFactor * i);
	float vz = force->z;
	if (vz < force->length() * 0.25f && i < 2)
		vz = force->length() * 0.25f;
	unsigned int frames = (unsigned int)fabs(2.0f * vz / (moduleData->m_gravityFactor * TheWritableGlobalData->m_gravity));
	if (frames < 1)
		frames = 1;
	frames += i;
	float peak = (vz * 0.5f) * ((float)frames * 0.5f);
	if (peak < 0.0f)
		peak = 0.0f;
	Coord3D delta;
	delta.set(force);
	delta.z = 0.0f;
	delta.scale((float)frames);
	// Retail copies this one as a block, not member by member.
	Coord3D dest;
	*(Rva0029AB10Coord3D *)&dest = *(const Rva0029AB10Coord3D *)start;
	dest.add(&delta);
	TheAI->m_pathfinder->tightenLine(obj, start, &dest);
	dest.z += 10.0f;
	dest.z = TheTerrainLogic->getLayerHeight(dest.x, dest.y,
		TheTerrainLogic->getLayerForDestination(0, &dest), 0, true);
	float speed = (delta.length() + 2.0f * peak + height) / (float)frames;
	float minSpeed = -TheWritableGlobalData->m_gravity;
	if (speed < minSpeed)
		speed = minSpeed;
	(this->*(Rva0029AB10FloatWhen)&PhysicsBehavior::rva0029AB10)((const Rva0029AB10Coord3D *)&dest, peak, speed);
}
