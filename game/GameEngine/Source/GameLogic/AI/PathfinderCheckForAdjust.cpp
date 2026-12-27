// ?checkForAdjustRva003F0F40@Pathfinder@@QAE_NPAVObject@@ABVLocomotorSet@@_NHHW4PathfindLayerEnum@@H2PAUCoord3D@@PBU5@MPAPAXH@Z
// cl: /DNDEBUG /MD /EHsc /GF /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail RVA 0x003F0F40, 1496 bytes, ret 0x34 at +0x5D5.
//
// Pathfinder::checkForAdjust: tests whether an object may use a cell as its
// adjusted destination. BFME adds diagnostic logging, a layer footprint test
// and an original-height test to the Zero Hour body.
//
// BFME 1 evidence: the diagnostic string names Pathfinder::CheckForAdjust and
// each argument. The matched TightenPathCallback passes the same thirteen stack
// words. The address stays in the name because tools/ilt_oracle.py contradicts
// the spellings tried so far. Structure from Open-BFME-2
// Pathfinder::CheckForAdjust (retail 0x002F52A7 there).
//
// Two things decide the first log block. /GF merges the "TRUE" and "FALSE"
// literals, so each address is loaded once. Reading the ID through getID() and
// the template through the early-return accessor makes VC7.1 load the object
// before the flag test and keep cellY on the stack.

#include <math.h>
#pragma intrinsic(fabs)
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

class CRCParameterCheck;

extern bool Glo012F0239;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];
#define Rva006A16B0Empty __identifier("?g_bfmeEmptyAscii@@3QBDB")
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *context, const char *format, ...);

#define CRITTER_DESYNC_LOG(args)                                                                             \
	if (Glo012F0239 && TheCRCParameterCheck)                                                                 \
	bfmeRetailCritterDesyncLog args

#include "ascii_string.h"

class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride(void) const;

	Overridable *m_nextOverride;
	char m_pad08[0x18];
	AsciiString m_name;
};

#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct IRegion2D
{
	ICoord2D lo, hi;
};

enum ObjectID
{
	INVALID_ID = 0
};
enum KindOfType
{
	KINDOF_AIRCRAFT = 12
};

class LocomotorSet
{
public:
	char m_pad00[0x18];
	AsciiString m_name;
};

class Thing
{
public:
	bool isKindOf(KindOfType kind) const;
};

class Object : public Thing
{
public:
	char m_pad00[4];
	Overridable *m_template;
	char m_pad08[0x30];
	Coord3D m_position;
	char m_pad44[0x30];
	Int m_id;

	Int getID() const { return m_id; }
	const Overridable *getTemplate(void) const
	{
		if (!m_template)
			return 0;
		if (m_template->m_nextOverride)
			return m_template->m_nextOverride->getFinalOverride();
		return m_template;
	}
};

class PathfindCell
{
public:
	Int getLayer(void) const { return (m_word >> 6) & 0x3f; }
	Int getType(void) const { return m_word & 7; }

private:
	char m_pad00[0x0c];
	unsigned int m_word;
};

class Pathfinder
{
public:
	Bool checkForAdjustRva003F0F40(Object *obj, const LocomotorSet &set, Bool isHuman, Int cellX, Int cellY,
	                               PathfindLayerEnum layer, Int radius, Bool center, Coord3D *dest,
	                               const Coord3D *groupDest, Real originalZ, void **options, Int onlyIfLayer);

	PathfindCell *getCell(PathfindLayerEnum layer, Int x, Int y);
	Bool rva003DF580(const Object *obj, Int x, Int y, PathfindLayerEnum layer, Int radius, Bool center,
	                 Int *options, Bool a8);
	bool slowDoesPathExistRva003EDF90(Object *obj, const Coord3D *from, const Coord3D *to,
	                                  ObjectID ignoreObject);

protected:
	void adjustCoordToCell(Int x, Int y, Bool center, Coord3D &pos, PathfindLayerEnum layer);

	char m_pad00[0x24];
	IRegion2D m_logicalExtent;
};

