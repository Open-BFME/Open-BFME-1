// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/shims/sweep
// AIUpdateInterface 0x0027C250, 2669 bytes: one update of a unit's movement goal.
// It lets a unit in the air fall to the ground, moves a unit step by step to an
// explicit goal position (also along a path for a horde member) and turns a unit
// to a goal angle. Follows the BFME 2 version of the same body.
#include "matrix3d.h"
#include <math.h>

extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)
typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef float Real;
enum PathfindLayerEnum { LAYER_GROUND = 1, LAYER_16 = 16 };
enum CommandSourceType { CMD_FROM_AI = 2 };
enum UpdateSleepTime { UPDATE_SLEEP_NONE = 1, UPDATE_SLEEP_FOREVER = 5 };
enum KindOfType { KINDOF_9 = 9 };
enum LocomotorGoalType { NONE = 0, POSITION_ON_PATH = 1, POSITION_EXPLICIT = 2, ANGLE = 3, POSITION_EXPLICIT_HORDE = 4 };
enum { MC_60 = 60, MC_102 = 102, MC_125 = 125, MC_126 = 126, MC_129 = 129, MC_130 = 130, MC_146 = 146 };
class Object;
// class-gate: allow Coord3D retail calls the out-of-line Coord3D::normalize 0x000FB930 (absent from the canonical header)
struct Coord3D
{
	float x, y, z;
	Real length() const { return (Real)sqrt(x * x + y * y + z * z); }
	__declspec(noinline) void normalize()
	{
		Real len = length();
		if (len != 0.0f)
		{
			x /= len;
			y /= len;
			z /= len;
		}
	}
};
struct C3 : Coord3D
{
	void set(const Coord3D *c) { x = c->x; y = c->y; z = c->z; }
	void set(Real ax, Real ay, Real az) { x = ax; y = ay; z = az; }
	void sub(const Coord3D *c) { x -= c->x; y -= c->y; z -= c->z; }
	void add(const Coord3D *c) { x += c->x; y += c->y; z += c->z; }
	void scale(Real s) { x *= s; y *= s; z *= s; }
	Real len() const { return (Real)sqrt(x * x + y * y + z * z); }
};
// Matrix3D::Rotate_Z spelled out: retail rounds the first product of the first
// row to float before the addition, which fixes the order of the two products.
static __forceinline void rotateZ(Matrix3D &m, float theta)
{
	float t1, t2;
	float c = cosf(theta);
	float s = sinf(theta);

	t1 = m[0][0]; t2 = m[0][1];
	m[0][0] = (float)((float)(c * t1) + s * t2);
	m[0][1] = (float)(-s * t1 + c * t2);

	t1 = m[1][0]; t2 = m[1][1];
	m[1][0] = (float)(c * t1 + s * t2);
	m[1][1] = (float)(-s * t1 + c * t2);

	t1 = m[2][0]; t2 = m[2][1];
	m[2][0] = (float)(c * t1 + s * t2);
	m[2][1] = (float)(-s * t1 + c * t2);
}
template <class T> inline const T &maxOf(const T &a, const T &b) { return a < b ? b : a; }
class AIUpdateInterface;
class Thing
{
public:
	void setPositionZ(Real z);
	void setOrientation(Real angle);
	void rva00132200(const Matrix3D *mx);
	Real bfmeRelativeAngleTo(const Coord3D *pos) const;
	Bool isKindOf(KindOfType kind) const;
	const Coord3D *getPosition() const { return &m_cachedPos; }
	Real getOrientation() const { return m_cachedAngle; }

