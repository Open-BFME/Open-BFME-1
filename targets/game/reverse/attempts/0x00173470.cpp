// ?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ
// partial score=0.0 date=2026-12-01
// cl: /DNDEBUG /MD
// ?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ
// Retail 0x00173470..0x001735B1 (322 B, both tails are `jmp` to the matched
// AIInternalMoveToState::onEnter thunk at 0x00021E27).
//
// The body is the sibling entry already landed at 0x001737C0
// (AIMoveToStateSA_onEnter_rva001737C0.cpp) minus its formation tail plus the
// projectile half-height block: goal-object position, the owner's kind test
// against KINDOF_PROJECTILE (0x02000000 through the Overridable override
// chain), GeometryInfo::getMaxHeightAbovePosition 0x0087E000, and the goal
// position when there is no goal object. The unit keeps its own struct views
// because the shared header's Object puts m_ai at +0x19C and retail reads
// +0x204 (same reason the 0x001737C0 sibling has its own TU).

#include "../../../Include/Common/Enums/StateReturnType.h"

typedef float Real;

struct Coord3D
{
	Real x;
	Real y;
	Real z;
};

class AIUpdateInterface;

class GeometryInfo
{
public:
	// Matched ?getMaxHeightAbovePosition@GeometryInfo@@QBEMXZ (0x0087E000).
	Real getMaxHeightAbovePosition() const;
};

class ThingTemplate;
class Overridable
{
public:
	virtual void bfmeOverridableUnused();
	// Matched ?getFinalOverride@Overridable@@QBEPBV1@XZ, reached through retail
	// ILT 0x000022BB -> 0x00087A80.
	Overridable *getFinalOverride() const;

	Overridable *m_nextOverride;			///< retail this+0x04
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_unreconstructed_008[ 0xc0 ];
	unsigned int m_kindOf;				///< retail this+0xc8
};

// ?getGoalObject@StateMachine@@QAEPAVObject@@XZ is matched (ILT 0x0000E570 ->
// 0x000A1490); m_owner +0x10 and m_goalPosition +0x24 are the offsets the
// matched Rva001737C0 entry reads.
class Object;
class StateMachine
{
public:
	Object *getGoalObject();

	char m_unreconstructed_000[ 0x10 ];
	Object *m_owner;				///< retail this+0x10
	char m_unreconstructed_014[ 0x10 ];
	Coord3D m_goalPosition;				///< retail this+0x24

	Coord3D *getGoalPosition()
	{
		return &m_goalPosition;
	}
};

class Object
{
public:
	char m_unreconstructed_000[ 4 ];
	ThingTemplate *m_template;			///< retail this+0x04
	char m_unreconstructed_008[ 0x30 ];
	Coord3D m_position;				///< retail this+0x38
	char m_unreconstructed_044[ 0x30 ];
	int m_id;					///< retail this+0x74
	char m_unreconstructed_078[ 0x34 ];
	GeometryInfo m_geometry;			///< retail this+0xac

	GeometryInfo *getGeometryInfo()
	{
		return (GeometryInfo *)((char *)this + 0xac);
	}
	char m_unreconstructed_0b0[ 0x204 - 0xb0 ];
	AIUpdateInterface *m_ai;			///< retail this+0x204
};

class AIUpdateInterface
{
public:
	// Matched ?getIgnoredObstacleID@AIUpdateInterface@@QAEHXZ (ILT 0x0001A36B
	// -> 0x0026F940).
	int getIgnoredObstacleID();
};

// The qualified base call is the matched 0x00021E27 thunk; the derived
// declaration carries the retail state fields and their measured offsets.
class AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();
};

class AIMoveToState : public AIInternalMoveToState
{
	char m_unreconstructed_004[ 0x18 ];
	StateMachine *m_machine;			///< retail this+0x1c
	char m_unreconstructed_020[ 4 ];
	Coord3D m_goalPosition;				///< retail this+0x24
	char m_unreconstructed_030[ 0x1c ];
	unsigned char m_adjustDestinations;		///< retail this+0x4c

public:
	virtual StateReturnType onEnter();
};

// Retail 0x012F0239 is ?Glo012F0239@@3_NA and 0x012ED4FC is
// ?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A (data_rows.csv).
extern bool Glo012F0239;
#define g_012F0239 ( *(unsigned char *)&Glo012F0239 )
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
#define g_012ED4FC ( (void *)TheCRCParameterCheck )
// The existing 215-byte logger body at 0x00065C80, the retail 0x0003A17A ILT
// target; cdecl varargs ABI shared with the matched AIDock callers.
extern "C" void __cdecl bfmeRetailCritterDesyncLog(void *, const char *, ...);

// 0x0107533C, the multiplier retail applies to the goal's half height
// (?g_bfmeK1253@@3MB in symbols.csv).
extern const Real g_bfmeK1253;

StateReturnType AIMoveToState::onEnter()
{
	AIUpdateInterface *ai;
	StateMachine *machine;

	if (g_012F0239 && g_012ED4FC)
		bfmeRetailCritterDesyncLog(g_012ED4FC,
			"CritterDesync: setAdjustDestination(TRUE) 4");

	m_adjustDestinations = 1;
	ai = m_machine->m_owner->m_ai;
	if (m_machine->getGoalObject() && ai)
	{
		int goalID = m_machine->getGoalObject()->m_id;
		if (goalID == ai->getIgnoredObstacleID())
		{
			if (g_012F0239 && g_012ED4FC)
				bfmeRetailCritterDesyncLog(g_012ED4FC,
					"CritterDesync: setAdjustDestination(FALSE) 5");
			m_adjustDestinations = 0;
		}
	}

	if (m_machine->getGoalObject())
	{
		machine = m_machine;
		m_goalPosition = machine->getGoalObject()->m_position;
		ThingTemplate *tmpl = (ThingTemplate *)machine->m_owner->m_template;
		if (tmpl != 0 && tmpl->m_nextOverride != 0)
			tmpl = (ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
		if (tmpl->m_kindOf & 0x02000000)
		{
			Real halfHeight = machine->getGoalObject()->
				getGeometryInfo()->getMaxHeightAbovePosition() *
				g_bfmeK1253;
			m_goalPosition.z += halfHeight;
			if (machine->getGoalObject()->m_position.z <
				m_goalPosition.z)
				m_goalPosition.z += halfHeight;
		}
	}
	else
	{
		Coord3D *goalPosition = m_machine->getGoalPosition();
		m_goalPosition = *goalPosition;
	}

	return AIInternalMoveToState::onEnter();
}
