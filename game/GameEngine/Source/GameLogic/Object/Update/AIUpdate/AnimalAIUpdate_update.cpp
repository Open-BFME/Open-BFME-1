// ?update@AnimalAIUpdate@@UAE?AW4UpdateSleepTime@@XZ
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// AnimalAIUpdate::update, retail 0x002B32A0, 3,352 bytes. BFME only; the body
// follows the BFME 2 reference (AnimalAIUpdate.cpp in inputs/reference/open-bfme-2)
// with this game's offsets and log calls. Identity, receiver and field evidence:
// targets/game/reverse/identity_evidence/002B32A0-animal-update.md.
//
// Four small callees have visible, never inlined bodies here (the two mask and
// filter constructors, Coord3D::GetLengthEstimate and the squared distance):
// retail knew that they keep no address, which decides stack slots and registers.
// class-gate: allow Coord3D the body calls the matched member GetLengthEstimate (0x0015B830) and needs its visible body; the canonical Lib header is a member-less POD
// class-gate: allow GameLogic only the frame counter and findObjectByID are used; same view as the banked attempt
#define _STLP_NO_EXCEPTIONS 1
#include <bitset>
#include <math.h>

struct Coord3D
{
	float x, y, z;
	Coord3D() {}
	Coord3D(const Coord3D &that) { x = that.x; y = that.y; z = that.z; }
	Coord3D &operator=(const Coord3D &that)
	{
		struct Raw { unsigned x, y, z; };
		*(Raw *)this = *(const Raw *)&that;
		return *this;
	}
	void set(const Coord3D *that) { x = that->x; y = that->y; z = that->z; }
	void sub(const Coord3D *that) { x -= that->x; y -= that->y; z -= that->z; }
	void Scale(float scale) { x *= scale; y *= scale; z *= scale; }
	float GetLengthEstimate2D() const;
	float GetLengthEstimate() const;
};

#include "../../../../../../Libraries/Source/string/StringBase.h"
template <> inline const char *StringBase<char>::str() const { return m_data ? m_data->data : ""; }
#include "ascii_string.h"

static __forceinline float estimateLength2D(float a, float b)
{
	if (a > b)
		return a + 0.25f * b;
	return b + 0.25f * a;
}

inline __declspec(noinline) float Coord3D::GetLengthEstimate() const
{
	// Same expression as Coord3D.cpp, so this copy is retail's body too.
	float ax = fabs(x);
	float ay = fabs(y);
	float xy = estimateLength2D(ax, ay);
	float az = fabs(z);
	if (xy > az)
		return estimateLength2D(ax, ay) + 0.25f * az;
	return az + 0.25f * estimateLength2D(ax, ay);
}

__forceinline float Coord3D::GetLengthEstimate2D() const
{
	if (fabs(x) > fabs(y))
		return fabs(x) + 0.25f * fabs(y);
	return fabs(y) + 0.25f * fabs(x);
}

typedef unsigned int ObjectID;

enum UpdateSleepTime
{
	UPDATE_SLEEP_NONE = 1
};

enum CommandSourceType
{
	CMD_FROM_SCRIPT = 1,
	CMD_FROM_AI = 2
};

class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	const AsciiString &getName() const { return m_name; }
	char m_08[0x18];
	AsciiString m_name;
};

template <class T> class OVERRIDE
{
public:
	operator const T *() const
	{
		if (!m_overridable)
			return 0;
		return (const T *)m_overridable->getFinalOverride();
	}
	const T *m_overridable;
};

class Thing
{
public:
	virtual ~Thing();
	const ThingTemplate *getTemplate() const { return m_template; }
	const Coord3D *getUnitDirectionVector2D() const;
	OVERRIDE<ThingTemplate> m_template;
};

class Object : public Thing {};

// The 33-byte planar squared distance at 0x0016E370 keeps its ledger names.
class BfmeSpotCN;
class Gen_0016E370
{
public:
	float bfmeDistanceSquared(const BfmeSpotCN *other) const;
	char gap00[0x38];
	float x, y;
};

