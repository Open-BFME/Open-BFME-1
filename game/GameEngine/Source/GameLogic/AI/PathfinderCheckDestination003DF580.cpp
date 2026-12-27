// cl: /DNDEBUG /MD
//
// Retail 0x003DF580 (2029 bytes, ret 0x20): the Pathfinder destination test
// behind the matched six-argument wrapper at 0x003E6E90. The trace string at
// 0x010EEA60 calls it "Pathfinder::CheckDestination"; the member keeps its
// address name because 0x003DD7A0 already holds checkDestination and nothing
// shows BFME kept two overloads of that name.
//
// It is the Zero Hour checkDestination cell walk plus the BFME rules: horde
// objects (template +D4 bit 12) use radius 1 off the ground layer and in narrow
// passages, "path through infantry" objects (+D4 bit 28) may pass infantry,
// human controlled objects must stay in the logical extent, argument seven
// counts allied goal cells and argument eight skips the unit lookup.
//
// The override walker has a visible body, as in retail's pathfinder TU, so the
// trace flag and sink stay in registers across it. The "BEGIN cell iteration"
// trace reads the sink again for the call instead of reusing the tested value;
// a volatile read of the same global reproduces it.
#include "../../../Include/Common/ScalarTypes.h"
typedef unsigned int ObjectID;

const ObjectID INVALID_ID = 0;

#include "../../../../Libraries/Include/Lib/ICoord2D.h"
// isInRegion and has stay declared: register choice in the big body follows the
// number of members declared here (either one alone differs by two loads).
struct IRegion2D { ICoord2D lo, hi;
	Bool isInRegion(Int x, Int y) const { return x >= lo.x && x <= hi.x && y >= lo.y && y <= hi.y; }
	__forceinline Bool has(Int x, Int y) const { return x >= lo.x && x <= hi.x && y >= lo.y && y <= hi.y; }
	Bool contains(Int x0, Int x1, Int y0, Int y1) const { return x0 >= lo.x && x1 <= hi.x && y0 >= lo.y && y1 <= hi.y; }
};
#include "../../../../Libraries/Include/Lib/Coord3D.h"

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
enum Relationship { ENEMIES = 0, NEUTRAL = 1, ALLIES = 2 };

class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern bool Glo012F0239;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *, const char *, ...);

#define CHECKDEST_LOG(args) \
	do { if (Glo012F0239 && TheCRCParameterCheck) bfmeRetailCritterDesyncLog args; } while (0)

extern "C" void __identifier("?bfmeIsComputerControlled@Object@@QBE_NXZ")();
extern "C" void __identifier("?m@Gen_0026f940@@QAEHXZ")();
extern "C" void __identifier("?isAircraftThatAdjustsDestination@AIUpdateInterface@@QBE_NXZ")();
extern "C" void __identifier("?isKindOf@Thing@@QBE_NW4KindOfType@@@Z")();
extern "C" void __identifier("?crushPolicy@Object@@QBE_NPAV1@W4CrushSquishTestType@@@Z")();

class Rva003DF580Call {};
template<class P> __forceinline P rva003DF580Pmf(void (*f)())
{
	union { void (*raw)(); P member; } u;
	u.raw = f;
	return u.member;
}
#define RVA003DF580_CALL(T,obj,fn) (((Rva003DF580Call*)(obj))->*rva003DF580Pmf<T>(fn))

class Overridable
{
public:
	__declspec(noinline) const Overridable *getFinalOverride() const;
	Int m_unknown00;
	Overridable *m_override;
};
inline const Overridable *Overridable::getFinalOverride() const
{
	if (m_override) return m_override->getFinalOverride();
	return this;
}

struct Rva003DF580AsciiData { char m_pad[8]; char m_chars[1]; };
struct Rva003DF580Template : public Overridable
{
	char m_pad08[0x20 - 8];
	Rva003DF580AsciiData *m_name;
	char m_pad24[0xc8 - 0x24];
	unsigned int m_flagsC8;
	unsigned int m_flagsCC;
	unsigned int m_flagsD0;
	unsigned int m_flagsD4;
	const char *getNameStr() const { return m_name ? m_name->m_chars : ""; }
};

class Rva003DF580AI {};

class Object
{
public:
	Relationship getRelationship(const Object *that) const;

	Rva003DF580Template *getTemplate() const
	{
		const Overridable *t = *(Overridable * volatile *)&m_template;
		if (t && t->m_override) t = t->m_override->getFinalOverride();
		return (Rva003DF580Template *)t;
	}
	ObjectID getID() const { return m_id; }
	Rva003DF580AI *getAI() const { return m_ai; }

	void *m_vtable;
	Rva003DF580Template *m_template;
	char m_pad08[0x74 - 8];
	ObjectID m_id;
	char m_pad78[0x204 - 0x78];
	Rva003DF580AI *m_ai;
};

typedef Bool (Rva003DF580Call::*Rva001BE410)() const;
typedef Int (Rva003DF580Call::*Rva0026F940)();
typedef Bool (Rva003DF580Call::*Rva00271450)() const;
typedef Bool (Rva003DF580Call::*Rva001CC790)(const Object *, Int) const;
typedef Bool (Rva003DF580Call::*Rva000A2CF0)(Int) const;

