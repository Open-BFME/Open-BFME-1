// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport
//
// Pathfinder::findPath, retail RVA 0x003F2F60, 1016 bytes.
//
// The CritterDesync traces inside the body name the method
// ("Pathfinder::FindPath() called") and the callees it reaches.  Zero Hour twin:
// GameLogic/AI/AIPathfind.cpp, Pathfinder::findPath.  BFME adds the traces and
// clips a copy of both end points before it picks the destination cell.
//
// The views below are local to this file: the vendored headers have the Zero
// Hour layout of Pathfinder and LocomotorSet.
//
// The stack layout depends on scope.  The clipped start point and the
// destination cell live in sibling blocks and share a slot, and the destination
// check as a whole sits in a block that ends before isHuman.
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include <vector>
extern "C" void __identifier("?rva003EEB90@Pathfinder@@QAEPAVPath@@_NHPAVObject@@PBUCoord3D@@200@Z")() throw(...);

class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern bool Glo012F0239;			///< the desync trace is switched on
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *, const char *, ...);

extern "C" char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];		///< the shared empty string
#define Rva006A16B0Empty __identifier("?g_bfmeEmptyAscii@@3QBDB")

// The payload pointer is the only member; the characters start eight bytes in.
class BfmeAsciiString
{
public:
	const char *str() const
	{
		if (m_data)
			return m_data + 8;
		return Rva006A16B0Empty;
	}

private:
	const char *m_data;
};

class BfmeOverridable
{
public:
	__declspec(noinline) BfmeOverridable *friend_getFinalOverride()
	{
		if (m_nextOverride)
			return m_nextOverride->friend_getFinalOverride();
		return this;
	}

	void *m_vtable;
	BfmeOverridable *m_nextOverride;
};

class FindPathThingTemplate : public BfmeOverridable
{
public:
	const BfmeAsciiString &getName() const { return m_nameString; }

private:
	char m_unmodelled08[0x20 - 8];
	BfmeAsciiString m_nameString;					///< this+0x20
};

enum PlayerType { PLAYER_HUMAN = 0, PLAYER_COMPUTER = 1 };

class Player
{
public:
	PlayerType getPlayerType() const { return m_playerType; }

private:
	char m_unmodelled00[0x2c];
	PlayerType m_playerType;						///< this+0x2c
};

class LocomotorSet
{
public:
	int getValidSurfaces() const { return m_validLocomotorSurfaces; }
	const BfmeAsciiString &getName() const { return m_name; }

private:
	char m_unmodelled00[0x10];
	int m_validLocomotorSurfaces;					///< this+0x10
	int m_unmodelled14;
	BfmeAsciiString m_name;							///< this+0x18
};

inline void copyPoint(Coord3D &to, const Coord3D *from)
{
	to.x = from->x;
	to.y = from->y;
	to.z = from->z;
}

enum PathfindLayerEnum { LAYER_INVALID = 0 };

class Object
{
public:
	__forceinline FindPathThingTemplate *getTemplate() const
	{
		FindPathThingTemplate *t = m_template;
		if (t && t->m_nextOverride)
			t = (FindPathThingTemplate *)t->m_nextOverride->friend_getFinalOverride();
		return t;
	}
	Player *getControllingPlayer() const;

private:
	void *m_vtable;
	FindPathThingTemplate *m_template;				///< this+0x04
};

class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination(Object *, const Coord3D *);
};

extern TerrainLogic *TheTerrainLogic;

class Path
{
protected:
	virtual ~Path();

	friend class Pathfinder;
};

// The zone manager's block grid; these two set the blocks' passable flags.
class BfmeGridAL
{
public:
	void bfmeClearAL();
	void bfmeFillAL();

private:
	char m_unmodelled00[0x242d0 - 0xc9c];
};

extern "C" void __identifier("?rva003DF580@Pathfinder@@QAE_NPBVObject@@HHW4PathfindLayerEnum@@H_NPAH2@Z")() throw(...);
extern "C" void __identifier("?slowDoesPathExistRva003EDF90@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@1W4ObjectID@@@Z")() throw(...);
class Pathfinder
{
private:
	virtual Path *findPath(Object *obj, const LocomotorSet &locomotorSet,
		const Coord3D *from, const Coord3D *rawTo);

public:
	__forceinline bool clientSafeQuickDoesPathExistRva003EDF90(Object *a1, const Coord3D *a2, const Coord3D *a3, int a4)
	{
		union { void (*symbol)(); bool (Pathfinder::*member)(Object *, const Coord3D *, const Coord3D *, int); } call;
		call.symbol = &__identifier("?slowDoesPathExistRva003EDF90@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@1W4ObjectID@@@Z");
		return (this->*call.member)(a1, a2, a3, a4);
	}
	void clip(Coord3D *from, Coord3D *to);
	bool worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex);
	__forceinline bool checkDestinationRva003DF580(Object *a1, int a2, int a3, PathfindLayerEnum a4, int a5, bool a6, int **a7, int a8)
	{
		union { void (*symbol)(); bool (Pathfinder::*member)(Object *, int, int, PathfindLayerEnum, int, bool, int **, int); } call;
		call.symbol = &__identifier("?rva003DF580@Pathfinder@@QAE_NPBVObject@@HHW4PathfindLayerEnum@@H_NPAH2@Z");
		return (this->*call.member)(a1, a2, a3, a4, a5, a6, a7, a8);
	}
	__forceinline Path * internalFindHierarchicalPathRva003EEB90(bool a0, int a1, Object * a2, const Coord3D * a3, const Coord3D * a4, bool a5, bool a6) { union { void (*raw)(); Path * (Pathfinder::*call)(bool, int, Object *, const Coord3D *, const Coord3D *, bool, bool); } u; u.raw = __identifier("?rva003EEB90@Pathfinder@@QAEPAVPath@@_NHPAVObject@@PBUCoord3D@@200@Z"); return (this->*u.call)(a0, a1, a2, a3, a4, a5, a6); }

