// cl: /DNDEBUG /MD /EHsc /I. /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// OCLSpecialPower::doSpecialPowerAtLocation, retail RVA 0x002632F0 (988 bytes with
// its switch table): slot 13 of the SpecialPowerModuleInterface table 0x010B6010.
// Zero Hour's body, plus BFME's placement from the army spawn waypoints and its
// list of upgrades granted to the owner. The slot 12 method (0x00262D60) calls it.
// `this` is the interface sub-object: -0x08 is the Object, -0x0C the module data
// and -0x10 the OCLSpecialPower module.
// Evidence: targets/game/reverse/identity_evidence/002632f0-inline-accessor-stack-slots.md
//
// The early exit in the upgrade loop is a `return`, not a `break`: the second copy
// of the vector destructor call is merged away, but its use of the vector decides
// which of the vector and `delta` gets the lower stack slot.

#define _STLP_NO_EXCEPTIONS 1
#include <new>
#include <math.h>
#include "ascii_string.h"
// Retail calls the vector copy constructor and destructor out of line.
#pragma auto_inline(off)
#include <vector>
#pragma auto_inline(on)

// class-gate: allow Coord3D the body calls the matched member GetLengthEstimate2D (0x000C3D10) and needs its visible body; the canonical Lib header is a member-less struct while the thunk order proves class Coord3D in this name
class Coord3D
{
public:
	float x;
	float y;
	float z;
	float GetLengthEstimate2D() const;
};

inline __declspec(noinline) float Coord3D::GetLengthEstimate2D() const
{
	float ax = fabs(x);
	float ay = fabs(y);
	if (ax > ay)
		return ax + 0.25f * ay;
	return ay + 0.25f * ax;
}

class ObjectCreationList;
class Player;
class UpgradeTemplate
{
public:
	int m_word0;
	int m_type;	///< 0 is a player upgrade
};

class UpgradeCenter
{
public:
	const UpgradeTemplate *findUpgrade(const AsciiString &name) const;
};
extern UpgradeCenter *TheUpgradeCenter;

enum UpgradeStatusType { UPGRADE_STATUS_COMPLETE = 2 };
class Upgrade;
class Player
{
public:
	Upgrade *addUpgrade(const UpgradeTemplate *upgrade, UpgradeStatusType status);
};

class Object
{
public:
	Player *getControllingPlayer() const;
	const Coord3D *getPosition() const { return &m_position; }

	char m_lead[0x38];
	Coord3D m_position;
	char m_gap44[0x1A4 - 0x44];
	int m_disabledMask;
};

class Rva003DAD60
{
public:
	bool adjust003DAD60(Coord3D *position);
};

class AI
{
public:
	Rva003DAD60 *pathfinder() const { return m_pathfinder; }

private:
	char m_lead[0x0C];
	Rva003DAD60 *m_pathfinder;
};
extern AI *TheAI;

class Waypoint
{
public:
	char m_lead[0x0C];
	Coord3D m_location;
};

class TerrainLogic
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30();
	virtual Coord3D findClosestEdgePoint(const Coord3D *closestTo) const;
	virtual Coord3D findFarthestEdgePoint(const Coord3D *farthestFrom) const;
	virtual void slot3C(); virtual void slot40(); virtual void slot44(); virtual void slot48();
	virtual void slot4C(); virtual void slot50(); virtual void slot54(); virtual void slot58();
	virtual void slot5C(); virtual void slot60(); virtual void slot64(); virtual void slot68();
	virtual void slot6C(); virtual void slot70(); virtual void slot74(); virtual void slot78();
	virtual Waypoint *getWaypointByName(AsciiString name);
};
extern TerrainLogic *TheTerrainLogic;

class BfmeSubBUC;
// Five-argument ObjectCreationList creation wrapper.
void bfmeGoBUC(BfmeSubBUC *ocl, void *primaryObj, void *primary, void *secondary, void *lifetime);
// Six-argument creation wrapper at 0x00262890, reached through its thunk.
extern void j_000443e1();
typedef void (__cdecl *CreateAtAngle)(const ObjectCreationList *, Object *, const Coord3D *,
	const Coord3D *, int, int);

enum OCLCreateLocType
{
	CREATE_AT_EDGE_NEAR_SOURCE,
	CREATE_AT_EDGE_NEAR_TARGET,
	CREATE_AT_EDGE_NEAR_TARGET_AND_MOVE_TO_LOCATION,
	CREATE_AT_LOCATION,
	USE_OWNER_OBJECT,
	CREATE_ABOVE_LOCATION,
	CREATE_AT_EDGE_FARTHEST_FROM_TARGET,
	CREATE_CLOSEST_TO_SPAWN_POINT
};

struct OCLSpecialPowerData
{
	char m_lead[0x220];
	OCLCreateLocType m_createLoc;
	std::vector<AsciiString> m_upgrades;
};

class SpecialPowerModuleInterface
{
public:
	virtual void slot00();
	void doSpecialPowerAtLocation(const Coord3D *loc, unsigned int commandOptions);
};

class OCLSpecialPower : public SpecialPowerModuleInterface
{
public:
	virtual void doSpecialPowerAtLocation(const Coord3D *loc, unsigned int commandOptions);
	const ObjectCreationList *findOCL() const;

private:
	Object *getObject() const { return *(Object **)((char *)this - 8); }
	const OCLSpecialPowerData *getData() const { return *(const OCLSpecialPowerData **)((char *)this - 0x0C); }
};