inline __declspec(noinline) float Gen_0016E370::bfmeDistanceSquared(const BfmeSpotCN *other) const
{
	const Gen_0016E370 *spot = (const Gen_0016E370 *)other;
	float dx = x - spot->x, dy = y - spot->y;
	return dx * dx + dy * dy;
}

class AICommandInterface
{
public:
	void aiIdle(CommandSourceType source);
	void aiMoveToPosition(const Coord3D *position, CommandSourceType source);
	void aiBfmeCommand2E(Object *object, CommandSourceType source);
};

// 127 slots before the primary interface slot at +0x1FC.
template <int N> class RvaAnimalSlots : public RvaAnimalSlots<N - 1>
{
public:
	virtual void slot(char (*)[N]);
};
template <> class RvaAnimalSlots<0> {};

enum LocomotorSetType
{
	LOCOMOTORSET_NORMAL = 0,
	LOCOMOTORSET_NORMAL_UPGRADED = 1
};

struct AnimalAIUpdateModuleDataView
{
	unsigned char m_beforeFleeRange[0x64];
	int m_fleeRange;
	int m_fleeDistance;
	int m_wanderPercentage;
	int m_maxWanderDistance;
	int m_maxWanderRadius;
	unsigned int m_updateTimer;
};

class RvaAnimalPrimary : public RvaAnimalSlots<127>
{
public:
	virtual bool rva1fc(LocomotorSetType set);
	const AnimalAIUpdateModuleDataView *m_data;
	Object *m_object;
	char gap0c[4];
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
	char gap14[0xc];
};

struct AnimalState
{
	void *m_vtbl;
	int m_id;
};

struct AnimalStateMachine
{
	int getCurrentStateID() const { return m_currentState ? m_currentState->m_id : 999999; }
	char gap00[0x1c];
	AnimalState *m_currentState;
};

class AIUpdateInterface : public RvaAnimalPrimary, public UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update();
	unsigned getCurrentStateID() const;
	AICommandInterface *ai() { return (AICommandInterface *)gap20; }
	char gap20[0x10];
	AnimalStateMachine *m_stateMachine;
	char gap34[0x344 - 0x34];
};

class AnimalAIUpdateDestinationLayer
{
public:
	unsigned char isReachableLayer(const Coord3D *position) const;
	char m_00[8];
	Object *m_object;
};

class AnimalAIUpdate : public AIUpdateInterface
{
public:
	virtual UpdateSleepTime update();
	ObjectID m_scaringObjectID;
	Coord3D m_originalPos;
	unsigned char m_processedOne;
	unsigned char m_returning;
};

enum PathfindLayerEnum
{
	LAYER_GROUND = 0,
	LAYER_WATER = 1
};

class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination(Object *object, const Coord3D *position);
};

class GameLogic
{
public:
	Object *findObjectByID(int id);
	unsigned char m_beforeFrame[0x3c];
	unsigned int m_frame;
};

class PartitionFilter;
class PartitionManager
{
public:
	Object *getClosestObject(const Coord3D *position, float range,
		int measureFrom, PartitionFilter *filters);
};

extern TerrainLogic *TheTerrainLogic;
extern GameLogic *TheGameLogic;
extern PartitionManager *ThePartitionManager;
extern bool Glo012F0239;
unsigned char g_Va012F0238; // the CritterDesync log switch
class CRCParameterCheck;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *sink, const char *format, ...);
extern CRCParameterCheck *TheCRCParameterCheck;
extern int __cdecl GetGameLogicRandomValue(int low, int high, char *file, int line);
extern float __cdecl Sin(float radians);
extern float __cdecl Cos(float radians);
extern "C" void *__cdecl memset(void *, int, unsigned);

template <int N> class BitFlags
{
public:
	enum BogusInitType { kInit = 0 };
	BitFlags(BogusInitType, int);
	BitFlags(BogusInitType, int, int, int, int);
	_STL::bitset<N> m_bits;
};

template <int N> __declspec(noinline) BitFlags<N>::BitFlags(BogusInitType, int a, int b, int c, int d)
{
	m_bits._Unchecked_set((unsigned)a);
	m_bits._Unchecked_set((unsigned)b);
	m_bits._Unchecked_set((unsigned)c);
	m_bits._Unchecked_set((unsigned)d);
}

