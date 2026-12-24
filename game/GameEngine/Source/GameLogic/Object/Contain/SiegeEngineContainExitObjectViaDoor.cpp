// cl: /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /MD /EHsc /O2 /Ob2 /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath
// stlport
// Retail 0x0022C560: 1,253 bytes; ExitInterface slot 2 of SiegeEngineContain, so
// `this` is the module + 0x30. Identity:
// targets/game/reverse/identity_evidence/0022c560-siegeenginecontain-exitobjectviadoor.md
// The statements follow the BFME 2 donor (Contain/SiegeEngineContainXfer.cpp).
//
// The path vectors of the two branches share one stack slot with the difference
// vector. VC7.1 does that only when it can see that no callee keeps the
// vector's address: the STLport members stay plain template bodies, and the
// matched aiBfmeCommand9FollowPath body is repeated here.
#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include "vector3.h"
#include "matrix3d.h"
#include "Lib/BaseType.h"
#include "ascii_string.h"
#include <bitset>
#include <vector>
#include <stdlib.h>
#include <string.h>

#include "../../../../Include/Common/ScalarTypes.h"

#include "../../../../Include/Common/Enums/ExitDoorType.h"

#include "../../command_source_type.h"

enum KindOfType
{
	KINDOF_RVA0022C560_138 = 0x8a
};

#include "../../../../Include/Common/Enums/PathfindLayerEnum.h"

enum ModelConditionFlagType
{
	MODELCONDITION_DOOR_1_OPENING = 21,
	MODELCONDITION_DOOR_1_CLOSING = 22
};

class Object;
class LocomotorSet;

template <int N>
class Rva0022C560VirtualSlots : public Rva0022C560VirtualSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class Rva0022C560VirtualSlots<0>
{
};

class ContainView0022C560 : public Rva0022C560VirtualSlots<36>
{
public:
	virtual void removeFromContain(Object *object, Bool exposeStealthUnits) = 0;
};

template <int N>
class Rva0022C560AISlots : public Rva0022C560AISlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class Rva0022C560AISlots<0>
{
};

class AIUpdateInterface : public Rva0022C560AISlots<96>
{
public:
	void ignoreObstacle(const Object *object);

	void setIgnoreCollisionsUntil(UnsignedInt frame) { *(UnsignedInt *)((char *)this + 0x178) = frame; }
	class AICommandInterface *getCommands() { return (class AICommandInterface *)((char *)this + 0x20); }
	const LocomotorSet &getLocomotorSet() const
	{
		return *(const LocomotorSet *)((const char *)this + 0x1A8);
	}
};

struct AICommandParms
{
	int m_cmd;
	CommandSourceType m_cmdSource;
	Coord3D m_pos;
	Object *m_obj;
	Object *m_otherObj;
	const void *m_team;
	std::vector<Coord3D> m_coords;
	char m_rest[0x9c - 0x2c];
	AICommandParms(int commandType, CommandSourceType commandSource);
};
class AICommandInterface
{
public:
	virtual void aiDoCommand(const AICommandParms *parms) = 0;
	void aiBfmeCommand9FollowPath(const std::vector<Coord3D> *path,
		Object *ignoreObject, CommandSourceType commandSource);
	void aiHunt(CommandSourceType commandSource);
	void aiIdle(CommandSourceType commandSource);
};

__declspec(noinline) inline void AICommandInterface::aiBfmeCommand9FollowPath(const std::vector<Coord3D> *path, Object *ignoreObject, CommandSourceType commandSource)
{
	AICommandParms parms(9, commandSource);
	parms.m_coords = *path;
	parms.m_obj = ignoreObject;
	aiDoCommand(&parms);
}
class Thing
{
public:
	void setPosition(const Coord3D *position);
	void setOrientation(Real angle);
	Bool isKindOf(KindOfType kind) const;
	const Coord3D *getUnitDirectionVector2D() const;
};

