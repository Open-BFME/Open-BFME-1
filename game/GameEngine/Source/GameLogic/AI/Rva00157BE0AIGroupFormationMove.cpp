// ?rva00157BE0@AIGroup@@QAEXPBUCoord3D@@HHHH@Z
// cl: /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /D__PLACEMENT_VEC_NEW_INLINE
// stlport
#include <list>
#include <vector>
#include "Lib/BaseType.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern const Real g_rva01075350;
extern Real g_bfmeDefaultBU;

// Static copy of the matched rotation helper 0x00150100 (Rva00150100Rotate.cpp
// owns the row): 0x00157BE0 is exact only when the helper is an ordinary function
// defined earlier in the same unit, and a second external definition would take
// both files out of the link.
static void Rva00150100Rotate(const Coord3D *pB, const Coord3D *pA, Coord2D *vec)
{
	volatile Real scratch[6];
	Real dx = pA->x;
	_ReadWriteBarrier();
	scratch[4] = pA->y;
	dx -= pB->x;
	Real dy = scratch[4];
	dy -= pB->y;
	Real len = (Real)sqrt(dy * dy + dx * dx);
	if (len != g_rva01075350)
	{
		Real scale = g_bfmeDefaultBU / len;
		dx *= scale;
		dy *= scale;
	}
	scratch[0] = -dy;
	scratch[1] = dx;
	Real inputX = vec->x;
	scratch[3] = inputX * dx;
	scratch[4] = inputX * dy;
	Real inputY = vec->y;
	scratch[0] *= inputY;
	scratch[1] *= inputY;
	Real outX = scratch[0];
	outX += scratch[3];
	Real outY = scratch[1];
	outY += scratch[4];
	vec->x = outX;
	vec->y = outY;
}

#include "../command_source_type.h"

class Object;


enum PathfindLayerEnum { LAYER_GROUND = 1 };
class LocomotorSet { };

struct Coord3DCopy : Coord3D
{
	Coord3DCopy() {}
	Coord3DCopy(const Coord3D &r) { x = r.x; y = r.y; z = r.z; }
	Coord3DCopy(const Coord3DCopy &r) { x = r.x; y = r.y; z = r.z; }
	Coord3DCopy &operator=(const Coord3D &r) { static_cast<Coord3D &>(*this) = r; return *this; }
	void sub(const Coord3D &a) { x -= a.x; y -= a.y; z -= a.z; }
	void add(const Coord3D &a) { x += a.x; y += a.y; z += a.z; }
	void scale(float s) { x *= s; y *= s; z *= s; }
	float lengthSqr() const { return x * x + y * y + z * z; }
	float GetLength() const { float a = x, b = y, c = z; return (float)sqrt(a * a + b * b + c * c); }
	float length() const { return (float)sqrt(x * x + y * y + z * z); }
	void normalize()
	{
		float len = length();
		if (len != 0.0f)
		{
			float scale = 1.0f / len;
			x *= scale;
			y *= scale;
			z *= scale;
		}
	}
};


namespace _STL
{
template <> __forceinline void _Construct(Coord3D *p, const Coord3D &r)
{
	if (p)
	{
		p->x = r.x;
		p->y = r.y;
		p->z = r.z;
	}
}
}

float ACos(float);

enum AICommandType { AICMD_FOLLOW_PATH_24 = 0x24, AICMD_FOLLOW_PATH_25 = 0x25 };