protected:
	void getRadiusAndCenter(const Object *, int &, bool &);
	virtual Path *internalFindPath(Object *, const LocomotorSet &, const Coord3D *, const Coord3D *);

private:
	char m_unmodelled04[0xc9c - 4];
	BfmeGridAL m_zoneManager;						///< this+0x0c9c
	char m_unmodelled242d0[0x2470c - 0x242d0];
	std::vector<Coord3D> m_hierPoints;				///< this+0x2470c
};

Path *Pathfinder::findPath(Object *obj, const LocomotorSet &locomotorSet,
	const Coord3D *from, const Coord3D *rawTo)
{
	const Coord3D *fromPoint = from;
	const Coord3D *toPoint = rawTo;
	if (Glo012F0239 && TheCRCParameterCheck)
	{
		bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
			"CritterDesync:    Pathfinder::FindPath() called");
		if (TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"    obj=%s, locomotorSet=%s, from=%g,%g,%g, to=%g,%g,%g",
				obj->getTemplate()->getName().str(),
				locomotorSet.getName().str(),
				fromPoint->x, fromPoint->y, fromPoint->z, toPoint->x, toPoint->y, toPoint->z);
	}

	if (!clientSafeQuickDoesPathExistRva003EDF90(obj, fromPoint, toPoint, false))
	{
		if (Glo012F0239 && TheCRCParameterCheck)
		{
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:    QuickDoesPathExist failed, returning NULL");
			if (TheCRCParameterCheck)
				bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
					"    obj=%s, locomotorSet=%s, from=%g,%g,%g",
					obj->getTemplate()->getName().str(),
					locomotorSet.getName().str(),
					fromPoint->x, fromPoint->y, fromPoint->z, toPoint->x, toPoint->y, toPoint->z);
		}
		return 0;
	}

	{
		bool centerInCell = true;
		int radius = 0;
		getRadiusAndCenter(obj, radius, centerInCell);
		int *destinationPoints;
		Coord3D adjustTo;
		copyPoint(adjustTo, toPoint);
		{
			Coord3D adjustFrom;
			copyPoint(adjustFrom, fromPoint);
			clip(&adjustFrom, &adjustTo);
		}
		{
			ICoord2D cell;
			worldToCell(&adjustTo, &cell);
			PathfindLayerEnum destinationLayer =
				TheTerrainLogic->getLayerForDestination(obj, &adjustTo);
			if (!checkDestinationRva003DF580(obj, cell.x, cell.y, destinationLayer, radius,
					centerInCell, &destinationPoints, true))
			{
				if (Glo012F0239 && TheCRCParameterCheck != 0)
				{
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
						"CritterDesync:    CheckDestination() failed, returning NULL");
					if (TheCRCParameterCheck)
						bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
							"    obj=%s, cell=%d,%d, destinationLayer=%d, radius=%d, centerInCell=%s",
							obj->getTemplate()->getName().str(),
							cell.x, cell.y, destinationLayer, radius,
							centerInCell ? "TRUE" : "FALSE");
				}
				return 0;
			}
		}
	}

	bool isHuman = true;
	if (obj->getControllingPlayer() &&
			obj->getControllingPlayer()->getPlayerType() == PLAYER_COMPUTER)
	{
		if (Glo012F0239 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:    isHuman set to FALSE");
		isHuman = false;			// computer gets to cheat.
	}

	m_hierPoints.clear();
	m_zoneManager.bfmeClearAL();

	Path *hPat = internalFindHierarchicalPathRva003EEB90(isHuman,
		locomotorSet.getValidSurfaces(), obj, fromPoint, toPoint, false, false);
	if (hPat)
	{
		if (Glo012F0239 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:    FindHierarchicalPath succeeds");
		hPat->Path::~Path();
		::operator delete(hPat);
	}
	else
	{
		if (Glo012F0239 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:    FindHierarchicalPath fails");
		m_zoneManager.bfmeFillAL();
	}

	return Pathfinder::internalFindPath(obj, locomotorSet, fromPoint, toPoint);
}
