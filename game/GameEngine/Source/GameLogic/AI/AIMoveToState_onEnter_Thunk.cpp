// cl: /DNDEBUG /MD /EHsc
// readable body of ?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ: game/GameEngine/Source/GameLogic/AI/AIStates.cpp
// ?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ
// AIMoveToState::onEnter, retail RVA 0x00173470 (322 bytes); both tails jmp the
// matched AIInternalMoveToState::onEnter thunk 0x00021E27.
// [BFME 2 donor] Zero Hour GeneralsMD AIStates.cpp AIMoveToState::onEnter minus
// the RIDER8 debug hook and the formation-speed tail, plus BFME's two
// CritterDesync log guards (retail strings 0x01096494 / 0x01098F70).
// Thing::m_template is ZH's OVERRIDE<ThingTemplate> (Common/Override.h): the
// inlined OVERRIDE::operator* runs with this = &owner->m_template, which is what
// makes retail materialise owner+4 (add eax,4 / mov eax,[eax]) before the load.
// Overridable::getFinalOverride keeps ZH's visible inline recursive body (its
// COMDAT byte-matches retail 0x00087A80): VC7.1 then knows the call stores
// nothing, keeps m_machine in edi across it, and hoists the shared m_machine
// load above the goal-object branch, as retail does.
// BFME 1 offsets (retail-proven by this body and the matched siblings):
// machine +0x1C, m_goalPosition +0x24, m_adjustDestinations +0x4C, owner +0x10,
// template +0x4, position +0x38, id +0x74, geometry +0xAC, m_ai +0x204,
// ThingTemplate kind mask +0xC8 (KINDOF_PROJECTILE bit 0x02000000).
#include "../../../Include/Common/Enums/StateReturnType.h"

#include "../../../../Libraries/Include/Lib/Coord3D.h"

typedef float Real;
typedef bool Bool;


class AIUpdateInterface;

class GeometryInfo
{
public:
	Real getMaxHeightAbovePosition() const;
};

class Overridable
{
public:
	virtual void bfmeOverridableUnused();
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	Overridable *m_nextOverride;
};

template <class T> class OVERRIDE
{
public:
	const T *operator->() const;
	const T *operator*() const;
	operator const T*() const;
private:
	const Overridable *m_overridable;
};

template <class T>
const T *OVERRIDE<T>::operator->() const
{
	if (!m_overridable)
		return 0;
	return (T*) m_overridable->getFinalOverride();
}

template <class T>
const T *OVERRIDE<T>::operator*() const
{
	if (!m_overridable)
		return 0;
	return (T*) m_overridable->getFinalOverride();
}

template <class T>
OVERRIDE<T>::operator const T*() const
{
	return operator*();
}

class ThingTemplate : public Overridable
{
public:
	Bool isKindOf(unsigned int t) const { if (m_kindOf & t) return true; return false; }
	unsigned char m_unreconstructed_008[ 0xc0 ];
	unsigned int m_kindOf;
};

class Thing
{
public:
	virtual void bfmeThingUnused();
	const ThingTemplate *getTemplate() const { return m_template; }
	Bool isKindOf(unsigned int t) const { return getTemplate()->isKindOf(t); }
	const Coord3D *getPosition() const { return &m_position; }
	OVERRIDE<ThingTemplate> m_template;
	char m_unreconstructed_008[ 0x30 ];
	Coord3D m_position;
};

class Object : public Thing
{
public:
	int getID() const { return m_id; }
	const GeometryInfo &getGeometryInfo() const { return m_geometry; }
	AIUpdateInterface *getAI() const { return m_ai; }
	char m_unreconstructed_044[ 0x30 ];
	int m_id;
	char m_unreconstructed_078[ 0x34 ];
	GeometryInfo m_geometry;
	char m_unreconstructed_0b0[ 0x204 - 0xb0 ];
	AIUpdateInterface *m_ai;
};

class StateMachine
{
public:
	Object *getGoalObject();
	Object *getOwner() { return m_owner; }
	const Coord3D *getGoalPosition() const { return &m_goalPosition; }
	char m_unreconstructed_000[ 0x10 ];
	Object *m_owner;
	char m_unreconstructed_014[ 0x10 ];
	Coord3D m_goalPosition;
};

class AIUpdateInterface
{
public:
	int getIgnoredObstacleID();
};

class AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();
	char m_unreconstructed_004[ 0x18 ];
	StateMachine *m_machine;
	char m_unreconstructed_020[ 4 ];
	Coord3D m_goalPosition;
	char m_unreconstructed_030[ 0x1c ];
	Bool m_adjustDestinations;
	Object *getMachineOwner() { return m_machine->getOwner(); }
	Object *getMachineGoalObject() { return m_machine->getGoalObject(); }
	const Coord3D *getMachineGoalPosition() const { return m_machine->getGoalPosition(); }
	void setAdjustsDestination(Bool b) { m_adjustDestinations = b; }
};

class AIMoveToState : public AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();
};

extern bool Glo012F0239;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(void *, const char *, ...);
extern "C" const Real __identifier("?g_rva0107533C@@3MB");
#define g_bfmeK1253 __identifier("?g_rva0107533C@@3MB")
#define BFME_KINDOF_PROJECTILE 0x02000000u

StateReturnType AIMoveToState::onEnter()
{
	if (Glo012F0239 && TheCRCParameterCheck)
		bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
			"CritterDesync: setAdjustDestination(TRUE) 4");
	setAdjustsDestination(true);

	AIUpdateInterface *ai = getMachineOwner()->getAI();
	if (getMachineGoalObject())
	{
		if (ai && getMachineGoalObject()->getID() == ai->getIgnoredObstacleID())
		{
			if (Glo012F0239 && TheCRCParameterCheck)
				bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
					"CritterDesync: setAdjustDestination(FALSE) 5");
			setAdjustsDestination(false);
		}
	}

	if (getMachineGoalObject())
	{
		m_goalPosition = *getMachineGoalObject()->getPosition();
		if (getMachineOwner()->isKindOf(BFME_KINDOF_PROJECTILE))
		{
			Real halfHeight = getMachineGoalObject()->getGeometryInfo().getMaxHeightAbovePosition() * g_bfmeK1253;
			m_goalPosition.z += halfHeight;
			if (getMachineGoalObject()->getPosition()->z < m_goalPosition.z)
				m_goalPosition.z += halfHeight;
		}
	}
	else
		m_goalPosition = *getMachineGoalPosition();

	return AIInternalMoveToState::onEnter();
}