	char pad00[0x38];
	Coord3D m_cachedPos;
	Real m_cachedAngle;
	char pad48[0x74 - 0x48];
};
class HordeContain
{
public:
	virtual void rvaSlot000();
	virtual void rvaSlot004();
	virtual void rvaSlot008();
	virtual void rvaSlot00C();
	virtual void rvaSlot010();
	virtual void rvaSlot014();
	virtual void rvaSlot018();
	virtual void rvaSlot01C();
	virtual void rvaSlot020();
	virtual void rvaSlot024();
	virtual void rvaSlot028();
	virtual void rvaSlot02C();
	virtual void rvaSlot030();
	virtual void rvaSlot034();
	virtual void rvaSlot038();
	virtual void rvaSlot03C();
	virtual void rvaSlot040();
	virtual void rvaSlot044();
	virtual void rvaSlot048();
	virtual void rvaSlot04C();
	virtual void rvaSlot050();
	virtual void rvaSlot054();
	virtual void rvaSlot058();
	virtual void rvaSlot05C();
	virtual void rvaSlot060();
	virtual void rvaSlot064();
	virtual void rvaSlot068();
	virtual void rvaSlot06C();
	virtual void rvaSlot070();
	virtual void rvaSlot074();
	virtual void rvaSlot078();
	virtual void rvaSlot07C();
	virtual void rvaSlot080();
	virtual void rvaSlot084();
	virtual void rvaSlot088();
	virtual void rvaSlot08C();
	virtual void rvaSlot090();
	virtual void rvaSlot094();
	virtual void rvaSlot098();
	virtual void rvaSlot09C();
	virtual void rvaSlot0A0();
	virtual void rvaSlot0A4();
	virtual void rvaSlot0A8();
	virtual void rvaSlot0AC();
	virtual void rvaSlot0B0();
	virtual void rvaSlot0B4();
	virtual void rvaSlot0B8();
	virtual void rvaSlot0BC();
	virtual void rvaSlot0C0();
	virtual void rvaSlot0C4();
	virtual void rvaSlot0C8();
	virtual void rvaSlot0CC();
	virtual void rvaSlot0D0();
	virtual void rvaSlot0D4();
	virtual void rvaSlot0D8();
	virtual void rvaSlot0DC();
	virtual void rvaSlot0E0();
	virtual void rvaSlot0E4();
	virtual void rvaSlot0E8();
	virtual void rvaSlot0EC();
	virtual void rvaSlot0F0();
	virtual void rvaSlot0F4();
	virtual void rvaSlot0F8();
	virtual void rvaSlot0FC();
	virtual void rvaSlot100();
	virtual void rvaSlot104();
	virtual void rvaSlot108();
	virtual void rvaSlot10C();
	virtual void rvaSlot110();
	virtual void rvaSlot114();
	virtual void rvaSlot118();
	virtual void rvaSlot11C();
	virtual void rvaSlot120();
	virtual void rvaSlot124();
	virtual void rvaSlot128();
	virtual void rvaSlot12C();
	virtual void rvaSlot130();
	virtual void rvaSlot134();
	virtual void rvaSlot138();
	virtual void rvaSlot13C();
	virtual void rvaSlot140();
	virtual void rvaSlot144();
	virtual void rvaSlot148();
	virtual void rvaSlot14C();
	virtual void rvaSlot150();
	virtual void rvaSlot154();
	virtual void rvaSlot158();
	virtual void rvaSlot15C();
	virtual void rvaSlot160();
	virtual void rvaSlot164();
	virtual void rvaSlot168();
	virtual void rvaSlot16C();
	virtual void rvaSlot170();
	virtual Bool rvaSlot174();
};
class ContainModule
{
public:
	virtual void rvaSlot000();
	virtual void rvaSlot004();
	virtual void rvaSlot008();
	virtual void rvaSlot00C();
	virtual void rvaSlot010();
	virtual void rvaSlot014();
	virtual void rvaSlot018();
	virtual void rvaSlot01C();
	virtual void rvaSlot020();
	virtual void rvaSlot024();
	virtual void rvaSlot028();
	virtual void rvaSlot02C();
	virtual void rvaSlot030();
	virtual void rvaSlot034();
	virtual void rvaSlot038();
	virtual void rvaSlot03C();
	virtual void rvaSlot040();
	virtual void rvaSlot044();
	virtual void rvaSlot048();
	virtual void rvaSlot04C();
	virtual void rvaSlot050();
	virtual void rvaSlot054();
	virtual void rvaSlot058();
	virtual void rvaSlot05C();
	virtual void rvaSlot060();
	virtual void rvaSlot064();
	virtual HordeContain *getHordeContain();
};
struct PhysicsView
{
	char pad00[0x5C];
	Bool m_flag5C;
};
class Object : public Thing
{
public:
	void notifyModelConditionChanged();
	Object *bfmeResolveMeleeTarget(int);
	int getLayer() const;
	Object *getContainedBy() const { return m_containedBy; }
	AIUpdateInterface *getAI() const { return m_ai; }
	ContainModule *getContain() const { return m_contain; }
	Bool testB(int bit) const { return (m_conditions[bit >> 5] & (1u << (bit & 31))) != 0; }
	Bool testC(int bit) const { if (m_conditions[bit >> 5] & (1u << (bit & 31))) return true; return false; }
	unsigned int testCondition(int bit) const { return m_conditions[bit >> 5] & (1u << (bit & 31)); }
	// ?clearModelCondition_LocalView@Object@@QAEXH@Z absent-from-retail
	__forceinline void clearModelCondition_LocalView(int bit)
	{
		if (m_conditions[bit >> 5] & (1u << (bit & 31)))
		{
			m_conditions[bit >> 5] &= ~(1u << (bit & 31));
			notifyModelConditionChanged();
		}
	}
	__forceinline void setCondition(int bit)
	{
		if (m_conditions[bit >> 5] & (1u << (bit & 31)))
			return;
		m_conditions[bit >> 5] |= 1u << (bit & 31);
		notifyModelConditionChanged();
	}
	__forceinline void setConditionB(int bit)
	{
		unsigned int &word = m_conditions[bit >> 5];
		unsigned int mask = 1u << (bit & 31);
		if (!(word & mask)) { word |= mask; notifyModelConditionChanged(); }
	}
	char pad74[0x110 - 0x74];
	unsigned int m_conditions[(0x1FC - 0x110) / 4];
	ContainModule *m_contain;
	char pad200[4];
	AIUpdateInterface *m_ai;
	PhysicsView *m_physics;
	char pad20C[0x214 - 0x20C];
	Object *m_containedBy;
	char pad218[0x344 - 0x218];
	unsigned char m_privateStatus;
};
static __forceinline void setObj(Object *o, int bit) { o->setCondition(bit); }
class AICommandInterface { public: void aiIdle(CommandSourceType); };
class Locomotor { public: Real getMaxTurnRate(Object *) const; };
class Rva001B7200Locomotor;
class BfmeSub1CC_EC3 { public: Real effectiveMaxSpeed(void *); void queryClamp(Real, void *); };
class BfmeHostYL { public: Real bfmeRateYL(Object *); };
class Rva001BC820Locomotor { public: void locoUpdate_moveTowardsPosition(Object *, const Coord3D &, Real, Real, Bool *); };
class Rva001B3FE0 { public: Bool test() const; };
class Rva001BEC40DwordSlot { public: void set(int); };
class StateMachine
{
public:
	virtual void rvaSlot000();
	virtual void rvaSlot004();
	virtual void rvaSlot008();
	virtual void rvaSlot00C();
	virtual int updateStateMachine();
	Object *getGoalObject();
};
struct Rva001B7200PathPoint
{
	Real m_real00;
	Coord3D m_coord04;
	Real m_real10[3];
	PathfindLayerEnum m_layer;
	int m_int20;
};
struct PathNode
{
	const Coord3D *getPosition() const { return &m_position; }
	char pad00[0x0C];
	Coord3D m_position;
};
class Path
{
public:
	void computePointOnPath(Object *, Rva001B7200Locomotor *, Rva001B7200PathPoint *, Bool);
	PathNode *getLastNode() { return m_last; }
	~Path();	// non-virtual here: retail deletes the path with a direct destructor call
	char pad00[8];
	PathNode *m_last;
};
class Pathfinder
{
public:
	Bool validMovementPosition(const Coord3D *, PathfindLayerEnum, unsigned int, Object *);
	unsigned char rva003e7b90(Object *, const Coord3D *, const Coord3D *, const Coord3D *);
	void Rva003E4190(Object *);
	Path *rva003E17A0(Object *, const Coord3D *);
};
class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }
	char pad00[0x0C];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;
