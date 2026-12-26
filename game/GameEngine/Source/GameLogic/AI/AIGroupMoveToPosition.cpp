// cl: /DNDEBUG /MD /EHsc /DWIN32 /D_STLP_USE_STATIC_LIB /D__PLACEMENT_VEC_NEW_INLINE
// stlport
//
// AIGroup::groupMoveToPosition, retail RVA 0x00159AD0 (1101 bytes), under the name
// its callers already use: applyPacket of the 0x0015A190 owner. The thunk table
// contradicts the plain Zero Hour name.
// Orders a group to move: a click inside the group tightens it, a formation move
// is tried next, otherwise members are sorted by distance and each gets its own
// destination plus a stealth mood delay. Follows the BFME 2 donor and Zero Hour.
// The real std::list walk and the bitset kind test fix the register choice.

#include <math.h>
#include <list>
#include <bitset>
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/Coord2D.h"
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Source/GameLogic/command_source_type.h"
#include "../../../Include/Common/NameKeyType.h"
#include "../../../Include/Common/Enums/IterOrderType.h"
#include "../../../Include/Common/Enums/KindOfType.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);		// ILT 0x0003ADD7
};

extern NameKeyGenerator *TheNameKeyGenerator;			// 0x012ED600


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	virtual ~Overridable();

	const Overridable *getFinalOverride(void) const;	// ILT 0x000022BB

	Overridable *m_nextOverride;				// +0x04
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	const Overridable *resolveOverride() const { return m_nextOverride ? m_nextOverride->getFinalOverride() : this; }
	bool isKindOf(KindOfType t) const { return (*(const _STL::bitset<96> *)m_kindof)[t]; }

	unsigned char m_unreconstructed_08[0xC8 - 0x08];
	unsigned int m_kindof[4];				// +0xC8
};


