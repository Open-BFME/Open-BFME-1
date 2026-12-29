// cl: /O2 /Ob1 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWMath
// stlport
// Retail 0x002440E0: 1,147 bytes; slot 71 of the HordeContain interface at +0xE4,
// so `this` is the module + 0xE4. Sends the members of a horde against a melee
// target: a member in range attacks at once, and at most half of the horde
// (two at least) gets a new position to attack from per call.
// The statements follow the BFME 2 donor.
//
// Retail keeps `position` and `delay` in stack slots that other locals share.
// VC7.1 does that only when it can see that the callee keeps neither address, so
// the bodies of 0x00238D10 and of the index lookup are repeated here.
// ?findPosition00238D10@MeleePosition00238D10@@QAE_NPAVObject@@PAUCoord3D@@0PBU3@_NPAH3@Z present-unmatched
#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <algorithm>
#include <hash_map>
#include <list>
#include <map>
#include <math.h>
#include <vector>
#include "../../../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../command_source_type.h"
extern "C" void __identifier("?rva001CBDC0@Object@@QAEX_N@Z")() throw(...);	// 0x001CBDC0: Object receiver, one flag, ret 4

enum KindOfType { KINDOF_RVA002440E0_7 = 7, KINDOF_RVA002440E0_92 = 0x5c };
enum WeaponSlotType { PRIMARY_WEAPON = 0 };
class Object;
typedef unsigned int ObjectID;

enum PathfindLayerEnum
{
	LAYER_INVALID = 0,
	LAYER_WALL = 0x10
};
static __forceinline void setCoord(Coord3D &to, const Coord3D *from)
{
	to.x = from->x;
	to.y = from->y;
	to.z = from->z;
}
static __forceinline void subtractCoord(Coord3D &to, const Coord3D *from)
{
	to.x -= from->x;
	to.y -= from->y;
	to.z -= from->z;
}
static __forceinline float length2D(const Coord3D &v)
{
	return (float)sqrt(v.x * v.x + v.y * v.y);
}

template <int N> class Slots002440E0 : public Slots002440E0<N - 1> { public: virtual void unused(char (*)[N]) = 0; };
template <> class Slots002440E0<0> {};

class NearestQuery002440E0 : public Slots002440E0<18> { public: virtual Object *nearest(int, const Coord3D *, int) = 0; };
class ContainModule002440E0 : public Slots002440E0<26> { public: virtual NearestQuery002440E0 *getNearestQuery() = 0; };

class AICommandInterface { public: void aiAttackObject(Object *victim, int maxShots, CommandSourceType source); };

class AIUpdateInterface : public Slots002440E0<97>
{
public:
	virtual bool isBusy() = 0;
	AICommandInterface *getCommands() { return (AICommandInterface *)((char *)this + 0x20); }
	char pad004[0x140 - 4];
	void *m_path;
	char pad144[0x1b8 - 0x144];
	int m_validSurfaces;
	char pad1BC[0x1d8 - 0x1bc];
	int m_mode;
};

class Weapon
{
public:
	bool isWithinAttackRange(const Object *source, const Object *victim, int flag) const;
	bool isGoalPosWithinAttackRange(const Object *source, const Coord3D *goal, const Object *target, const Coord3D *targetPos, int extra) const;
};
class Thing { public: bool isKindOf(KindOfType kind) const; };

class Object : public Thing
{
public:
	Object *bfmeResolveMeleeTarget(int flag);
	Weapon *getCurrentWeapon(WeaponSlotType *slot);
	bool testStatus(int status) const;
	int getLayer() const;
	void releaseMelee(int flag)
	{
		union { void (*entry)(); void (Object::*member)(int); } call;
		call.entry = __identifier("?rva001CBDC0@Object@@QAEX_N@Z");
		(this->*call.member)(flag);
	}
	AIUpdateInterface *getAI() const { return m_ai; }
	ContainModule002440E0 *getContain() const { return m_contain; }
	__forceinline const Coord3D *getPosition() const { return &m_position; }

