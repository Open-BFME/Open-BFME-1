// Retail 0x002289F0: 1040 bytes; ExitInterface receiver module+0x30; ret4.
// Analyst ABI pack: docs/analysis/0x003e9720.md. removeGoal at +0250 is required.
// ?exitObjectInAHurry@OpenContain@@UAEXPAVObject@@@Z
// cl: /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /MD /EHsc /O2 /Ob2 /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath
// stlport
// stlport-range-errors: vendored (these rows match only with STLport's extern __stl_throw_* calls, which offset another shape difference; see inputs/reference/shims/stlport_bfme/stl/_range_errors.h)
// OpenContain's ExitInterface receiver is module+0x30; Contain is receiver-0x10.  The vtable slot and the
// ExitInterface slot 5 and the Zero Hour donor prove the method identity; the narrow
// declarations below retain only the BFME offsets witnessed by this body.

#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include "vector3.h"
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
	KINDOF_VEHICLE = 9
};

#include "../../../../Include/Common/Enums/PathfindLayerEnum.h"




enum ModelConditionFlagType
{
	MODELCONDITION_DOOR_1_OPENING = 21,
	MODELCONDITION_DOOR_1_CLOSING = 22
};

class Object;
class Matrix3D;
class LocomotorSet;



template <int N>
class Rva002289F0VirtualSlots : public Rva002289F0VirtualSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class Rva002289F0VirtualSlots<0>
{
};

class ContainView002289F0 : public Rva002289F0VirtualSlots<36>
{
public:
	virtual void removeFromContain(Object *object, Bool exposeStealthUnits) = 0;
};

template <int N>
class Rva002289F0AISlots : public Rva002289F0AISlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class Rva002289F0AISlots<0>
{
};

class AIUpdateInterface : public Rva002289F0AISlots<96>
{
public:
	virtual Bool isIdle() const = 0;
    virtual void slot184() = 0; virtual void slot188() = 0;
    virtual void slot18C() = 0; virtual void slot190() = 0;
    virtual void slot194() = 0; virtual void slot198() = 0;
    virtual void doQuickExit(const std::vector<Coord3D> *path) = 0;

	void ignoreObstacle(const Object *object);

	const LocomotorSet &getLocomotorSet() const
	{
		return *(const LocomotorSet *)((const char *)this + 0x1A8);
	}
};

class AICommandInterface
{
public:
	void aiBfmeCommand9FollowPath(const std::vector<Coord3D> *path,
		Object *ignoreObject, CommandSourceType commandSource);
};

class Thing
{
public:
	void setPosition(const Coord3D *position);
	void setOrientation(Real angle);
	Bool isKindOf(KindOfType kind) const;
};

class ConditionBits002289F0 {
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
	Int getLayer() const;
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

	void clearAndSetModelConditionState(ModelConditionFlagType clearFlags,
		ModelConditionFlagType setFlags)
	{
        if (m_conditionFlags.test(clearFlags) || !m_conditionFlags.test(setFlags)) {
            m_conditionFlags.reset(clearFlags);
            m_conditionFlags.set(setFlags);
            notifyModelConditionChanged();
        }
	}

private:
	char m_padding[0x110];
	ConditionBits002289F0 m_conditionFlags;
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

class Rva002289F0GameLogic
{
public:
	char m_padding[0x3C];
	UnsignedInt m_frame;
};

class OpenContainModuleData
{
public:
	char m_padding[0x144];
	Int m_numberOfExitPaths;
	UnsignedInt m_doorOpenTime;
};

class OpenContain
{
public:
	virtual void exitObjectInAHurry(Object *exitObject);

	void removeFromContain(Object *object)
	{
		ContainView002289F0 *contain = (ContainView002289F0 *)((char *)this - 0x10);
		contain->removeFromContain(object, false);
	}

	OpenContainModuleData *getOpenContainModuleData() const
	{
		return *(OpenContainModuleData **)((const char *)this - 0x2C);
	}

	Object *getObject() const
	{
		return *(Object **)((const char *)this - 0x28);
	}

	Int &whichExitPath()
	{
		return *(Int *)((char *)this + 0x38);
	}