typedef BitFlags<192> KindOfMaskType;
extern const KindOfMaskType KINDOFMASK_NONE;
// Retail builds this mask through ILT 0x00008D0F, the alternate thunk to the
// one-index BitFlags<192> constructor copy 0x000C4B00, not the canonical
// 0x001C5450. This subclass binds that thunk.
class KindOfMaskTypeAltThunk : public BitFlags<192>
{
public:
	KindOfMaskTypeAltThunk(BogusInitType, int bit);
};
#pragma comment(linker, "/alternatename:??0KindOfMaskTypeAltThunk@@QAE@W4BogusInitType@?$BitFlags@$0MA@@@H@Z=?j_00008d0f@@YAXXZ")

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *link(PartitionFilter *next);
	PartitionFilter *m_next;
};

class Rva0025F2D0KindOfAnyFilter : public PartitionFilter
{
public:
	Rva0025F2D0KindOfAnyFilter(const KindOfMaskType &mask) : m_mask(mask) {}
	virtual bool Allow(const Object &) const;
	KindOfMaskType m_mask;
};

class PartitionFilterRelationship : public PartitionFilter
{
public:
	PartitionFilterRelationship(Object *object, int flags, bool match)
		: m_object(object), m_flags(flags), m_match(match) {}
	virtual ~PartitionFilterRelationship() {}
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;
	Object *m_object;
	int m_flags;
	bool m_match;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	inline __declspec(noinline) PartitionFilterAcceptByKindOf(const KindOfMaskType &mustBeSet,
		const KindOfMaskType &mustBeClear) : m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
	virtual ~PartitionFilterAcceptByKindOf() {}
	virtual bool Allow(const Object &) const;
	KindOfMaskType m_mustBeSet, m_mustBeClear;
};

static inline bool animalCanReach(const AIUpdateInterface *ai, const Coord3D *position)
{
	if (!position)
		return false;
	Object *object = ai->m_object;
	if (TheTerrainLogic->getLayerForDestination(object, position) > LAYER_WATER)
		return false;
	return true;
}

static const char *const kAnimalSource =
	"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate\\AnimalAIUpdate.cpp";

static __forceinline Coord3D *animalPosition(Object *object)
{
	return (Coord3D *)((char *)object + 0x38);
}

static __forceinline ObjectID animalID(Object *object)
{
	return *(ObjectID *)((char *)object + 0x74);
}

// A macro on purpose: the nested getTemplate() call is inlined at the outer
// level only, as in retail.
#define animalDebugName(object) (object)->getTemplate()->getName().str()