class Module;
class Player { public: char m_pad[0x2c]; int m_playerType; };
class BfmeGeometryInfo { public: float boxMajorRadius() const; };
#include "../../../../Include/Common/NameKeyType.h"
class NameKeyGenerator { public: NameKeyType nameToKey(const char *name); };
extern NameKeyGenerator *TheNameKeyGenerator;
class Rva00266340 { public: bool is() const; };
class Rva2225E0Filter { public: bool accepts(Object *object, Player *player); };
class BfmePosTP;
class BfmeHostTP { public: void bfmeSetPositionTP(const BfmePosTP *position, bool flag); };
class BfmeThing941F { public: void bfmeTwo941F(void *transform); };
class ConditionBits0022C560 {
    std::bitset<320> bits;
public:
    bool test(int n) const { return bits.test(n); }
    void set(int n) { bits.set(n); }
    void reset(int n) { bits.reset(n); }
};
class Object : public Thing
{
public:
	Bool getSingleLogicalBonePosition(const char *boneName,
		Coord3D *position, Matrix3D *transform) const;
	Module *findModule(NameKeyType key) const;
	Player *getControllingPlayer() const;
	void setLayer(PathfindLayerEnum layer);
	void notifyModelConditionChanged();

	const Coord3D *getPosition() const
	{
		return (const Coord3D *)((const char *)this + 0x38);
	}

	AIUpdateInterface *getAI() const
	{
		return *(AIUpdateInterface **)((const char *)this + 0x204);
	}

	Real getOrientation() const { return *(const Real *)((const char *)this + 0x44); }

	__forceinline void clearModelConditionState(int c)
	{
		if (m_conditionFlags.test(c))
		{
			m_conditionFlags.reset(c);
			notifyModelConditionChanged();
		}
	}

private:
	char m_padding[0x110];
	ConditionBits0022C560 m_conditionFlags;
};

 // ILT to 003EAC80; thiscall Object/set/destination; ret12.
class Pathfinder
{
public:
	void addObjectToPathfindMap(Object *object);
	void rva003E3F70(Object *object);
	void removeGoal(Object *object);
	Bool rva003E9D80(Object *object, const Coord3D *position);
	void updateGoal003E9720(Object *object, const Coord3D *position,
		PathfindLayerEnum layer, const char *file, Int line);
	Real getLayerHeight(PathfindLayerEnum layer, const Coord3D *position, Coord3D *normal);
	Bool adjustToPossibleDestination(Object *object,
        const LocomotorSet &locomotorSet, Coord3D *destination);
};

class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination(Object *object,
		const Coord3D *position);
};

class AI
{
public:
	char m_padding[0x0C];
	Pathfinder *m_pathfinder;

	Pathfinder *pathfinder() const
	{
		return m_pathfinder;
	}
};

class Rva0022C560GameLogic
{
public:
	char m_padding[0x3C];
	UnsignedInt m_frame;
};

class SiegeEngineContainData0022C560
{
public:
	char m_padding[0x224];
	Rva2225E0Filter m_filter;
	char m_padding225[3];
	Int m_count;
};

class OpenContain
{
public:
	virtual void exitObjectViaDoor(Object *exitObject, ExitDoorType exitDoor);
};

class SiegeEngineContain : public OpenContain
{
public:
	virtual void exitObjectViaDoor(Object *exitObject, ExitDoorType exitDoor);

	void removeFromContain(Object *object)
	{
		ContainView0022C560 *contain = (ContainView0022C560 *)((char *)this - 0x10);
		contain->removeFromContain(object, false);
	}
	SiegeEngineContainData0022C560 *getData() const { return *(SiegeEngineContainData0022C560 **)((const char *)this - 0x2C); }
	Object *getObject() const { return *(Object **)((const char *)this - 0x28); }
	bool isExitClosed() const { return *(const bool *)((const char *)this + 0xBC); }
};

class GameLogic;
extern AI *TheAI;
extern TerrainLogic *TheTerrainLogic;
extern GameLogic *TheGameLogic;
static inline Rva0022C560GameLogic *TheBfmeGameLogicView() { return (Rva0022C560GameLogic *)TheGameLogic; }

