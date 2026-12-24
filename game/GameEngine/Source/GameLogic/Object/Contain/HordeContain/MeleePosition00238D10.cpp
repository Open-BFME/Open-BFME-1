// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x00238D10 (1726 bytes, ret 0x1c): looks for a free spot from which a
// horde member can reach its melee target. Rings of path cells around the member
// are tried from the inside out, and the reachable spot closest to the target wins.

#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>
#include <math.h>

#include "../../../../../../Libraries/Include/Lib/Coord3D.h"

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

enum PathfindLayerEnum
{
	LAYER_INVALID = 0,
	LAYER_WALL = 0x10
};
enum WeaponSlotType { PRIMARY_WEAPON };
typedef unsigned int ObjectID;
class Object;

class Weapon
{
public:
	bool isGoalPosWithinAttackRange(const Object *source, const Coord3D *goal, const Object *target, const Coord3D *targetPos, int extra) const;
};

struct AIView00238D10
{
	unsigned char m_pad000[0x1b8];
	int m_validSurfaces;
};

class Object
{
public:
	int getLayer(void) const;
	Weapon *getCurrentWeapon(WeaponSlotType *slot);
	const Coord3D *getPosition(void) const { return &m_position; }
	AIView00238D10 *getAI(void) const { return m_ai; }

	unsigned char m_pad000[0x38];
	Coord3D m_position;
	unsigned char m_pad044[0x204 - 0x44];
	AIView00238D10 *m_ai;
	unsigned char m_pad208[0x214 - 0x208];
	int m_hordeID;
};

class Pathfinder
{
public:
	void snapPosition(Object *object, Coord3D *position);
	bool Rva003DF250(Object *object, Coord3D *position);
	int lineClear(Object *object, int surfaces, PathfindLayerEnum layer, const Coord3D *from, const Coord3D *to);
protected:
	void getRadiusAndCenter(const Object *object, int &radius, bool &center);
	friend class MeleePosition00238D10;
};
class Rva003E4680Pathfinder
{
public:
	// Counts the units whose goal overlaps this position and lists their ids.
	int rva003E4680(Object *object, const Coord3D *position, ObjectID *ids);
};

class AI
{
public:
	Pathfinder *pathfinder(void) const { return m_pathfinder; }
	unsigned char m_pad000[0x0c];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

class TerrainLogic
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18();
	virtual float getLayerHeight(float x, float y, PathfindLayerEnum layer, Coord3D *normal, bool clip);
	PathfindLayerEnum getLayerForDestination(Object *object, const Coord3D *position);
};
extern TerrainLogic *TheTerrainLogic;

struct Rva00367E30Logic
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
class GameLogic;
extern GameLogic *TheGameLogic;
static inline Rva00367E30Logic *gameLogic00238D10(void) { return (Rva00367E30Logic *)TheGameLogic; }

class MeleePosition00238D10
{
public:
	bool findPosition00238D10(Object *member, Coord3D *result, Object *target, const Coord3D *targetPos,
		bool unused, int *frames, bool allowOverlap);
};

bool MeleePosition00238D10::findPosition00238D10(Object *member, Coord3D *result, Object *target, const Coord3D *targetPos,
	bool unused, int *frames, bool allowOverlap)
{
	PathfindLayerEnum layer = (PathfindLayerEnum)member->getLayer();
	AIView00238D10 *ai = member->getAI();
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
	bool overlapping = ((Rva003E4680Pathfinder *)TheAI->pathfinder())->rva003E4680(member, member->getPosition(), overlapIds) > 0;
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
						if (((Rva003E4680Pathfinder *)TheAI->pathfinder())->rva003E4680(member, &cand, ids) == 2)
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