class GameLogic
{
public:
	Object *findObjectByID(Int id);
};
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

class TerrainLogic
{
public:
	virtual void slot0(); virtual void slot1(); virtual void slot2();
	virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6();
	virtual Real getLayerHeight(Real x, Real y, PathfindLayerEnum layer, Coord3D *normal = 0, Bool clip = true) const;
	virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
	virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
	virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
	virtual void slot44(); virtual void slot45(); virtual void slot46();
	virtual Bool slot47(const Coord3D *pos);
};
extern TerrainLogic *TheTerrainLogic;

struct PathfindCellInfo
{
	char m_pad00[0x14];
	ObjectID m_goalUnitID;
	char m_pad18[4];
	ObjectID m_goalAircraftID;
	ObjectID m_obstacleID;
};

class PathfindCell
{
public:
	Int getType() const { return m_packed & 7; }
	Int getFlags() const { return m_packed & 0x38; }
	unsigned char getAircraftGoalByte() const { return (unsigned char)(m_packed >> 19); }
	unsigned char getPlayerImpassableByte() const { return (unsigned char)(m_packed >> 21); }
	ObjectID getGoalUnit() const { return m_info ? m_info->m_goalUnitID : INVALID_ID; }
	ObjectID getGoalAircraft() const { return m_info ? m_info->m_goalAircraftID : INVALID_ID; }
	Bool isObstaclePresent(ObjectID id) const
	{
		if (id != INVALID_ID && m_info && m_info->m_obstacleID == id) return true;
		return false;
	}

	PathfindCellInfo *m_info;
	Int m_unused04;
	Int m_unused08;
	unsigned int m_packed;
};

class PathfindLayer
{
public:
	PathfindCell *getCell(Int x, Int y);
private:
	unsigned char m_body[0x44];
};

class Pathfinder
{
public:
	Bool rva003DF580(const Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer,
		Int iRadius, Bool centerInCell, Int *allyGoalCount, Bool skipUnitCheck);

	PathfindCell *getCell(PathfindLayerEnum layer, Int x, Int y)
	{
		if (x >= m_extent.lo.x && x <= m_extent.hi.x &&
			y >= m_extent.lo.y && y <= m_extent.hi.y)
		{
			PathfindCell *cell = 0;
			if (layer > LAYER_GROUND && layer <= 15)
			{
				cell = m_layers[layer].getCell(x, y);
				if (cell)
					return cell;
			}
			return &m_map[x][y];
		}
		else
		{
			return 0;
		}
	}

	unsigned char m_prefix[0x10];
	PathfindCell **m_map;
	IRegion2D m_extent;
	IRegion2D m_logicalExtent;
	unsigned char m_mid[0x85c - 0x34];
	PathfindLayer m_layers[16];
};