class TerrainLogic
{
public:
	virtual void rvaSlot000();
	virtual void rvaSlot004();
	virtual void rvaSlot008();
	virtual void rvaSlot00C();
	virtual void rvaSlot010();
	virtual void rvaSlot014();
	virtual void rvaSlot018();
	virtual Real getLayerHeight(Real, Real, PathfindLayerEnum, Coord3D *normal = 0, Bool clip = true) const;
	PathfindLayerEnum getLayerForDestination(Object *, const Coord3D *);
};
extern TerrainLogic *TheTerrainLogic;
struct GlobalDataView
{
	char pad00[0x1AC];
	Real m_gravity;
};
class GlobalData;
extern GlobalData *TheWritableGlobalData;
Real stdAngleDiff(Real, Real);

class AIUpdateInterface
{
public:
	virtual void rvaSlot000();
	virtual void rvaSlot004();
	virtual void rvaSlot008();
	virtual void rvaSlot00C();
	virtual void rvaSlot010();
	virtual void rvaSlot014();
	virtual void rvaSlot018();
	virtual void rvaSlot01C();
	virtual void rvaSlot020();
	virtual void rvaSlot024();
	virtual void rvaSlot028();
	virtual void rvaSlot02C();
	virtual void rvaSlot030();
	virtual void rvaSlot034();
	virtual void rvaSlot038();
	virtual void rvaSlot03C();
	virtual void rvaSlot040();
	virtual void rvaSlot044();
	virtual void rvaSlot048();
	virtual void rvaSlot04C();
	virtual void rvaSlot050();
	virtual void rvaSlot054();
	virtual void rvaSlot058();
	virtual void rvaSlot05C();
	virtual void rvaSlot060();
	virtual void rvaSlot064();
	virtual void rvaSlot068();
	virtual void rvaSlot06C();
	virtual void rvaSlot070();
	virtual void rvaSlot074();
	virtual void rvaSlot078();
	virtual void rvaSlot07C();
	virtual void rvaSlot080();
	virtual void rvaSlot084();
	virtual void rvaSlot088();
	virtual void rvaSlot08C();
	virtual void rvaSlot090();
	virtual void rvaSlot094();
	virtual void rvaSlot098();
	virtual void rvaSlot09C();
	virtual void rvaSlot0A0();
	virtual void rvaSlot0A4();
	virtual void rvaSlot0A8();
	virtual void rvaSlot0AC();
	virtual void rvaSlot0B0();
	virtual void rvaSlot0B4();
	virtual void rvaSlot0B8();
	virtual void rvaSlot0BC();
	virtual void rvaSlot0C0();
	virtual void rvaSlot0C4();
	virtual void rvaSlot0C8();
	virtual void rvaSlot0CC();
	virtual void rvaSlot0D0();
	virtual void rvaSlot0D4();
	virtual void rvaSlot0D8();
	virtual void rvaSlot0DC();
	virtual void rvaSlot0E0();
	virtual void rvaSlot0E4();
	virtual void rvaSlot0E8();
	virtual void rvaSlot0EC();
	virtual void rvaSlot0F0();
	virtual void rvaSlot0F4();
	virtual void rvaSlot0F8();
	virtual void rvaSlot0FC();
	virtual void rvaSlot100();
	virtual void rvaSlot104();
	virtual void rvaSlot108();
	virtual void rvaSlot10C();
	virtual void rvaSlot110();
	virtual void rvaSlot114();
	virtual void rvaSlot118();
	virtual void rvaSlot11C();
	virtual void rvaSlot120();
	virtual void rvaSlot124();
	virtual void rvaSlot128();
	virtual void rvaSlot12C();
	virtual void rvaSlot130();
	virtual void rvaSlot134();
	virtual void rvaSlot138();
	virtual void rvaSlot13C();
	virtual void rvaSlot140();
	virtual void rvaSlot144();
	virtual void rvaSlot148();
	virtual void rvaSlot14C();
	virtual void rvaSlot150();
	virtual void rvaSlot154();
	virtual void rvaSlot158();
	virtual void rvaSlot15C();
	virtual void rvaSlot160();
	virtual void rvaSlot164();
	virtual void rvaSlot168();
	virtual void rvaSlot16C();
	virtual void rvaSlot170();
	virtual void rvaSlot174();
	virtual void rvaSlot178();
	virtual void rvaSlot17C();
	virtual void rvaSlot180();
	virtual Bool rvaSlot184();
	virtual void rvaSlot188();
	virtual Bool rvaSlot18C();
	virtual void rvaSlot190();
	virtual void rvaSlot194();
	virtual void rvaSlot198();
	virtual void rvaSlot19C();
	virtual void rvaSlot1A0();
	virtual void rvaSlot1A4();
	virtual void rvaSlot1A8();
	virtual void rvaSlot1AC();
	virtual void rvaSlot1B0();
	virtual void rvaSlot1B4();
	virtual void rvaSlot1B8();
	virtual void rvaSlot1BC();
	virtual void rvaSlot1C0();
	virtual void rvaSlot1C4();
	virtual void rvaSlot1C8();
	virtual void rvaSlot1CC();
	virtual void rvaSlot1D0();
	virtual void rvaSlot1D4();
	virtual void rvaSlot1D8();
	virtual void rvaSlot1DC();
	virtual void rvaSlot1E0();
	virtual void rvaSlot1E4();
	virtual void rvaSlot1E8();
	virtual void rvaSlot1EC();
	virtual void rvaSlot1F0();
	virtual void rvaSlot1F4();
	virtual void rvaSlot1F8();
	virtual void rvaSlot1FC();
	virtual void rvaSlot200();
	virtual void rvaSlot204();
	virtual void rvaSlot208();
	virtual void rvaSlot20C();
	virtual void rvaSlot210();
	virtual UpdateSleepTime doLocomotor();
	void rva00273000(Object *, UpdateSleepTime *);
	Bool isMoving() const;
	UpdateSleepTime rva0027C250();
	Object *getObject() const { return m_object; }
	int getValidSurfaces() const { return m_validSurfaces; }
	StateMachine *getStateMachine() const { return m_stateMachine; }