class Object;
class Module;
class StealthUpdateModuleData { public: unsigned char m_pad00[8]; UnsignedInt m_stealthDelay; };
class StealthUpdate
{
public:
	UnsignedInt getStealthDelay() const { return m_moduleData->m_stealthDelay; }
	unsigned char m_pad00[4];
	StealthUpdateModuleData *m_moduleData;
};
class AICommandInterface
{
public:
	void aiMoveToPosition(const Coord3D *pos, CommandSourceType source);
	void aiBfmeCommand35(const Coord3D *pos, CommandSourceType source);
	void aiBfmeCommand42(Object *object, CommandSourceType source);
	void *m_vtable;
};
class LocomotorSet {};
template <int N> class BfmeVirtualSlots : public BfmeVirtualSlots<N - 1> { public: virtual void slot(char (*)[N]) = 0; };
template <> class BfmeVirtualSlots<0> {};
class AIUpdateModuleData { public: unsigned char m_pad00[0x20]; UnsignedInt m_autoAcquireEnemiesWhenIdle; };
class Rva0026FA40StoreAndClear { public: void storeAndClear(unsigned int value); };
class AIUpdateInterface : public BfmeVirtualSlots<123>
{
public:
	virtual Bool isDoingGroundMovement() const = 0;
	void ignoreObstacle(const Object *object);
	const AIUpdateModuleData *getData() const { return m_moduleData; }
	Bool canAutoAcquire() const { return getData()->m_autoAcquireEnemiesWhenIdle != 0; }
	Bool canAutoAcquireWhileStealthed_LocalView() const { return (m_moduleData->m_autoAcquireEnemiesWhenIdle & 2) != 0; }
	void setNextMoodCheckTime_LocalView(UnsignedInt frame) { ((Rva0026FA40StoreAndClear *)this)->storeAndClear(frame); }
	const LocomotorSet &getLocomotorSet() const { return m_locomotorSet; }
	AICommandInterface *getCommands() { return &m_commands; }
	AIUpdateModuleData *m_moduleData;
	unsigned char m_pad08[0x20 - 8];
	AICommandInterface m_commands;			// +0x20
	unsigned char m_pad24[0x1a8 - 0x24];
	LocomotorSet m_locomotorSet;			// +0x1A8
};
enum ObjectStatusBit { OBJECT_STATUS_STEALTHED = 15, OBJECT_STATUS_DETECTED = 17, OBJECT_STATUS_CAN_STEALTH = 18 };
enum DisabledType { DISABLED_HELD = 3 };
class Object
{
public:
	virtual ~Object();
	const ThingTemplate *getTemplate(void) const
	{
		if (!m_template) return 0;
		return (const ThingTemplate *)m_template->resolveOverride();
	}
	bool isKindOf(KindOfType t) const { return getTemplate()->isKindOf(t); }
	AIUpdateInterface *getAI() const { return m_ai; }
	const Coord3D *getPosition() const { return &m_position; }
	unsigned char getDisabledMask() const { return *(const unsigned char *)&m_disabledMask; }
	Bool testStatus(Int bit) const { return ((const _STL::bitset<64> *)&m_statusBits)->test(bit); }
	Bool isStatusSet(Int bit) const { return (*(const _STL::bitset<64> *)&m_statusBits)[bit]; }
	Real getBoundingCircleRadius() const { return m_boundingCircleRadius; }
	UnsignedInt getFormationID() const { return m_formationID; }
	void getFormationOffset(Coord2D *offset) const { *offset = m_formationOffset; }
	void setFormationID(UnsignedInt id) { m_formationID = id; }
	StealthUpdate *findUpdateModule(NameKeyType key) const { return (StealthUpdate *)findModule(key); }
protected:
	Module *findModule(NameKeyType key) const;
public:
	const ThingTemplate *m_template;
	unsigned char m_pad08[0x38 - 8];
	Coord3D m_position;
	unsigned char m_pad44[0x90 - 0x44];
	UnsignedInt m_statusBits;				// +0x90
	unsigned char m_pad94[0xbc - 0x94];
	Real m_boundingCircleRadius;			// +0xBC
	unsigned char m_padc0[0x1a4 - 0xc0];
	UnsignedInt m_disabledMask;
	unsigned char m_pad1a8[0x204 - 0x1a8];
	AIUpdateInterface *m_ai;
	unsigned char m_pad208[0x31c - 0x208];
	UnsignedInt m_formationID;
	Coord2D m_formationOffset;				// +0x320
};
class SimpleObjectIterator
{
public:
	SimpleObjectIterator();
	virtual ~SimpleObjectIterator();
	virtual Object *first();
	virtual Object *next();
	void insert(Object *obj, float numeric);
	void sort(IterOrderType order);
private:
	char m_pad04[12];
};
class TerrainLogic
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual Real getLayerHeight(Real x, Real y, PathfindLayerEnum layer, Coord3D *normal, Bool clip) const;
	PathfindLayerEnum getLayerForDestination(Object *object, const Coord3D *position);
};
extern TerrainLogic *TheTerrainLogic;
extern void j_000294e2();
extern "C" void __identifier("?adjustDestination@Pathfinder@@QAE_NPAVObject@@ABVLocomotorSet@@PAVCoord3D@@PBV4@@Z")(void);
class Pathfinder
{
public:
	void removeGoal003E3D20(Object *obj);
	// The matched definition keys Coord3D as a class, this file as a struct.
	bool adjustDestination(Object *object, const LocomotorSet &locomotorSet, Coord3D *destination, const Coord3D *groupDestination)
	{
		typedef bool (Pathfinder::*Call)(Object *, const LocomotorSet &, Coord3D *, const Coord3D *);
		union { void (*raw)(); Call member; } call;
		call.raw = __identifier("?adjustDestination@Pathfinder@@QAE_NPAVObject@@ABVLocomotorSet@@PAVCoord3D@@PBV4@@Z");
		return (this->*call.member)(object, locomotorSet, destination, groupDestination);
	}
};
class TAiData { public: unsigned char m_pad00[0xb9]; Bool m_useFormations; };
class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }
	TAiData *getAiData() { return m_aiData; }