// Pick-any like the copy that PathfinderFindAttackPath.cpp compiles for its own use.
inline __declspec(noinline) Bool Pathfinder::rva003DF580(const Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer,
	Int iRadius, Bool centerInCell, Int *allyGoalCount, Bool skipUnitCheck)
{
	CHECKDEST_LOG((TheCRCParameterCheck,
		"          Pathfinder::CheckDestination called with: obj=%s(%d), cell=%d,%d, layer=%d, iRadius=%d, centerInCell=%s",
		obj->getTemplate()->getNameStr(), obj->getID(), cellX, cellY, layer, iRadius,
		centerInCell ? "TRUE" : "FALSE"));

	Bool ursurpAllyGoalCells = false;
	Bool canPathThroughInfantry = false;
	if (obj->getTemplate()->m_flagsD4 & 0x1000)
	{
		CHECKDEST_LOG((TheCRCParameterCheck, "          horde"));
		if (layer == LAYER_GROUND && !skipUnitCheck)
		{
			CHECKDEST_LOG((TheCRCParameterCheck, "          layer is LAYER_GROUND"));
			Coord3D pos;
			pos.x = ((Real)cellX + 0.5f) * 10.0f;
			pos.y = ((Real)cellY + 0.5f) * 10.0f;
			pos.z = TheTerrainLogic->getLayerHeight(pos.x, pos.y, LAYER_GROUND);
			if (TheTerrainLogic->slot47(&pos))
			{
				CHECKDEST_LOG((TheCRCParameterCheck, "          narrow passage area"));
				iRadius = 1;
				centerInCell = true;
			}
		}
		else
		{
			CHECKDEST_LOG((TheCRCParameterCheck, "          layer != LAYER_GROUND, layer=%d", layer));
			iRadius = 1;
			centerInCell = true;
		}
		ursurpAllyGoalCells = true;
	}
	else if (obj->getTemplate()->m_flagsD4 & 0x10000000)
	{
		CHECKDEST_LOG((TheCRCParameterCheck, "          I'm a path through infantry kindof"));
		canPathThroughInfantry = true;
		ursurpAllyGoalCells = true;
	}

	if ((obj->getTemplate()->m_flagsD0 & 0x2000000) &&
		(obj->getTemplate()->m_flagsC8 & 0x100) &&
		layer != LAYER_GROUND)
	{
		iRadius = 1;
		centerInCell = false;
	}

	Int numCellsAbove = iRadius;
	if (centerInCell) ++numCellsAbove;

	if (RVA003DF580_CALL(Rva001BE410, obj, __identifier("?bfmeIsComputerControlled@Object@@QBE_NXZ"))())
	{
		CHECKDEST_LOG((TheCRCParameterCheck, "          human controlled"));
		if (!m_logicalExtent.contains(cellX - iRadius, cellX + numCellsAbove, cellY - iRadius, cellY + numCellsAbove))
		{
			CHECKDEST_LOG((TheCRCParameterCheck, "            returning false"));
			return false;
		}
	}

	Bool checkForAircraft = false;
	ObjectID ignoreId = INVALID_ID;
	ObjectID objID = INVALID_ID;
	Int i, j;
	Rva003DF580AI *ai = obj->getAI();
	if (ai)
	{
		CHECKDEST_LOG((TheCRCParameterCheck, "          I have an AI"));
		ignoreId = RVA003DF580_CALL(Rva0026F940, obj->getAI(), __identifier("?m@Gen_0026f940@@QAEHXZ"))();
		checkForAircraft = RVA003DF580_CALL(Rva00271450, obj->getAI(), __identifier("?isAircraftThatAdjustsDestination@AIUpdateInterface@@QBE_NXZ"))();
		objID = obj->getID();
	}
	*allyGoalCount = 0;

	CHECKDEST_LOG((*(CRCParameterCheck *volatile *)&TheCRCParameterCheck,
		"          BEGIN cell iteration (deep innards), i from %d to %d, j from %d to %d",
		cellX - iRadius, cellX + numCellsAbove, cellY - iRadius, cellY + numCellsAbove));

	for (i = cellX - iRadius; i < cellX + numCellsAbove; i++)
	{
		for (j = cellY - iRadius; j < cellY + numCellsAbove; j++)
		{
			PathfindCell *cell = getCell(layer, i, j);
			if (cell)
			{
				if (checkForAircraft)
				{
					if (!(cell->getAircraftGoalByte() & 1)) continue;
					if (cell->getGoalAircraft() == objID) continue;
					CHECKDEST_LOG((TheCRCParameterCheck, "          checkForAircraft=TRUE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 5)
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_IMPASSABLE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if ((cell->getPlayerImpassableByte() & 1) && RVA003DF580_CALL(Rva001BE410, obj, __identifier("?bfmeIsComputerControlled@Object@@QBE_NXZ"))())
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is playerImpassable and obj is human controlled, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 2)
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_CLIFF, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 4)
				{
					if (cell->isObstaclePresent(ignoreId))
						continue;
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_OBSTACLE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 5)
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_IMPASSABLE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 6)
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_IMPASSABLE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getFlags() == 0)
					continue;
				ObjectID goalUnitID = cell->getGoalUnit();
				if (goalUnitID == objID)
					continue;
				else if (ignoreId == goalUnitID)
					continue;
				else if (goalUnitID != INVALID_ID)
				{
					if (skipUnitCheck)
						continue;
					Object *unit = TheBfmeGameLogic->findObjectByID(goalUnitID);
					if (unit)
					{
						if (obj->getRelationship(unit) == ALLIES)
						{
							if (!ursurpAllyGoalCells)
							{
								CHECKDEST_LOG((TheCRCParameterCheck, "          cell is !ursurpAllyGoalCells, return false: i=%d, j=%d", i, j));
								return false;
							}
							(*allyGoalCount)++;
							continue;
						}
						if (cell->getFlags() == 0x18)
						{
							if (!RVA003DF580_CALL(Rva001CC790, obj, __identifier("?crushPolicy@Object@@QBE_NPAV1@W4CrushSquishTestType@@@Z"))(unit, 2))
							{
								if (!canPathThroughInfantry)
								{
									CHECKDEST_LOG((TheCRCParameterCheck, "          !canPathThroughInfantry, return false: i=%d, j=%d", i, j));
									return false;
								}
								if (!RVA003DF580_CALL(Rva000A2CF0, unit, __identifier("?isKindOf@Thing@@QBE_NW4KindOfType@@@Z"))(8))
								{
									CHECKDEST_LOG((TheCRCParameterCheck, "          Sorry no luck (not infantry), return false: i=%d, j=%d", i, j));
									return false;
								}
							}
						}
					}
				}
			}
			else
			{
				CHECKDEST_LOG((TheCRCParameterCheck, "          OFF THE MAP, return false: i=%d, j=%d", i, j));
				return false;
			}
		}
	}
	return true;
}

// ?forcePathfinderCheck003DF580@@YAPAXXZ absent-from-retail
// Emits the pick-any body above for the link.
void *forcePathfinderCheck003DF580() { Bool (Pathfinder::*f)(const Object *, Int, Int, PathfindLayerEnum, Int, Bool, Int *, Bool) = &Pathfinder::rva003DF580; return *(void **)&f; }