UpdateSleepTime AnimalAIUpdate::update()
{
	const AnimalAIUpdateModuleDataView *data = m_data;
	Object *animal = m_object;
	int stateID = m_stateMachine->getCurrentStateID();
	AIUpdateInterface::update();

	if (!m_processedOne)
	{
		m_originalPos = *animalPosition(animal);
		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  m_processedOne false - setting m_originalPos to %g,%g,%g",
				m_originalPos.x, m_originalPos.y,
				m_originalPos.z);
		m_processedOne = 1;
	}

	if (!animalCanReach(this, animalPosition(animal)))
	{
		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  animal %s is in a bad area, return to origin %g,%g,%g.",
				animalDebugName(animal), m_originalPos.x, m_originalPos.y,
				m_originalPos.z);
		ai()->aiIdle(CMD_FROM_AI);
		ai()->aiMoveToPosition(&m_originalPos, CMD_FROM_AI);
		rva1fc(LOCOMOTORSET_NORMAL);
		m_returning = 1;
		return UPDATE_SLEEP_NONE;
	}

	if (m_returning)
	{
		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  m_returning is true - animal %s is checking if we are near origin %g,%g,%g to stop.",
				animalDebugName(animal), m_originalPos.x, m_originalPos.y,
				m_originalPos.z);

		Coord3D delta;
		delta.set(&m_originalPos);
		delta.sub(animalPosition(animal));
		if (delta.GetLengthEstimate2D() < 5.0f)
		{
			if (g_Va012F0238 && TheCRCParameterCheck)
				bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
					"CritterDesync:  animal %s is finished returning to origin.",
					animalDebugName(animal));
			m_returning = 0;
		}
		else
		{
			if (g_Va012F0238 && TheCRCParameterCheck)
				bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
					"CritterDesync:  animal %s is NOT finished returning to origin.",
					animalDebugName(animal));
			return UPDATE_SLEEP_NONE;
		}
	}

	if (TheGameLogic->m_frame % data->m_updateTimer == 0)
	{
		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  animal %s is doing periodic search for enemies.",
				animalDebugName(animal));
		Object *enemy = ThePartitionManager->getClosestObject(animalPosition(animal),
			(float)data->m_fleeRange, 0, PartitionFilterRelationship(animal, 3, false).link(&Rva0025F2D0KindOfAnyFilter(KindOfMaskType(KindOfMaskType::kInit, 8, 9, 10, 11))));
		if (enemy && !(*(unsigned int *)((char *)enemy + 0x344) & 1))
		{
			ObjectID enemyID = animalID(enemy);
			if (enemyID == m_scaringObjectID &&
				(getCurrentStateID() == 20 || getCurrentStateID() == 19))
			{
				if (g_Va012F0238 && TheCRCParameterCheck)
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
						"CritterDesync:  animal %s(%d) sees SAME enemy %s(%d) to be scared of.",
						animalDebugName(animal), animalID(animal), animalDebugName(enemy), enemyID);
			}
			else
			{
				if (g_Va012F0238 && TheCRCParameterCheck)
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
						"CritterDesync:  animal %s(%d) found NEW enemy %s(%d) to be scared of RUNAWAYPANIC.",
						animalDebugName(animal), animalID(animal), animalDebugName(enemy), enemyID);
				*(float *)((char *)animal + 0x18c) = (float)data->m_fleeDistance;
				ai()->aiBfmeCommand2E(TheGameLogic->findObjectByID(*(int *)((char *)enemy + 0x74)), CMD_FROM_SCRIPT);
				m_scaringObjectID = animalID(enemy);
			}
			if (g_Va012F0238 && TheCRCParameterCheck)
				bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
					"CritterDesync:  animal %s(%d) blah-1",
					animalDebugName(animal), animalID(animal));
			return UPDATE_SLEEP_NONE;
		}
	}

	if (stateID != 0)
	{
		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  animal %s(%d) is not idle, sleep.",
				animalDebugName(animal), animalID(animal));
		return UPDATE_SLEEP_NONE;
	}
	m_scaringObjectID = 0;
	if (GetGameLogicRandomValue(0, 100, (char *)kAnimalSource, 0x98)
		< data->m_wanderPercentage)
	{
		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  animal %s(%d) dice roll suceeded for wanderpercentage",
				animalDebugName(animal), animalID(animal));
		Object *emitter = ThePartitionManager->getClosestObject(animalPosition(animal),
			(float)data->m_fleeRange, 1, &PartitionFilterAcceptByKindOf(KindOfMaskTypeAltThunk(KindOfMaskType::kInit, 0x91), KINDOFMASK_NONE));
		rva1fc(LOCOMOTORSET_NORMAL);
		if (emitter)
		{
			if (g_Va012F0238 && TheCRCParameterCheck)
				bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
					"CritterDesync:  animal %s(%d) EMITTER CASE",
					animalDebugName(animal), animalID(animal));
			if (((const Gen_0016E370*)animal)->bfmeDistanceSquared((const BfmeSpotCN*)emitter) > (float)(data->m_maxWanderRadius * data->m_maxWanderRadius))
			{
				if (g_Va012F0238 && TheCRCParameterCheck)
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
						"CritterDesync:  animal %s(%d) moving to emitter at %g,%g,%g",
						animalDebugName(animal), animalID(animal),
						animalPosition(emitter)->x, animalPosition(emitter)->y,
						animalPosition(emitter)->z);
				ai()->aiMoveToPosition(animalPosition(emitter), CMD_FROM_AI);
			}
			else
			{
				if (g_Va012F0238 && TheCRCParameterCheck)
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
						"CritterDesync:  animal %s(%d) wander to random location",
						animalDebugName(animal), animalID(animal));
				animal->getUnitDirectionVector2D();
				Coord3D destination = *animal->getUnitDirectionVector2D();
				float angle = (float)GetGameLogicRandomValue(-15, 15, (char *)kAnimalSource, 0xba);
				destination.x += Cos(angle);
				destination.y += Sin(angle);
				float distance = (float)GetGameLogicRandomValue(0,
					data->m_maxWanderDistance, (char *)kAnimalSource, 0xbd);
				destination.Scale(distance);
				destination.x += animalPosition(animal)->x;
				destination.y += animalPosition(animal)->y;
				if (((AnimalAIUpdateDestinationLayer *)this)->isReachableLayer(&destination))
				{
					if (g_Va012F0238)
					{
						if (TheCRCParameterCheck)
							bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
								"CritterDesync:  animal %s(%d) wandering to dest %g,%g,%g",
								animalDebugName(animal), animalID(animal),
								destination.x, destination.y, destination.z);
						Glo012F0239 = true;
					}
					ai()->aiMoveToPosition(&destination, CMD_FROM_AI);
					Glo012F0239 = false;
				}
				else
				{
					if (g_Va012F0238 && TheCRCParameterCheck)
						bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
							"CritterDesync:  animal %s(%d) CANNOT wander to dest %g,%g,%g",
							animalDebugName(animal), animalID(animal),
							destination.x, destination.y, destination.z);
				}
			}
		}
		else
		{
			if (g_Va012F0238 && TheCRCParameterCheck)
				bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
					"CritterDesync:  animal %s(%d) NO EMITTER CASE",
					animalDebugName(animal), animalID(animal));
			bool tooFar;
			{
				Coord3D delta;
				delta.set(&m_originalPos);
				delta.sub(animalPosition(animal));
				tooFar = delta.GetLengthEstimate() > (float)data->m_maxWanderRadius;
			}
			if (tooFar)
			{
				if (g_Va012F0238 && TheCRCParameterCheck)
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
						"CritterDesync:  animal %s(%d) returning to m_originalPos %g,%g,%g",
						animalDebugName(animal), animalID(animal),
						m_originalPos.x, m_originalPos.y,
						m_originalPos.z);
				ai()->aiMoveToPosition(&m_originalPos, CMD_FROM_AI);
			}
			else
			{
				if (g_Va012F0238 && TheCRCParameterCheck)
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
						"CritterDesync:  animal %s(%d) wandering to random spot",
						animalDebugName(animal), animalID(animal));
				animal->getUnitDirectionVector2D();
				Coord3D destination = *animal->getUnitDirectionVector2D();
				float angle = (float)GetGameLogicRandomValue(-15, 15, (char *)kAnimalSource, 0xf2);
				destination.x += Cos(angle);
				destination.y += Sin(angle);
				float distance = (float)GetGameLogicRandomValue(0,
					data->m_maxWanderDistance, (char *)kAnimalSource, 0xf5);
				destination.Scale(distance);
				destination.x += animalPosition(animal)->x;
				destination.y += animalPosition(animal)->y;
				if (((AnimalAIUpdateDestinationLayer *)this)->isReachableLayer(&destination))
				{
					if (g_Va012F0238 && TheCRCParameterCheck)
						bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
							"CritterDesync:  animal %s(%d) wandering to %g,%g,%g",
							animalDebugName(animal), animalID(animal),
							destination.x, destination.y, destination.z);
					ai()->aiMoveToPosition(&destination, CMD_FROM_AI);
				}
				else
				{
					if (g_Va012F0238 && TheCRCParameterCheck)
						bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
							"CritterDesync:  animal %s(%d) CANNOT wander to %g,%g,%g",
							animalDebugName(animal), animalID(animal),
							destination.x, destination.y, destination.z);
				}
			}
		}
	}
	else
	{
		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  animal %s(%d) dice roll failed.",
				animalDebugName(animal), animalID(animal));
	}

	if (g_Va012F0238 && TheCRCParameterCheck)
		bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
			"CritterDesync:  animal %s(%d) finished update.", animalDebugName(animal), animalID(animal));

	return UPDATE_SLEEP_NONE;
}