	char pad000[0x38];
	Coord3D m_position;
	char pad044[0x74 - 0x44];
	int m_id;
	char pad078[0x90 - 0x78];
	unsigned m_status;
	char pad094[4];
	unsigned char m_flags098;
	char pad099[0x1fc - 0x99];
	ContainModule002440E0 *m_contain;
	char pad200[4];
	AIUpdateInterface *m_ai;
	char pad208[0x214 - 0x208];
	int m_hordeID;
};

class Rva003E4680Pathfinder { public: int rva003E4680(Object *object, const Coord3D *position, unsigned *ids); };
typedef Rva003E4680Pathfinder Pathfinder002440E0;
class Pathfinder
{
public:
	void updateGoal003E9720(Object *object, const Coord3D *position, int layer, const char *file, int line);
	void snapPosition(Object *object, Coord3D *position);
	bool Rva003DF250(Object *object, Coord3D *position);
	int lineClear(Object *object, int surfaces, PathfindLayerEnum layer, const Coord3D *from, const Coord3D *to);
protected:
	void getRadiusAndCenter(const Object *object, int &radius, bool &center);
	friend class MeleePosition00238D10;
};
class AI { public: char pad00[12]; Pathfinder *m_pathfinder; Pathfinder *pathfinder() const { return m_pathfinder; } };
class GameLogic { public: unsigned getFrame() const { return m_frame; } char pad00[0x3c]; unsigned m_frame; };
extern AI *TheAI;
struct LogicObjectTable002440E0
{
	Object *findObjectByID(int objectID)
	{
		if (objectID == 0)
			return 0;

		ObjectPtrHash::iterator it = objects.find(objectID);
		if (it == objects.end())
			return 0;
		return (*it).second;
	}

	unsigned char pad000[0xb0];
	typedef _STL::hash_map<int, Object *> ObjectPtrHash;
	ObjectPtrHash objects;
};
// View of the GameLogic object behind the canonical global.
extern GameLogic *TheGameLogic;
static inline LogicObjectTable002440E0 *gameLogic00238D10(void) { return (LogicObjectTable002440E0 *)TheGameLogic; }

class TerrainLogic
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18();
	virtual float getLayerHeight(float x, float y, PathfindLayerEnum layer, Coord3D *normal, bool clip);
	PathfindLayerEnum getLayerForDestination(Object *object, const Coord3D *position);
};
extern TerrainLogic *TheTerrainLogic;

struct BfmeMemberIndexNode { int m_color; BfmeMemberIndexNode *m_parent, *m_left, *m_right; int m_key; int m_index; };
struct BfmeMemberIndexIterator
{
	BfmeMemberIndexIterator() {}
	BfmeMemberIndexIterator(const BfmeMemberIndexIterator &other) : m_node(other.m_node) {}
	BfmeMemberIndexNode *m_node;
};
class BfmeMemberIndexMap
{
public:
	BfmeMemberIndexIterator find(const int &key);
	BfmeMemberIndexNode *m_header;
	int m_count;
	int m_compare;
};

__declspec(noinline) inline BfmeMemberIndexIterator BfmeMemberIndexMap::find(const int &id)
{
	BfmeMemberIndexNode *y = m_header;
	BfmeMemberIndexNode *x = m_header->m_parent;
	while (x != 0)
		if (!(x->m_key < id))
			y = x, x = x->m_left;
		else
			x = x->m_right;
	BfmeMemberIndexIterator it;
	it.m_node = y;
	if (y == m_header || id < y->m_key)
		it.m_node = m_header;
	return it;
}

struct Record002440E0
{
	int m_state;
	Coord3D m_position;
	bool m_needsPosition;
	char pad11[3];
	unsigned m_nextFrame;
	unsigned m_lastFrame;
};

class ContainBase002440E0
{
public:
	virtual void primarySlot0();
	char pad004[4];
	Object *m_object;
	char pad00C[0x38 - 0xc];
	_STL::list<Object *> m_members;
	char pad03C[0xe4 - 0x38 - sizeof(_STL::list<Object *>)];
};