static const float CREATE_ABOVE_LOCATION_HEIGHT = 300.0f;

//-------------------------------------------------------------------------------------------------
/** Execute the power */
//-------------------------------------------------------------------------------------------------
void OCLSpecialPower::doSpecialPowerAtLocation(const Coord3D *loc, unsigned int commandOptions)
{
	// sanity
	if (getObject()->m_disabledMask || !loc)
		return;

	// call the base class action cause we are *EXTENDING* functionality
	SpecialPowerModuleInterface::doSpecialPowerAtLocation(loc, commandOptions);

	const ObjectCreationList *ocl = ((const OCLSpecialPower *)((char *)this - 0x10))->findOCL();

	// get the module data
	const OCLSpecialPowerData *data = getData();

	// at what point will the "deliverer" come in
	Coord3D creation;
	switch (data->m_createLoc)
	{
		case CREATE_AT_EDGE_NEAR_SOURCE:
			creation = TheTerrainLogic->findClosestEdgePoint(getObject()->getPosition());
			TheAI->pathfinder()->adjust003DAD60(&creation);
			bfmeGoBUC((BfmeSubBUC *)ocl, getObject(), &creation, (void *)loc, 0);
			break;
		case CREATE_AT_EDGE_NEAR_TARGET:
			creation = TheTerrainLogic->findClosestEdgePoint(loc);
			TheAI->pathfinder()->adjust003DAD60(&creation);
			bfmeGoBUC((BfmeSubBUC *)ocl, getObject(), &creation, 0, 0);
			break;
		case CREATE_AT_EDGE_NEAR_TARGET_AND_MOVE_TO_LOCATION:
			creation = TheTerrainLogic->findClosestEdgePoint(loc);
			TheAI->pathfinder()->adjust003DAD60(&creation);
			bfmeGoBUC((BfmeSubBUC *)ocl, getObject(), &creation, (void *)loc, 0);
			break;
		case CREATE_AT_EDGE_FARTHEST_FROM_TARGET:
			creation = TheTerrainLogic->findFarthestEdgePoint(loc);
			creation.z += CREATE_ABOVE_LOCATION_HEIGHT;
			TheAI->pathfinder()->adjust003DAD60(&creation);
			bfmeGoBUC((BfmeSubBUC *)ocl, getObject(), &creation, (void *)loc, 0);
			break;
		case CREATE_AT_LOCATION:
			// this is the case where the special power stuff originates at the location of the mouse click
			creation = *loc;
			bfmeGoBUC((BfmeSubBUC *)ocl, getObject(), &creation, 0, 0);
			break;
		case USE_OWNER_OBJECT:
			creation.x = loc->x;
			creation.y = loc->y;
			creation.z = loc->z;
			((CreateAtAngle)&j_000443e1)(ocl, getObject(), &creation, loc, 0, 0);
			break;
		case CREATE_ABOVE_LOCATION:
			// this is the case where the special power stuff originates above the location of the mouse click
			creation = *loc;
			creation.z += CREATE_ABOVE_LOCATION_HEIGHT;
			bfmeGoBUC((BfmeSubBUC *)ocl, getObject(), &creation, 0, 0);
			break;
		case CREATE_CLOSEST_TO_SPAWN_POINT:
		{
			Waypoint *points[4];
			points[0] = TheTerrainLogic->getWaypointByName(AsciiString("TopArmySpawnPoint"));
			points[1] = TheTerrainLogic->getWaypointByName(AsciiString("BottomArmySpawnPoint"));
			points[2] = TheTerrainLogic->getWaypointByName(AsciiString("LeftArmySpawnPoint"));
			points[3] = TheTerrainLogic->getWaypointByName(AsciiString("RightArmySpawnPoint"));

			int nearest = -1;
			float distance = 99999.0f;
			for (int i = 0; i < 4; ++i)
			{
				if (points[i])
				{
					float x = points[i]->m_location.x;
					float y = points[i]->m_location.y;
					Coord3D delta;
					delta.z = points[i]->m_location.z;
					delta.x = x - loc->x;
					delta.y = y - loc->y;
					delta.z -= loc->z;
					float d = delta.GetLengthEstimate2D();
					if (d < distance)
					{
						distance = d;
						nearest = i;
					}
				}
			}
			if (nearest >= 0)
			{
				creation = points[nearest]->m_location;
				creation.z += CREATE_ABOVE_LOCATION_HEIGHT;
				bfmeGoBUC((BfmeSubBUC *)ocl, getObject(), &creation, (void *)loc, 0);
			}
			break;
		}
	}

	std::vector<AsciiString> upgrades(data->m_upgrades);
	for (unsigned int i = 0; i < upgrades.size(); ++i)
	{
		const UpgradeTemplate *upgrade = TheUpgradeCenter->findUpgrade(upgrades[i]);
		if (!upgrade)
			return;
		if (upgrade->m_type == 0)
		{
			Player *player = getObject()->getControllingPlayer();
			player->addUpgrade(upgrade, UPGRADE_STATUS_COMPLETE);
		}
	}
}