private:
	unsigned char m_pad00[0x0c];
	Pathfinder *m_pathfinder;
	unsigned char m_pad10[4];
	TAiData *m_aiData;
};
extern AI *TheAI;
class GlobalData { public: unsigned char m_pad00[0xbfc]; Real m_groupMoveClickToGatherFactor; };
extern GlobalData *TheWritableGlobalData;
class GameLogic { public: UnsignedInt getFrame() const { return m_frame; } unsigned char m_pad00[0x3c]; UnsignedInt m_frame; };
extern GameLogic *TheGameLogic;
class BfmeSubjectZZ;
class BfmeOwnerZZ { public: char bfmeScanZZ(BfmeSubjectZZ *subject); };
void ScaleRect2D(Coord2D *tl, Coord2D *br, Real scaleFactor);
bool Coord3DInsideRect2D(const Coord3D *inputPoint, const Coord2D *tl, const Coord2D *br);
int GetGameLogicRandomValue(int lo, int hi, char *file, int line);
typedef std::list<Object *>::iterator BfmeMemberListIterator;
struct Rva0015A190Packet
{
	const Coord3D *m_pos;
	bool m_addWaypoint;
	unsigned char m_pad05[3];
	Object *m_ignoreObstacle;
	Object *m_target;
};
class AIGroup
{
public:
	bool getMinMaxAndCenter(Coord2D *min, Coord2D *max, Coord3D *center);
	bool tryGroupSpecial(const Coord3D *pos, int a, int b, int c, int d);
	void groupTightenToPosition(const Coord3D *pos, bool addWaypoint, CommandSourceType source);
	void computeIndividualDestination(Coord3D *dest, const Coord3D *groupDest, Object *obj, const Coord3D *center, unsigned char isFormation);
private:
	void recompute(void);
	friend class Rva0015A190Owner;
	char m_pad00[4];
	mutable std::list<Object *> m_memberList;
	UnsignedInt m_memberListSize;
	Real m_speed;
	bool m_dirty;
};
class Rva0015A190Owner : public AIGroup
{
public:
	void applyPacket(Rva0015A190Packet *params, int cmdSource);
private:
	bool removeInvalidObjectsFromGroup(Rva0015A190Packet *params) { return ((BfmeOwnerZZ *)this)->bfmeScanZZ((BfmeSubjectZZ *)params) != 0; }
	UnsignedInt size() const { return m_memberList.size(); }
};

// The two callees below are matched in their own files. Their bodies are visible
// here because retail knows that neither keeps the address of `center`.
// Coord2D with Zero Hour's inline length() and normalize().
struct Offset2D : public Coord2D
{
	Real length() const { return (Real)sqrt(x * x + y * y); }
	void normalize() { Real len = length(); if (len != 0.0f) { x /= len; y /= len; } }
};

inline __declspec(noinline) bool AIGroup::getMinMaxAndCenter( Coord2D *minimumBounds,
	Coord2D *maximumBounds, Coord3D *groupCenter )
{
	Int count = 0;
	minimumBounds->x = 1e10f;
	maximumBounds->x = -1e10f;
	minimumBounds->y = 1e10f;
	maximumBounds->y = -1e10f;
	groupCenter->x = 0.0f;
	groupCenter->y = 0.0f;
	groupCenter->z = 0.0f;

	std::list<Object *>::iterator i;
	UnsignedInt id = 0;
	for( i = m_memberList.begin(); i != m_memberList.end(); ++i )
	{
		if( (*i)->getDisabledMask() & 8 )
		{
			continue; // don't bother counting riders in the center calculation.
		}
		AIUpdateInterface *ai = (*i)->getAI();
		if (ai)
		{
			const Coord3D *objPos = (*i)->getPosition();
			groupCenter->x += objPos->x;
			groupCenter->y += objPos->y;
			groupCenter->z += objPos->z;

			//Calculate the bounding coordinates of all units
			minimumBounds->x = minimumBounds->x > objPos->x ? objPos->x : minimumBounds->x;
			maximumBounds->x = maximumBounds->x < objPos->x ? objPos->x : maximumBounds->x;
			minimumBounds->y = minimumBounds->y > objPos->y ? objPos->y : minimumBounds->y;
			maximumBounds->y = maximumBounds->y < objPos->y ? objPos->y : maximumBounds->y;
			UnsignedInt curID = (*i)->getFormationID() ;
			if (count==0) {
				id = curID;
			} else {
				if (id == 0) {
					id = 0;
				}
			}

			count++;
		}
	}

	Real oneOverCount = 1.0f / count;
	groupCenter->x *= oneOverCount;
	groupCenter->y *= oneOverCount;
	groupCenter->z *= oneOverCount;
	Bool isFormation = (id != 0);
	if (count < 2) isFormation = false;
	return isFormation;
}