class HordeInterface002440E0
{
public:
#define S(N) virtual void unused##N() = 0
	S(0); S(1); S(2); S(3); S(4); S(5); S(6); S(7); S(8); S(9); S(10); S(11); S(12);
	S(13); S(14); S(15); S(16); S(17); S(18); S(19); S(20); S(21); S(22); S(23); S(24);
	S(25); S(26); S(27); S(28); S(29); S(30); S(31); S(32); S(33); S(34); S(35); S(36);
	virtual void slot37(Object *owner) = 0;
	S(38); S(39); S(40); S(41); S(42); S(43); S(44); S(45); S(46); S(47);
	S(48); S(49); S(50); S(51); S(52); S(53); S(54); S(55); S(56); S(57);
	S(58); S(59); S(60); S(61); S(62); S(63); S(64); S(65); S(66); S(67);
	virtual void beginMelee(Object *target) = 0;
	S(69); S(70);
#undef S
	virtual void updateMeleeTarget(Object *target) = 0;
};

class MeleePosition00238D10
{
public:
	bool findPosition00238D10(Object *member, Coord3D *result, Object *target, const Coord3D *targetPos,
		bool unused, int *frames, bool allowOverlap);
};

__declspec(noinline) inline bool MeleePosition00238D10::findPosition00238D10(Object *member, Coord3D *result, Object *target, const Coord3D *targetPos,
	bool unused, int *frames, bool allowOverlap)
{
	PathfindLayerEnum layer = (PathfindLayerEnum)member->getLayer();
	AIUpdateInterface *ai = member->getAI();
	*frames = 0;
	if (!ai)
		return false;

	int surfaces = ai->m_validSurfaces;
	const Weapon *weapon = member->getCurrentWeapon(0);

	Coord3D pos;
	setCoord(pos, member->getPosition());
	TheAI->pathfinder()->snapPosition(member, &pos);

	float dist;
	{
		Coord3D dir;
		setCoord(dir, targetPos);
		subtractCoord(dir, &pos);
		dir.z = 0.0f;
		dist = length2D(dir);
	}

	Coord3D best;
	setCoord(best, &pos);
	bool found = false;
	float bestOffset = 0.0f;
	float bestGain = 0.0f;
	int radius;
	bool center;
	TheAI->pathfinder()->getRadiusAndCenter(member, radius, center);
	int cells = radius * 2;
	if (center)
		cells++;
	int rings = cells * 2;
	bool isFar = dist > (float)(rings * 20);
	float bestDist = dist + 100.0f;

	ObjectID overlapIds[16];
	bool overlapping = ((Pathfinder002440E0 *)TheAI->pathfinder())->rva003E4680(member, member->getPosition(), overlapIds) > 0;
	bool blocked = !(unsigned char)TheAI->pathfinder()->lineClear(member, surfaces, layer, &pos, &pos);

	Coord3D lastGood;
	setCoord(lastGood, &pos);
	int i, j;
	if (blocked)
	{
		for (int ring = 1; ring <= 2 && blocked; ring++)
		{
			for (i = -ring; i <= ring && blocked; i++)
			{
				for (j = -ring; j <= ring && blocked; j++)
				{
					if (i == ring || j == ring || i == -ring || j == -ring)
					{
						Coord3D cand;
						setCoord(cand, &pos);
						cand.x += (float)i * 10.0f;
						cand.y += (float)j * 10.0f;
						if ((unsigned char)TheAI->pathfinder()->lineClear(member, surfaces, layer, &cand, &cand))
						{
							lastGood = cand;
							blocked = false;
						}
					}
				}
			}
		}
	}

	PathfindLayerEnum memberLayer = (PathfindLayerEnum)member->getLayer();
	for (int ring = 1; ring <= rings; ring++)
	{
		for (i = -ring; i <= ring; i++)
		{
			for (j = -ring; j <= ring; j++)
			{
				if (i == ring || j == ring || i == -ring || j == -ring)
				{
					float ox = (float)i * 10.0f;
					float oy = (float)j * 10.0f;
					Coord3D delta;
					delta.x = pos.x + ox;
					delta.y = pos.y + oy;
					delta.z = 0.0f;
					subtractCoord(delta, targetPos);
					delta.z = 0.0f;
					float candDist = length2D(delta);
					if (candDist > dist && !overlapping)
						continue;

					Coord3D cand;
					setCoord(cand, &pos);
					cand.x += ox;
					cand.y += oy;

					PathfindLayerEnum candLayer = TheTerrainLogic->getLayerForDestination(member, &cand);
					if (candLayer != memberLayer)
					{
						if (candLayer != LAYER_WALL && memberLayer != LAYER_WALL)
							continue;
						cand.z = TheTerrainLogic->getLayerHeight(cand.x, cand.y, candLayer, 0, true);
						if (fabs(cand.z - pos.z) > 40.0f)
							continue;
					}

					bool clear = TheAI->pathfinder()->Rva003DF250(member, &cand);
					if (!clear && allowOverlap && weapon)
					{
						ObjectID ids[16];
						if (((Pathfinder002440E0 *)TheAI->pathfinder())->rva003E4680(member, &cand, ids) == 2)
						{
							Object *first = gameLogic00238D10()->findObjectByID(ids[0]);
							Object *second = gameLogic00238D10()->findObjectByID(ids[1]);
							if (first && second && first->m_hordeID == second->m_hordeID && member->m_hordeID == first->m_hordeID)
							{
								if (weapon->isGoalPosWithinAttackRange(member, &cand, target, targetPos, 0))
								{
									clear = true;
									candDist = dist - 5.0f;
								}
							}
						}
					}
					if (clear && (blocked || (unsigned char)TheAI->pathfinder()->lineClear(member, surfaces, layer, &lastGood, &cand)))
					{
						if (candDist < bestDist)
						{
							best = cand;
							bestDist = candDist;
							bestOffset = sqrtf(oy * oy + ox * ox);
							bestGain = dist - candDist;
							found = true;
						}
					}
				}
			}
		}
		if (!isFar && found && bestGain / bestOffset > 0.7071f)
			break;
	}

	if (found)
	{
		*result = best;
		if (bestGain / bestOffset < 0.5f)
			*frames = 10;
	}
	else
	{
		*frames = 20;
	}
	return found;
}