struct AICommandParms
{
	AICommandParms(AICommandType cmd, CommandSourceType source);
	int m_cmd;
	CommandSourceType m_cmdSource;
	Coord3D m_pos;
	Object *m_obj;
	Object *m_otherObj;
	const void *m_team;
	_STL::vector<Coord3D> m_coords;
	char pad2C[0x9C - 0x2C];
};
class AICommandInterface
{
public:
	virtual void aiDoCommand(const AICommandParms *);
	void aiBfmeCommand36FollowPath(const _STL::vector<Coord3D> *, Object *, Object *, CommandSourceType);
	void aiBfmeCommand37FollowPath(const _STL::vector<Coord3D> *, Object *, Object *, CommandSourceType);
	void aiAttackMoveToPosition(const Coord3D *, int, CommandSourceType);
	void aiMoveToPosition(const Coord3D *, CommandSourceType);
};
inline __declspec(noinline) void AICommandInterface::aiBfmeCommand36FollowPath(const _STL::vector<Coord3D> *path, Object *obj, Object *otherObj, CommandSourceType source)
{
	AICommandParms parms(AICMD_FOLLOW_PATH_24, source);
	parms.m_coords = *path;
	parms.m_obj = obj;
	*(Object **)&parms.m_pos.x = otherObj;
	aiDoCommand(&parms);
}
inline __declspec(noinline) void AICommandInterface::aiBfmeCommand37FollowPath(const _STL::vector<Coord3D> *path, Object *obj, Object *otherObj, CommandSourceType source)
{
	AICommandParms parms(AICMD_FOLLOW_PATH_25, source);
	parms.m_coords = *path;
	parms.m_obj = obj;
	*(Object **)&parms.m_pos.x = otherObj;
	aiDoCommand(&parms);
}
class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	char pad00[4];
	Overridable *m_nextOverride;
};
class LocomotorTemplate : public Overridable
{
public:
	char pad08[0x74 - 0x08];
	int m_mode;
};
class ThingTemplate : public Overridable
{
public:
	int getFormationRank() const { return m_formationRank; }
	char pad08[0x43C - 0x08];
	int m_formationRank;
};
class Locomotor
{
public:
	const LocomotorTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (const LocomotorTemplate *)m_template->getFinalOverride();
	}
	char pad00[4];
	LocomotorTemplate *m_template;
};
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
	virtual void rvaSlot184();
	virtual void rvaSlot188();
	virtual void rvaSlot18C();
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
	virtual Bool isDoingGroundMovement() const;
	const LocomotorSet &getLocomotorSet() const { return m_locomotorSet; }
	int getSurfaces() const { return m_surfaces; }
	char pad04[0x20 - 0x04];
	AICommandInterface m_commands;
	char pad24[0x1A8 - 0x24];
	LocomotorSet m_locomotorSet;
	char pad1A9[0x1B8 - 0x1A9];
	int m_surfaces;
	char pad1BC[0x1CC - 0x1BC];
	Locomotor *m_curLocomotor;
};
class Object
{
public:
	Bool bfmeGetRecentDamageSource(unsigned int *, unsigned int) const;
	int getLayer() const;
	Bool isAbleToAttack() const;
	Bool isMobile() const;
	const Coord3D *getPosition() const { return &m_position; }
	AIUpdateInterface *getAIUpdateInterface() const { return m_ai; }
	unsigned int held() const { return m_disabledMask & 8; }
	void getFormationOffset(Coord2D *offset) const { *offset = m_formationOffset; }
	const ThingTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (const ThingTemplate *)m_template->getFinalOverride();
	}
	char pad00[4];
	ThingTemplate *m_template;
	char pad08[0x38 - 0x08];
	Coord3D m_position;
	char pad44[0x1A4 - 0x44];
	unsigned int m_disabledMask;
	char pad1A8[0x204 - 0x1A8];
	AIUpdateInterface *m_ai;
	char pad208[0x320 - 0x208];
	Coord2D m_formationOffset;
};
class PathNode
{
public:
	PathNode *getNextOptimized() { return m_nextOptimized; }
	const Coord3D *getPosition() const { return &m_position; }
	char pad00[8];
	PathNode *m_nextOptimized;
	Coord3D m_position;
};
class Path
{
protected:
	virtual ~Path();
public:
	PathNode *getFirstNode() { return m_first; }
	PathNode *getLastNode() { return m_last; }
	void deleteInstance()
	{
		Path::~Path();
		::operator delete(this);
	}
	PathNode *m_first;
	PathNode *m_last;
};
class Pathfinder
{
public:
	int lineBlocked(Object *, int, PathfindLayerEnum, const Coord3D *, const Coord3D *);
	void snapLine(const Coord3D *, Coord3D *);
	Bool adjustDestination(Object *, const LocomotorSet &, Coord3D *, const Coord3D *);
	void updateGoal003E9720(Object *, const Coord3D *, int, const char *, int);
};
struct AIData
{
	char pad00[0xA4];
	float m_spacing;
	char padA8[4];
	float m_terrainSpacing;
};
class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }
	const AIData *getAiData() const { return m_aiData; }
	char pad00[0x0C];
	Pathfinder *m_pathfinder;
	char pad10[4];
	AIData *m_aiData;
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
	virtual void rvaSlot01C();
	virtual void getExtent(Region3D *) const;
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
	virtual Bool rvaSlot0BC(const Coord3D *) const;
};
extern TerrainLogic *TheTerrainLogic;


class AIGroup
{
public:
	Bool getCenter(Coord3D *center);
	void rva00157BE0(const Coord3D *pos, int source, int mode, int ground, int keepFormation);
private:
	char m_bfmeHead[0x04];
	std::list<Object *> m_memberList;		// +0x04
	char m_unmodelled008[0x18 - 0x08];
	Path *m_groundPath;						// +0x18
};

inline const float &larger(const float &a, const float &b)
{
	return a > b ? a : b;
}
inline void scaleOffset(Coord2D &offset, float scale)
{
	offset.x *= scale;
	offset.y *= scale;
}