void SiegeEngineContain::exitObjectViaDoor(Object *exitObj, ExitDoorType exitDoor)
{
	if (isExitClosed())
		return;
	static NameKeyType key = TheNameKeyGenerator->nameToKey("SiegeDeploySpecialPower");
	Rva00266340 *deploy = (Rva00266340 *)getObject()->findModule(key);
	Object *me = getObject();
	SiegeEngineContainData0022C560 *data = getData();
	if (data->m_filter.accepts(exitObj, me->getControllingPlayer()) && data->m_count > 0)
	{
		removeFromContain(exitObj);
		Coord3D pos;
		pos.x = exitObj->getPosition()->x;
		pos.y = exitObj->getPosition()->y;
		pos.z = exitObj->getPosition()->z;
		{
			Coord3D diff;
			diff.x = pos.x - me->getPosition()->x;
			diff.y = pos.y - me->getPosition()->y;
			diff.z = pos.z - me->getPosition()->z;
			diff.normalize();
			float dx = diff.x * 50.0f, dy = diff.y * 50.0f;
			pos.x += dx;
			pos.y += dy;
			pos.z = 0;
		}
		AIUpdateInterface *ai = exitObj->getAI();
		TheAI->pathfinder()->addObjectToPathfindMap(exitObj);
		if (ai)
		{
			ai->ignoreObstacle(0);
			ai->setIgnoreCollisionsUntil(TheBfmeGameLogicView()->m_frame + 5);
			TheAI->pathfinder()->adjustToPossibleDestination(exitObj, ai->getLocomotorSet(), &pos);
			std::vector<Coord3D> path;
			path.push_back(pos);
			path.push_back(pos);
			ai->getCommands()->aiBfmeCommand9FollowPath(&path, me, CMD_FROM_AI);
			TheAI->pathfinder()->updateGoal003E9720(exitObj, &pos, TheTerrainLogic->getLayerForDestination(exitObj, &pos), "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\SiegeEngineContain.cpp", 0xD2);
		}
	}
	else if (deploy && deploy->is())
	{
		removeFromContain(exitObj);
		Object *me = getObject();
		Coord3D pos;
		if (me->isKindOf(KINDOF_RVA0022C560_138))
		{
			Matrix3D transform;
			me->getSingleLogicalBonePosition("Ladder04", &pos, &transform);
			exitObj->clearModelConditionState(95);
			((BfmeThing941F *)exitObj)->bfmeTwo941F(&transform);
			exitObj->setLayer((PathfindLayerEnum)17);
			AIUpdateInterface *ai = exitObj->getAI();
			TheAI->pathfinder()->addObjectToPathfindMap(exitObj);
			if (ai)
			{
				if (exitObj->getControllingPlayer()->m_playerType == 1)
				{
					ai->ignoreObstacle(0);
					ai->getCommands()->aiHunt(CMD_FROM_AI);
				}
				else
					ai->getCommands()->aiIdle(CMD_FROM_AI);
			}
		}
		else
		{
			Coord3D dest;
			{
				pos = *me->getPosition();
				Coord3D direction;
				const Coord3D *heading = me->getUnitDirectionVector2D();
				direction.x = heading->x;
				direction.y = heading->y;
				direction.z = heading->z;
				double radius = ((BfmeGeometryInfo *)((char *)me + 0xac))->boxMajorRadius();
				pos.x += direction.x * radius;
				pos.y += direction.y * radius;
				pos.z = TheAI->pathfinder()->getLayerHeight((PathfindLayerEnum)17, &pos, 0);
				dest = pos;
				pos.x += direction.x * 20.0f;
				pos.y += direction.y * 20.0f;
				dest.x += direction.x * 40.0f;
				dest.y += direction.y * 40.0f;
			}
			((BfmeHostTP *)exitObj)->bfmeSetPositionTP((const BfmePosTP *)&pos, false);
			exitObj->setOrientation(me->getOrientation());
			exitObj->setLayer((PathfindLayerEnum)17);
			AIUpdateInterface *ai = exitObj->getAI();
			TheAI->pathfinder()->addObjectToPathfindMap(exitObj);
			if (ai)
			{
				ai->ignoreObstacle(0);
				ai->setIgnoreCollisionsUntil(TheBfmeGameLogicView()->m_frame + 5);
				TheAI->pathfinder()->adjustToPossibleDestination(exitObj, ai->getLocomotorSet(), &dest);
			}
			{
				std::vector<Coord3D> path;
				path.push_back(dest);
				path.push_back(dest);
				if (ai)
				{
					ai->getCommands()->aiBfmeCommand9FollowPath(&path, me, CMD_FROM_AI);
					TheAI->pathfinder()->updateGoal003E9720(exitObj, &dest, TheTerrainLogic->getLayerForDestination(exitObj, &dest), "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\SiegeEngineContain.cpp", 0x120);
				}
			}
		}
	}
	else
		OpenContain::exitObjectViaDoor(exitObj, exitDoor);
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@W4PathfindLayerEnum@@PBDH@Z=?j_000294e2@@YAXXZ")