	char pad04[4];
	Object *m_object;
	char pad0C[0x20 - 0x0C];
	AICommandInterface m_commands;
	char pad21[0x30 - 0x21];
	StateMachine *m_stateMachine;
	char pad34[0x140 - 0x34];
	Path *m_path;
	char pad144[0x168 - 0x144];
	Real m_pathExtraDistance;
	char pad16C[0x1B8 - 0x16C];
	int m_validSurfaces;
	char pad1BC[0x1CC - 0x1BC];
	Locomotor *m_curLocomotor;
	char pad1D0[0x1D8 - 0x1D0];
	int m_locomotorGoalType;
	Coord3D m_locomotorGoalData;
};

UpdateSleepTime AIUpdateInterface::rva0027C250()
{
	Object *object = getObject();
	object->clearModelCondition_LocalView(MC_102);
	object->clearModelCondition_LocalView(MC_125);
	object->clearModelCondition_LocalView(MC_126);
	object->clearModelCondition_LocalView(MC_129);
	object->clearModelCondition_LocalView(MC_130);

	if (rvaSlot18C() && object->getContainedBy() == 0 && object->bfmeResolveMeleeTarget(0) == 0)
	{
		m_commands.aiIdle(CMD_FROM_AI);
		return UPDATE_SLEEP_NONE;
	}

	{ UpdateSleepTime sleepTime;
	rva00273000(object, &sleepTime); }
	if (m_locomotorGoalType == NONE)
		return UPDATE_SLEEP_FOREVER;

	if (object->m_privateStatus & 1)
	{
		object->clearModelCondition_LocalView(MC_146);
		C3 pos;
		pos.set(object->getPosition());
		Real groundZ = TheTerrainLogic->getLayerHeight(pos.x, pos.y, (PathfindLayerEnum)object->getLayer());
		if (groundZ < pos.z)
		{
			pos.z += ((GlobalDataView *)TheWritableGlobalData)->m_gravity * 5.0f;
			if (pos.z < groundZ)
				pos.z = groundZ;
			object->setPositionZ(pos.z);
			return UPDATE_SLEEP_NONE;
		}
		return UPDATE_SLEEP_FOREVER;
	}

	if (object->m_physics && object->m_physics->m_flag5C)
	{
		object->clearModelCondition_LocalView(MC_146);
		return UPDATE_SLEEP_FOREVER;
	}

	if (rvaSlot184())
		getStateMachine()->updateStateMachine();
	object->clearModelCondition_LocalView(MC_146);

	Object *container = object->getContainedBy();
	if (m_locomotorGoalType == POSITION_EXPLICIT || m_locomotorGoalType == POSITION_EXPLICIT_HORDE)
	{
		Real maxSpeed = 99999.0f;
		if (container && container->getContain() && container->getContain()->getHordeContain()
			&& container->getContain()->getHordeContain()->rvaSlot174())
		{
			object->setCondition(MC_146);
		}
		if (m_curLocomotor)
		{
			if (object->testCondition(MC_146))
				maxSpeed = ((BfmeHostYL *)m_curLocomotor)->bfmeRateYL(object);
			else
				maxSpeed = ((BfmeSub1CC_EC3 *)m_curLocomotor)->effectiveMaxSpeed(object);
		}

		C3 pos;
		pos.set(object->getPosition());
		C3 previousPosition;
		previousPosition.set(&pos);
		if (m_locomotorGoalType != POSITION_EXPLICIT_HORDE || m_path == 0)
		{
			C3 delta;
			delta.set(&m_locomotorGoalData);
			delta.sub(&pos);
			delta.z = 0.0f;
			Real dist = delta.len();
			if (dist > 4.0f * maxSpeed && container && container->getAI()
				&& container->getAI()->rvaSlot184() && container->getAI()->isMoving())
			{
				maxSpeed *= 1.5f;
			}
			if (dist > maxSpeed)
			{
				delta.normalize();
				delta.scale(maxSpeed);
				pos.add(&delta);
				// retail finishes these stores before it reads the condition flags
				_WriteBarrier();
				object->setCondition(MC_60);
			}
			else
			{
				*(Coord3D *)&pos = m_locomotorGoalData;
			}

			if (TheAI->pathfinder()->validMovementPosition(object->getPosition(), (PathfindLayerEnum)object->getLayer(), getValidSurfaces(), object)
				&& !TheAI->pathfinder()->rva003e7b90(object, object->getPosition(), &pos, &m_locomotorGoalData))
			{
				TheAI->pathfinder()->Rva003E4190(object);
				m_path = TheAI->pathfinder()->rva003E17A0(object, &m_locomotorGoalData);
				if (m_path == 0)
					*(Coord3D *)&pos = m_locomotorGoalData;
			}
		}

		if (m_locomotorGoalType == POSITION_EXPLICIT_HORDE && m_path)
		{
			Rva001B7200PathPoint point;
			m_path->computePointOnPath(object, (Rva001B7200Locomotor *)m_curLocomotor, &point, false);
			if (((Rva001B3FE0 *)m_path)->test())
			{
				m_locomotorGoalType = POSITION_ON_PATH;
				doLocomotor();
				m_locomotorGoalType = POSITION_EXPLICIT_HORDE;
				((Rva001BEC40DwordSlot *)object)->set(TheTerrainLogic->getLayerForDestination(object, m_path->getLastNode()->getPosition()));
			}
			else
			{
				TheAI->pathfinder()->Rva003E4190(object);
				Bool blocked;
				((Rva001BC820Locomotor *)m_curLocomotor)->locoUpdate_moveTowardsPosition(object, point.m_coord04,
					point.m_real00 + m_pathExtraDistance, maxSpeed * 1.5f, &blocked);
			}
			object->setCondition(MC_60);
			if (point.m_real00 < 5.0f)
			{
				delete m_path;
				m_path = 0;
				return UPDATE_SLEEP_NONE;
			}
		}
		else
		{
		Matrix3D mtx(true);
		Real angle = object->getOrientation() + object->bfmeRelativeAngleTo(&m_locomotorGoalData);
		if (object->isKindOf(KINDOF_9))
		{
			Real relAngle = object->bfmeRelativeAngleTo(&m_locomotorGoalData);
			C3 offset;
			offset.set(object->getPosition());
			offset.sub(&m_locomotorGoalData);
			Real factor = (Real)sqrt(offset.y * offset.y + offset.x * offset.x) * 0.05f;
			if (factor < 1.0f)
			{
				relAngle *= factor;
				angle = object->getOrientation() + relAngle;
			}
		}
		if (object->testCondition(MC_146))
		{
			Object *goal = object->m_containedBy->getAI()->getStateMachine()->getGoalObject();
			if (goal)
				angle = object->getOrientation() + object->bfmeRelativeAngleTo(goal->getPosition());
			else
				angle += 3.14159265359f;
		}
		rotateZ(mtx, angle);
		((Rva001BEC40DwordSlot *)object)->set(TheTerrainLogic->getLayerForDestination(object, &pos));

		if (m_locomotorGoalType != POSITION_EXPLICIT_HORDE || m_path == 0)
		{
			if (TheAI->pathfinder()->validMovementPosition(&pos, (PathfindLayerEnum)object->getLayer(), getValidSurfaces(), getObject()))
			{
				Real groundZ = TheTerrainLogic->getLayerHeight(pos.x, pos.y, (PathfindLayerEnum)object->getLayer());
				if (pos.z < groundZ)
				{
					pos.z = groundZ;
				}
				else if (object->getLayer() == LAYER_16 && pos.z - groundZ < 20.0f)
				{
					pos.z = maxOf(pos.z - 9.0f, groundZ);
				}
				if (object->getLayer() == LAYER_GROUND && container && container->getLayer() == LAYER_GROUND)
					pos.z = groundZ;
			}
		}

		mtx.Set_Translation(Vector3(pos.x, pos.y, pos.z));
		object->rva00132200(&mtx);
		{
			C3 movement;
			movement.set(&pos);
			movement.sub(&previousPosition);
			Real dist = movement.len();
			if (dist > maxSpeed)
				dist = maxSpeed;
			((BfmeSub1CC_EC3 *)m_curLocomotor)->queryClamp(dist, object);
		}
		}
		return UPDATE_SLEEP_NONE;
	}
	else if (m_locomotorGoalType == ANGLE)
	{
		Real current = object->getOrientation();
		Real angleDiff = stdAngleDiff(current, m_locomotorGoalData.x);
		if (angleDiff > -1.1920929e-07f && angleDiff < 1.1920929e-07f)
		{
			object->clearModelCondition_LocalView(MC_60);
			object->clearModelCondition_LocalView(MC_126);
			object->clearModelCondition_LocalView(MC_125);
			m_locomotorGoalType = NONE;
			return UPDATE_SLEEP_NONE;
		}
		object->setCondition(MC_60);
		if (m_curLocomotor)
		{
			Real turnRate = m_curLocomotor->getMaxTurnRate(object);
			if (angleDiff > turnRate / 2.0f)
				object->setCondition(MC_126);
			else if (angleDiff < -turnRate / 2.0f)
				object->setCondition(MC_125);
		}
		object->setOrientation(m_locomotorGoalData.x);
		return UPDATE_SLEEP_NONE;
	}
	return UPDATE_SLEEP_FOREVER;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1Path@@QAE@XZ=??1Path@@MAE@XZ")