class HordeContain002440E0 : public ContainBase002440E0, public HordeInterface002440E0
{
public:
	virtual void updateMeleeTarget(Object *target);

	__forceinline int findIndex(int id)
	{
		BfmeMemberIndexIterator found = ((BfmeMemberIndexMap &)m_map).find(id);
		return found.m_node != *(BfmeMemberIndexNode **)&m_map ? found.m_node->m_index : 0;
	}

	bool m_active;
	bool m_restart;
	char pad006[0x120 - 0xea];
	_STL::map<int, int> m_map;
	char padAfterMap[0x1d8 - 0x120 - sizeof(_STL::map<int, int>)];
	_STL::vector<Record002440E0> m_entries;
	char padAfterRecords[0x1fd - 0x1e4];
	bool m_force;
};

#define HORDE_CPP "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\HordeContain\\HordeContain.cpp"

void HordeContain002440E0::updateMeleeTarget(Object *target)
{
	if (!target)
		return;
	if (m_restart)
	{
		beginMelee(target);
		m_restart = false;
	}
	Object *owner = m_object;
	if (!(owner->m_flags098 & 8))
		slot37(owner);
	Object *parent = target->bfmeResolveMeleeTarget(0);
	if (parent)
		target = parent;
	unsigned now = TheGameLogic->getFrame();
	_STL::list<Object *>::iterator begin = m_members.begin();
	int budget = (unsigned)_STL::distance(begin, m_members.end()) / 2;
	budget = _STL::max(budget, 2);
	for (_STL::list<Object *>::iterator it = m_members.begin(); it != m_members.end(); ++it)
	{
		Object *member = *it;
		if (!member)
			continue;
		AIUpdateInterface *ai = member->m_ai;
		if (ai && ai->m_mode == 4 && ai->m_path)
			continue;
		int index = findIndex(member->m_id);
		if (index < 0 || (unsigned)index >= m_entries.size())
			continue;
		Record002440E0 &entry = m_entries[index];
		if ((member->m_status & 0x10000000) || ai->isBusy())
		{
			entry.m_needsPosition = true;
			entry.m_lastFrame = now;
			Pathfinder *pathfinder = TheAI->m_pathfinder;
			pathfinder->updateGoal003E9720(member, &member->m_position, member->getLayer(), HORDE_CPP, 0x197d);
			continue;
		}
		bool inRange = false;
		if (entry.m_state == 3)
			inRange = target->isKindOf(KINDOF_RVA002440E0_92);
		if (target->isKindOf(KINDOF_RVA002440E0_7))
		{
			unsigned ids[16];
			Pathfinder002440E0 *finder = (Pathfinder002440E0 *)TheAI->m_pathfinder;
			int overlap = finder->rva003E4680(member, &member->m_position, ids);
			if (overlap == 0 || overlap == 2)
				inRange = true;
		}
		if (inRange && member->getCurrentWeapon(0)
			&& member->getCurrentWeapon(0)->isWithinAttackRange(member, target, 0) && member->m_ai)
		{
			member->m_ai->getCommands()->aiAttackObject(target, 0x7fffffff, CMD_FROM_AI);
			Pathfinder *pathfinder = TheAI->m_pathfinder;
			pathfinder->updateGoal003E9720(member, &member->m_position, member->getLayer(), HORDE_CPP, 0x1992);
			continue;
		}
		if (entry.m_nextFrame > now && !m_force)
			continue;
		if (entry.m_state == 1 || entry.m_state == 2)
		{
			m_active = true;
			continue;
		}
		if (entry.m_state == 3)
		{
			member->releaseMelee(0);
			if (member->testStatus(0x1c))
				continue;
		}
		if (entry.m_state == 0 && budget > 0)
			entry.m_needsPosition = true;
		if (!entry.m_needsPosition && entry.m_state != 3)
			continue;
		entry.m_position = member->m_position;
		Coord3D position;
		position.x = target->m_position.x;
		position.y = target->m_position.y;
		position.z = target->m_position.z;
		Object *other = target->bfmeResolveMeleeTarget(0);
		ContainModule002440E0 *contain;
		if (other && (contain = other->m_contain) != 0 && contain->getNearestQuery())
		{
			Object *nearest = other->m_contain->getNearestQuery()->nearest(0, &entry.m_position, 0);
			if (nearest)
				position = nearest->m_position;
		}
		bool recent = entry.m_lastFrame + 5 > now;
		unsigned delay = 0;
		bool allowOverlap = entry.m_nextFrame > 0 && target->isKindOf(KINDOF_RVA002440E0_7);
		bool found = ((MeleePosition00238D10 *)this)->findPosition00238D10(member, &entry.m_position, target, &position, recent, (int *)&delay, allowOverlap);
		if (delay)
			entry.m_nextFrame = now + delay;
		else
			entry.m_nextFrame = 0;
		if (found)
		{
			m_active = true;
			entry.m_state = 1;
			--budget;
		}
		else
		{
			if (entry.m_nextFrame)
				member->releaseMelee(0);
			entry.m_state = 0;
			entry.m_needsPosition = false;
		}
		Pathfinder *pathfinder = TheAI->m_pathfinder;
		pathfinder->updateGoal003E9720(member, &entry.m_position, member->getLayer(), HORDE_CPP, 0x19de);
		entry.m_needsPosition = false;
		m_entries[index] = entry;
		if (budget < 1)
			break;
	}
	m_force = false;
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@HPBDH@Z=?j_000294e2@@YAXXZ")