	UnsignedInt &doorCloseCountdown()
	{
		return *(UnsignedInt *)((char *)this + 0x3C);
	}

	Bool rallyPointExists() const
	{
		return *(const Bool *)((const char *)this + 0x84);
	}

	const Coord3D &rallyPoint() const
	{
		return *(const Coord3D *)((const char *)this + 0x78);
	}
};

template <> inline void StringBase<char>::concat(char c) { concat(&c, 1); }
template <> inline void StringBase<char>::concat(const char *s) { concat(s, (int)strlen(s)); }

class GameLogic;
extern AI *TheAI;
extern TerrainLogic *TheTerrainLogic;
extern GameLogic *TheGameLogic;
static inline Rva002289F0GameLogic *TheBfmeGameLogicView() { return (Rva002289F0GameLogic *)TheGameLogic; }

void OpenContain::exitObjectInAHurry(Object *exitObject)
{
	register OpenContain *self = this;
	register Object *exitObj = exitObject;
	self->removeFromContain(exitObj);

	Object *me = self->getObject();
	self->doorCloseCountdown() = self->getOpenContainModuleData()->m_doorOpenTime;
	if (self->doorCloseCountdown())
		me->clearAndSetModelConditionState(
			MODELCONDITION_DOOR_1_CLOSING,
			MODELCONDITION_DOOR_1_OPENING);

	Int numberExits = self->getOpenContainModuleData()->m_numberOfExitPaths;
	if (numberExits > 0)
	{
		AsciiString startBone("ExitStart");
		AsciiString endBone("ExitEnd");
		Coord3D startPosition;
		Coord3D endPosition;

		if (numberExits > 1)
		{
			char suffix[8];
			Int &exitPath = self->whichExitPath();
			itoa(exitPath, suffix, 10);
			if (exitPath < 10)
			{
				startBone.concat('0');
				endBone.concat('0');
			}
			exitPath = (exitPath % numberExits) + 1;
			startBone.concat(suffix);
			endBone.concat(suffix);
		}

		me->getSingleLogicalBonePosition(startBone.str(), &startPosition, 0);
		me->getSingleLogicalBonePosition(endBone.str(), &endPosition, 0);

		Real exitAngle = *(const Real *)((const char *)me + 0x44);
		exitObj->setPosition(&startPosition);
		exitObj->setOrientation(exitAngle);
		exitObj->setLayer((PathfindLayerEnum)me->getLayer());

		std::vector<Coord3D> exitPath;
		exitPath.push_back(endPosition);
		AIUpdateInterface *ai = exitObj->getAI();
		AIUpdateInterface *myAi = me->getAI();
		TheAI->pathfinder()->addObjectToPathfindMap(exitObj);
		if (ai)
		{
			if (myAi && myAi->isIdle() && me->isKindOf(KINDOF_VEHICLE))
			{
				TheAI->pathfinder()->rva003E3F70(me);
				TheAI->pathfinder()->removeGoal(me);
				TheAI->pathfinder()->rva003E9D80(me, me->getPosition());
				TheAI->pathfinder()->updateGoal003E9720(me, me->getPosition(),
					TheTerrainLogic->getLayerForDestination(me,
						me->getPosition()), "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\OpenContain.cpp", 0x605);
			}

			ai->ignoreObstacle(0);
			{ UnsignedInt frame = TheBfmeGameLogicView()->m_frame + 5; *(UnsignedInt *)((char *)ai + 0x178) = frame; }
			TheAI->pathfinder()->adjustToPossibleDestination(exitObj,ai->getLocomotorSet(),&endPosition);
		}

		exitPath.push_back(endPosition);
		if (self->rallyPointExists())
			exitPath.push_back(self->rallyPoint());

		if (ai)
		{
			ai->doQuickExit(&exitPath);
			TheAI->pathfinder()->updateGoal003E9720(exitObj, &endPosition,
				TheTerrainLogic->getLayerForDestination(exitObj,
					&endPosition), "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\OpenContain.cpp", 0x616);
		}
	}
	else
	{
		TheAI->pathfinder()->addObjectToPathfindMap(exitObj);
	}
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@W4PathfindLayerEnum@@PBDH@Z=?j_000294e2@@YAXXZ")
