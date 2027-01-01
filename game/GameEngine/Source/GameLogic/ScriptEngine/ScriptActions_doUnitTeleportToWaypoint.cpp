// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
// Open-BFME: UNIT_TELEPORT_TO_WAYPOINT handler at retail RVA 0x002F7220.

#include "StringInline.h"

#include "../../../Include/Common/ScalarTypes.h"

class Object;
class Waypoint;

class BfmeAsciiStringArg : public AsciiString
{
public:
	BfmeAsciiStringArg(const AsciiString &that) : AsciiString(that) {}
	~BfmeAsciiStringArg();
};

class BFMERetailScriptEngineVTable
{
public:
	virtual void _slot00() = 0;
	virtual void _slot01() = 0;
	virtual void _slot02() = 0;
	virtual void _slot03() = 0;
	virtual void _slot04() = 0;
	virtual void _slot05() = 0;
	virtual void _slot06() = 0;
	virtual void _slot07() = 0;
	virtual void _slot08() = 0;
	virtual void _slot09() = 0;
	virtual void _slot10() = 0;
	virtual void _slot11() = 0;
	virtual void _slot12() = 0;
	virtual void _slot13() = 0;
	virtual void _slot14() = 0;
	virtual void _slot15() = 0;
	virtual void _slot16() = 0;
	virtual void _slot17() = 0;
	virtual void _slot18() = 0;
	virtual void _slot19() = 0;
	virtual void _slot20() = 0;
	virtual void _slot21() = 0;
	virtual void _slot22() = 0;
	virtual void _slot23() = 0;
	virtual void _slot24() = 0;
	virtual void _slot25() = 0;
	virtual Object *getUnitNamed(const AsciiString &name) = 0;
};

class TerrainLogicVTable
{
public:
	virtual void _slot00() = 0;
	virtual void _slot01() = 0;
	virtual void _slot02() = 0;
	virtual void _slot03() = 0;
	virtual void _slot04() = 0;
	virtual void _slot05() = 0;
	virtual void _slot06() = 0;
	virtual void _slot07() = 0;
	virtual void _slot08() = 0;
	virtual void _slot09() = 0;
	virtual void _slot10() = 0;
	virtual void _slot11() = 0;
	virtual void _slot12() = 0;
	virtual void _slot13() = 0;
	virtual void _slot14() = 0;
	virtual void _slot15() = 0;
	virtual void _slot16() = 0;
	virtual void _slot17() = 0;
	virtual void _slot18() = 0;
	virtual void _slot19() = 0;
	virtual void _slot20() = 0;
	virtual void _slot21() = 0;
	virtual void _slot22() = 0;
	virtual void _slot23() = 0;
	virtual void _slot24() = 0;
	virtual void _slot25() = 0;
	virtual void _slot26() = 0;
	virtual void _slot27() = 0;
	virtual void _slot28() = 0;
	virtual void _slot29() = 0;
	virtual void _slot30() = 0;
	virtual Waypoint *getWaypointByName(BfmeAsciiStringArg name) = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptEngine.h
class ScriptEngine : public BFMERetailScriptEngineVTable
{
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class TerrainLogic : public TerrainLogicVTable
{
};

extern ScriptEngine *TheScriptEngine;
extern TerrainLogic *TheTerrainLogic;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Source/math/MathCoord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class Waypoint
{
private:
	char m_beforePosition[0xc];

public:
	Coord3D m_position;
};

class BfmePosTP;

class BfmeHostTP
{
public:
	void bfmeSetPositionTP(const BfmePosTP *position, Bool unknown);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptActions.h
class ScriptActions
{
protected:
	void doUnitTeleportToWaypoint(const AsciiString &unitName,
		const AsciiString &waypointName);
};

void ScriptActions::doUnitTeleportToWaypoint(const AsciiString &unitName,
	const AsciiString &waypointName)
{
	Object *object = TheScriptEngine->getUnitNamed(unitName);
	if (object)
	{
		Waypoint *waypoint = TheTerrainLogic->getWaypointByName(waypointName);
		if (waypoint)
		{
			const BfmePosTP *position = (const BfmePosTP *)&waypoint->m_position;
			((BfmeHostTP *)object)->bfmeSetPositionTP(position, false);
		}
	}
}