// Copy of the matched body in AIGroupCenter.cpp, visible here because the
// caller reuses the stack slot of the center it passes in.
inline __declspec(noinline) Bool AIGroup::getCenter(Coord3D *center)
{
	int count = 0;
	center->x = 0.0f;
	center->y = 0.0f;
	center->z = 0.0f;

	std::list<Object *>::iterator i;
	for (i = m_memberList.begin(); i != m_memberList.end(); ++i)
	{
		if ((*i)->held())
			continue;
		if (!(*i)->isMobile())
			continue;
		AIUpdateInterface *ai = (*i)->getAIUpdateInterface();
		if (ai)
		{
			const Coord3D *objPos = (*i)->getPosition();
			center->x += objPos->x;
			center->y += objPos->y;
			center->z += objPos->z;
			++count;
		}
	}

	if (count == 0 && !m_memberList.empty())
	{
		for (i = m_memberList.begin(); i != m_memberList.end(); ++i)
		{
			if ((*i)->held())
				continue;
			const Coord3D *objPos = (*i)->getPosition();
			center->x += objPos->x;
			center->y += objPos->y;
			center->z += objPos->z;
			++count;
		}
	}

	center->x /= count;
	center->y /= count;
	center->z /= count;

	return count > 0;
}

// Retail RVA 0x00157BE0 (2937 B): moves the group in formation to a position.
// Its caller tryGroupSpecial (0x001599A0) reaches it through ILT 0x0001A6B3 with
// five words; the body reads the last two as single bytes. ilt_oracle contradicts
// the donor name moveFormationToPos, so the method keeps its address. Statements
// follow the BFME 2 donor (open-bfme-2 AIGroupMoveFormation.cpp); offsets and
// calls are read from the BFME 1 image.
// ?rva00157BE0@AIGroup@@QAEXPBUCoord3D@@HHHH@Z
void AIGroup::rva00157BE0(const Coord3D *pos, int source, int mode, int ground, int keepFormation)
{
	Coord3D center;
	if (!getCenter(&center))
		return;
	PathNode *startNode = 0;
	PathNode *endNode = 0;
	Coord3DCopy endPoint = *pos;
	Coord3DCopy startPoint = center;
	Coord3DCopy moveStart = center;
	float startDistance = TheAI->getAiData()->m_spacing * 4.0f;
	float endDistance = TheAI->getAiData()->m_spacing * 2.0f;
	Bool useMoveStart = false;
	if (m_memberList.empty())
		return;
	std::list<Object *>::iterator i;
	float spacing = 0.0f;
	Bool wider = false;
	for (i = m_memberList.begin(); i != m_memberList.end(); ++i)
	{
		Object *obj = *i;
		Coord2D offset;
		obj->getFormationOffset(&offset);
		float required = -offset.x + (float)obj->getTemplate()->getFormationRank() * TheAI->getAiData()->m_spacing;
		spacing = larger(spacing, required);
		unsigned int info;
		if (obj->bfmeGetRecentDamageSource(&info, 4))
			wider = true;
	}
	spacing += TheAI->getAiData()->m_spacing * 0.5f;
	startDistance = larger(startDistance, spacing);
	if (wider)
		startDistance *= 2.0f;
	if (m_groundPath)
	{
		startPoint = *m_groundPath->getFirstNode()->getPosition();
		float remaining = startDistance;
		Coord3DCopy delta;
		Coord3DCopy previous = startPoint;
		PathNode *node;
		for (node = m_groundPath->getFirstNode(); node; node = node->getNextOptimized())
		{
			delta = *node->getPosition();
			delta.sub(previous);
			delta.z = 0.0f;
			if (delta.lengthSqr() > remaining * remaining)
			{
				useMoveStart = true;
				startNode = node;
				delta.normalize();
				delta.scale(remaining);
				moveStart = previous;
				moveStart.add(delta);
				break;
			}
			previous = *node->getPosition();
			remaining -= delta.GetLength();
		}
		endPoint = *m_groundPath->getLastNode()->getPosition();
		delta = endPoint;
		delta.sub(moveStart);
		if (delta.lengthSqr() < endDistance * endDistance)
			useMoveStart = false;
		for (node = m_groundPath->getFirstNode(); node; node = node->getNextOptimized())
		{
			delta = *node->getPosition();
			delta.sub(endPoint);
			delta.z = 0.0f;
			if (delta.lengthSqr() > endDistance * endDistance)
				endNode = node;
		}
		PathNode *pathNode = endNode;
		while (pathNode)
		{
			if (pathNode == startNode)
				endNode = 0;
			pathNode = pathNode->getNextOptimized();
		}
		if (!startNode || !endNode)
		{
			m_groundPath->deleteInstance();
			m_groundPath = 0;
			startNode = 0;
			endNode = 0;
		}
	}
	Coord3DCopy previous = startPoint;
	Coord3DCopy facing = endPoint;
	if (endNode)
		previous = *endNode->getPosition();
	facing.sub(previous);
	facing.normalize();
	float angle = ACos(facing.x);
	if (facing.y < 0.0f)
		angle = -angle;
	for (i = m_memberList.begin(); i != m_memberList.end(); ++i)
	{
		Object *unit = *i;
		if (unit->held())
			continue;
		AIUpdateInterface *ai = unit->getAIUpdateInterface();
		if (!ai)
			continue;
		Coord2D offset;
		unit->getFormationOffset(&offset);
		Bool pathClear = true;
		if ((unsigned char)TheAI->pathfinder()->lineBlocked(unit, unit->getAIUpdateInterface()->getSurfaces(),
			(PathfindLayerEnum)unit->getLayer(), unit->getPosition(), &startPoint))
		{
			pathClear = false;
			if (useMoveStart
				&& !(unsigned char)TheAI->pathfinder()->lineBlocked(unit, unit->getAIUpdateInterface()->getSurfaces(),
					(PathfindLayerEnum)unit->getLayer(), unit->getPosition(), &moveStart))
				pathClear = true;
		}
		std::vector<Coord3D> path;
		Coord3DCopy previous = startPoint;
		if (useMoveStart && pathClear)
		{
			Coord2D rotated;
			rotated.x = offset.x;
			rotated.y = offset.y;
			Rva00150100Rotate(&previous, &moveStart, &rotated);
			previous = moveStart;
			Coord3DCopy dest = moveStart;
			dest.x += rotated.x;
			dest.y += rotated.y;
			if (*(Bool *)&ground == true)
				TheAI->pathfinder()->snapLine(&moveStart, &dest);
			path.push_back(dest);
		}
		if (startNode && pathClear)
		{
			for (PathNode *node = startNode; node;)
			{
				Coord3DCopy dest = *node->getPosition();
				Coord2D rotated;
				rotated.x = offset.x;
				rotated.y = offset.y;
				Rva00150100Rotate(&previous, &dest, &rotated);
				if (TheTerrainLogic->rvaSlot0BC(&dest))
				{
					scaleOffset(rotated, TheAI->getAiData()->m_terrainSpacing);
				}
				dest.x += rotated.x;
				dest.y += rotated.y;
				if (*(Bool *)&ground == true)
					TheAI->pathfinder()->snapLine(node->getPosition(), &dest);
				path.push_back(dest);
				if (node == endNode)
					break;
				node = node->getNextOptimized();
				previous = dest;
			}
		}
		Coord2D rotated;
		rotated.x = offset.x;
		rotated.y = offset.y;
		Rva00150100Rotate(&previous, &endPoint, &rotated);
		if (TheTerrainLogic->rvaSlot0BC(&endPoint))
		{
			scaleOffset(rotated, TheAI->getAiData()->m_terrainSpacing);
		}
		if (ai->m_curLocomotor && ai->m_curLocomotor->getTemplate()->m_mode == 0 && !*(Bool *)&keepFormation)
		{
			scaleOffset(rotated, 0.0f);
		}
		Coord3DCopy dest = endPoint;
		dest.x += rotated.x;
		dest.y += rotated.y;
		if (*(Bool *)&ground == true)
			TheAI->pathfinder()->snapLine(&endPoint, &dest);
		if (!TheAI->pathfinder()->adjustDestination(unit, ai->getLocomotorSet(), &dest, 0))
		{
			Region3D extent;
			TheTerrainLogic->getExtent(&extent);
			if (!extent.isInRegionNoZ(&dest))
			{
				dest = endPoint;
				TheAI->pathfinder()->adjustDestination(unit, ai->getLocomotorSet(), &dest, 0);
			}
		}
		TheAI->pathfinder()->updateGoal003E9720(unit, &dest, LAYER_GROUND, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIGroup.cpp", 0x541);
		path.push_back(dest);
		if (mode == 1 && unit->isAbleToAttack())
		{
			if (!ai->isDoingGroundMovement())
				ai->m_commands.aiAttackMoveToPosition(&dest, 0x7FFFFFFF, (CommandSourceType)source);
			else
				ai->m_commands.aiBfmeCommand37FollowPath(&path, 0, *(Object **)&angle, (CommandSourceType)source);
		}
		else
		{
			if (!ai->isDoingGroundMovement())
				ai->m_commands.aiMoveToPosition(&dest, (CommandSourceType)source);
			else
				ai->m_commands.aiBfmeCommand36FollowPath(&path, 0, *(Object **)&angle, (CommandSourceType)source);
		}
	}
}

// Taking the address keeps the static helper on the plain cdecl convention the
// retail calls use; without it the compiler passes its arguments in registers.
// ?forceRva00150100RotateCdecl@@YAPAXXZ absent-from-retail
void *forceRva00150100RotateCdecl()
{
	return (void *)&Rva00150100Rotate;
}