Bool Pathfinder::checkForAdjustRva003F0F40(Object *obj, const LocomotorSet &loco, Bool isHuman, Int cellX,
                                           Int cellY, PathfindLayerEnum layer, Int radius, Bool center,
                                           Coord3D *dest, const Coord3D *groupDest, Real originalZ,
                                           void **options, Int onlyIfLayer)
{
	CRITTER_DESYNC_LOG((
	    TheCRCParameterCheck,
	    "\t\t  Pathfinder::CheckForAdjust called with: obj=%s(%d), loco=%s, isHuman=%s, cell=%d,%d, layer=%d, iRadius=%d, center=%s, groupDest=%g,%g,%g, originalZ=%g, onlyIfLayer=%d",
	    obj->getTemplate()->m_name.str(), obj->getID(), loco.m_name.str(), isHuman ? "TRUE" : "FALSE", cellX,
	    cellY, layer, radius, center ? "TRUE" : "FALSE", groupDest ? groupDest->x : -1.0f,
	    groupDest ? groupDest->y : -1.0f, groupDest ? groupDest->z : -1.0f, originalZ, onlyIfLayer));
	PathfindCell *cell = getCell(layer, cellX, cellY);
	if (!cell)
	{
		CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        cellP is NULL, return FALSE."));
		return false;
	}
	if (cell->getType() == 2)
	{
		CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        cellP is CLIFF, return FALSE."));
		return false;
	}
	if (isHuman)
	{
		CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        isHuman is TRUE"));
		if (cellX < m_logicalExtent.lo.x || cellY < m_logicalExtent.lo.y || cellX > m_logicalExtent.hi.x ||
		    cellY > m_logicalExtent.hi.y)
		{
			CRITTER_DESYNC_LOG((TheCRCParameterCheck,
			                    "        cell %d,%d is outside m_logicalExtent lo:%d,%d hi:%d,%d", cellX,
			                    cellY, m_logicalExtent.lo.x, m_logicalExtent.lo.y, m_logicalExtent.hi.x,
			                    m_logicalExtent.hi.y));
			return false;
		}
	}
	if (!rva003DF580(obj, cellX, cellY, layer, radius, center, (Int *)options, 0))
	{
		CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        CheckDestination failed, return false"));
		return false;
	}
	CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        CheckDestination passed"));
	Coord3D adjustDest;
	adjustCoordToCell(cellX, cellY, center, adjustDest, (PathfindLayerEnum)cell->getLayer());
	if (!obj->isKindOf(KINDOF_AIRCRAFT))
	{
		CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        object is not kindof aircraft"));
		if (onlyIfLayer)
		{
			CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        onlyIfLayer=%d", onlyIfLayer));
			Int extraRadius = radius;
			if (center)
				extraRadius = radius + 1;
			for (Int i = cellX - radius; i < cellX + extraRadius; ++i)
			{
				for (Int j = cellY - radius; j < cellY + extraRadius; ++j)
				{
					PathfindCell *ground = getCell((PathfindLayerEnum)onlyIfLayer, i, j);
					if (!ground || ground->getLayer() != onlyIfLayer)
					{
						if (Glo012F0239)
						{
							if (ground)
							{
								if (TheCRCParameterCheck)
									bfmeRetailCritterDesyncLog(
									    TheCRCParameterCheck,
									    "        ground unit failed iteration: i=%d, j=%d, cell=VALID, cellLayer=%d, onlyIfLayer",
									    i, j, ground->getLayer(), onlyIfLayer);
							}
							else
							{
								if (TheCRCParameterCheck)
									bfmeRetailCritterDesyncLog(
									    TheCRCParameterCheck,
									    "        ground unit failed iteration: i=%d, j=%d, cell=NULL, onlyIfLayer",
									    i, j, onlyIfLayer);
							}
						}
						return false;
					}
				}
			}
		}
		if (originalZ > 0.0f && fabs(adjustDest.z - originalZ) > 50.0f)
		{
			CRITTER_DESYNC_LOG(
			    (TheCRCParameterCheck,
				 "        MinasTirith check failed, return FALSE: originalZ=%g, adjustDest.z=%g", originalZ,
				 adjustDest.z));
			return false;
		}
		Bool adjustedPathExists =
		    slowDoesPathExistRva003EDF90(obj, &obj->m_position, &adjustDest, INVALID_ID);
		CRITTER_DESYNC_LOG(
		    (TheCRCParameterCheck, "        adjustedPathExists=%s", adjustedPathExists ? "TRUE" : "FALSE"));
		if (!slowDoesPathExistRva003EDF90(obj, &obj->m_position, dest, INVALID_ID))
		{
			CRITTER_DESYNC_LOG(
			    (TheCRCParameterCheck, "        QuickDoesPathExist1 fails. Try adjusted destination"));
			if (slowDoesPathExistRva003EDF90(obj, dest, &adjustDest, INVALID_ID))
			{
				CRITTER_DESYNC_LOG(
				    (TheCRCParameterCheck, "        QuickDoesPathExist2 succeeds. adjustedPathExists"));
				adjustedPathExists = true;
			}
		}
		else
		{
			CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        QuickDoesPathExist1 succeeds"));
		}
		if (!adjustedPathExists)
		{
			CRITTER_DESYNC_LOG(
			    (TheCRCParameterCheck, "        returning false because adjustedPathExists is false"));
			return false;
		}
	}
	CRITTER_DESYNC_LOG((TheCRCParameterCheck, "        dest calculated to be %g,%g,%g and returning true",
	                    adjustDest.x, adjustDest.y, adjustDest.z));
	*dest = adjustDest;
	return true;
}