inline __declspec(noinline) void AIGroup::computeIndividualDestination(Coord3D *individualDestination, const Coord3D *groupDestination,
	Object *object, const Coord3D *groupCenter, unsigned char isFormation)
{
	const unsigned int templateFlags = object->getTemplate()->m_kindof[3];
	PathfindLayerEnum destinationLayer =
		TheTerrainLogic->getLayerForDestination(object, groupDestination);
	if ((templateFlags & 0x1000) != 0 && destinationLayer != LAYER_GROUND)
	{
		*individualDestination = *groupDestination;
		return;
	}

	Offset2D groupOffset;
	const Coord3D *objectPosition = object->getPosition();
	if (isFormation)
	{
		object->getFormationOffset(&groupOffset);
	}
	else
	{
		groupOffset.x = objectPosition->x - groupCenter->x;
		groupOffset.y = objectPosition->y - groupCenter->y;
	}

	Real offsetLength = groupOffset.length();
	Real maxOffsetLength = 6.0f * object->getBoundingCircleRadius();
	if (offsetLength > maxOffsetLength)
		offsetLength = maxOffsetLength;
	groupOffset.normalize();
	groupOffset.x *= offsetLength;
	groupOffset.y *= offsetLength;

	individualDestination->x = groupDestination->x + groupOffset.x;
	individualDestination->y = groupDestination->y + groupOffset.y;
	individualDestination->z = TheTerrainLogic->getLayerHeight(
		individualDestination->x, individualDestination->y, destinationLayer, 0, true);

	AIUpdateInterface *aiUpdate = object->getAI();
	if (aiUpdate && aiUpdate->isDoingGroundMovement())
	{
		unsigned char destinationAdjusted;
		if (isFormation)
			destinationAdjusted = TheAI->pathfinder()->adjustDestination(object,
				aiUpdate->getLocomotorSet(), individualDestination, 0);
		else
			destinationAdjusted = TheAI->pathfinder()->adjustDestination(object,
				aiUpdate->getLocomotorSet(), individualDestination, groupDestination);
		if (!destinationAdjusted)
			*individualDestination = *groupDestination;
		{
			// Retail routes this call through the ILT thunk at 0x000294E2.
			typedef void (Pathfinder::*Fn)(Object *, const Coord3D *, int,
				const char *, int);
			union { void (*fn)(); Fn call; } u = { j_000294e2 };
			(TheAI->pathfinder()->*u.call)(object, individualDestination, 1,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIGroup.cpp", 0x233);
		}
	}
}

void Rva0015A190Owner::applyPacket(Rva0015A190Packet *params, int cmdSource)
{
	Coord3D center;
	Coord2D min;
	Coord2D max;
	Coord3D dest;
	Bool tightenGroup = false;

	getMinMaxAndCenter(&min, &max, &center);
	Bool isFormation = false;
	if (m_dirty)
		recompute();

	if (params->m_target == 0 && cmdSource == CMD_FROM_PLAYER && TheWritableGlobalData->m_groupMoveClickToGatherFactor > 0.0f)
	{
		ScaleRect2D(&min, &max, TheWritableGlobalData->m_groupMoveClickToGatherFactor);
		if (Coord3DInsideRect2D(params->m_pos, &min, &max))
			tightenGroup = true;
	}

	if ((Real)size() > 1.0f && !tightenGroup && !params->m_addWaypoint && params->m_target == 0
		&& cmdSource == CMD_FROM_PLAYER && TheAI->getAiData()->m_useFormations)
	{
		if (tryGroupSpecial(params->m_pos, 0, 0, (int)params->m_ignoreObstacle, 1))
			return;
	}

	if (!removeInvalidObjectsFromGroup(params))
		return;

	BfmeMemberListIterator i = m_memberList.begin();
	if (tightenGroup)
	{
		for (i = m_memberList.begin(); i != m_memberList.end(); ++i)
		{
			if ((*i)->getAI() && !(*i)->getAI()->isDoingGroundMovement())
				tightenGroup = false;
		}
	}

	if (tightenGroup && !params->m_addWaypoint)
	{
		{
			Int dx = (Int)((max.x - min.x) / 10.0f);
			Int dy = (Int)((max.x - min.x) / 10.0f);
			Int cells = dx * dy;
			if (cells < 2000)
			{
				groupTightenToPosition(params->m_pos, false, (CommandSourceType)cmdSource);
				return;
			}
		}
	}

	SimpleObjectIterator *iter = new SimpleObjectIterator;
	for (i = m_memberList.begin(); i != m_memberList.end(); ++i)
	{
		Real dx, dy;
		Object *obj = *i;
		if (obj->getDisabledMask() & 8)
			continue;
		if (obj->isKindOf(KINDOF_IMMOBILE))
			continue;
		if (obj->getAI() == 0)
			continue;
		Coord3D unitPos;
		unitPos.x = obj->getPosition()->x;
		unitPos.y = obj->getPosition()->y;
		TheAI->pathfinder()->removeGoal003E3D20(obj);
		dx = unitPos.x - params->m_pos->x;
		dy = unitPos.y - params->m_pos->y;
		iter->insert(*i, dx * dx + dy * dy);
	}
	iter->sort(ITER_SORTED_NEAR_TO_FAR);

	Coord3D goalPos;
	Bool firstUnit = true;
	Object *theUnit;
	for (theUnit = iter->first(); theUnit; theUnit = iter->next())
	{
		Coord3D goalPos;
		goalPos.x = params->m_pos->x;
		goalPos.y = params->m_pos->y;
		goalPos.z = params->m_pos->z;
		AIUpdateInterface *ai = theUnit->getAI();
		theUnit->setFormationID(0);
		if (firstUnit)
		{
			center = *theUnit->getPosition();
			firstUnit = false;
		}
		computeIndividualDestination(&dest, &goalPos, theUnit, &center, false);

		if (cmdSource == CMD_FROM_PLAYER && theUnit->isStatusSet(OBJECT_STATUS_CAN_STEALTH) && ai->canAutoAcquire())
		{
			if (!theUnit->testStatus(OBJECT_STATUS_STEALTHED) && !theUnit->testStatus(OBJECT_STATUS_DETECTED))
			{
				if (ai->canAutoAcquireWhileStealthed_LocalView() == false)
				{
					static NameKeyType key_StealthUpdate = TheNameKeyGenerator->nameToKey("StealthUpdate");
					StealthUpdate *stealth = theUnit->findUpdateModule(key_StealthUpdate);
					if (stealth)
					{
						UnsignedInt stealthFrames = stealth->getStealthDelay();
						UnsignedInt randomFrames = GetGameLogicRandomValue(0, 5, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIGroup.cpp", 0x7f4);
						ai->setNextMoodCheckTime_LocalView(TheGameLogic->getFrame() + stealthFrames + randomFrames);
					}
				}
			}
		}

		if (params->m_ignoreObstacle)
			ai->ignoreObstacle(params->m_ignoreObstacle);
		if (params->m_target)
			ai->getCommands()->aiBfmeCommand42(params->m_target, (CommandSourceType)cmdSource);
		else if (params->m_addWaypoint)
			ai->getCommands()->aiBfmeCommand35(&dest, (CommandSourceType)cmdSource);
		else
			ai->getCommands()->aiMoveToPosition(&dest, (CommandSourceType)cmdSource);
	}

	delete iter;
}
