// Retail 000F1030 (150B), 000F10F0 (356B), 000F12B0 (297B) and 000F2D50 (475B).
// The static helper is the released Team.cpp isInBuildVariations: it compares
// ThingTemplate::m_buildVariations (+2D0) with the candidate name (+20).
// Compiling it with the real caller lets MSVC select the witnessed private ABI
// (first template in ECX, second on the caller stack, plain RET).
// The BFME-specific five-argument Team helper factors the recruitment test out
// of the released tryToRecruit loop. Its exact method name is not established,
// so it retains its RVA rather than borrowing the outer method's name.
// Calls: getFinalOverride via ILT000022BB ->00087A80;
// Object::getControllingPlayer via ILT00020824 ->001BE3F0;
// ThingTemplate::isEquivalentTo via ILT0003E80B ->0013FE10.
// Native recursive OVERRIDE access is essential: a cached manual chain loses
// the two context-dependent register lifetimes. The null-first team-owner
// accessor reproduces the retail branch and preserves its null behavior.

// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_NO_EXCEPTIONS 1

#include "ascii_string.h"
#include <vector>

#include "../../../Include/Common/ScalarTypes.h"

class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	void *m_vtable;
	Overridable *m_nextOverride;
	Bool m_isOverride;
};

class ThingTemplate : public Overridable
{
public:
	const AsciiString &getName() const
	{
		return m_name;
	}

	const std::vector<AsciiString> &getBuildVariationsView() const
	{
		return m_buildVariations;
	}

	Bool isEquivalentTo(const ThingTemplate *) const;

private:
	unsigned char m_unmodelled_00c[0x20 - 0x0c];
	AsciiString m_name;
	unsigned char m_unmodelled_024[0x2d0 - 0x24];
	std::vector<AsciiString> m_buildVariations;
};

template <class T>
class OVERRIDE
{
public:
	const T *operator->() const
	{
		if (!m_overridable)
			return 0;
		return static_cast<const T *>(m_overridable->getFinalOverride());
	}

private:
	const T *m_overridable;
};

static Bool isInBuildVariations(const ThingTemplate *ttWithVariations,
	const ThingTemplate *b)
{
	const std::vector<AsciiString> &bv = ttWithVariations->getBuildVariationsView();
	if (bv.empty())
		return false;

	for (std::vector<AsciiString>::const_iterator it = bv.begin();
		it != bv.end(); ++it)
	{
		if (b->getName().compare(*it) == 0)
			return true;
	}
	return false;
}

#include "../../../../Libraries/Include/Lib/Coord3D.h"

class Player;
class Team;

class TeamPrototype
{
public:
	unsigned char m_unknown_000[8];
	Player *m_owningPlayer;
	unsigned char m_unknown_00c[0x1bc - 0x0c];
	Bool m_isAIRecruitable;
	unsigned char m_unknown_1bd[0x1c8 - 0x1bd];
	int m_productionPriority;
	unsigned char m_unknown_1cc[0x274 - 0x1cc];
	Team *m_teamInstanceListHead;
};

class Player
{
public:
	unsigned char m_unknown_000[0x230];
	Team *m_defaultTeam;
};

class Object;

class AIUpdateInterface
{
public:
	unsigned char m_unknown_000[0x32c];
	Bool m_recruitable;
};

// Object's vbptr sits at +68, inherited from a base that introduces the virtual
// base, and the team-list link is read through a non-virtual base at +04. That
// arrangement gives retail's member-list pointer-to-member {ILT 00001140, -100,
// 0}; inputs/reference/shims/objectdlink/ObjectDlinkPmf.h records the encoding.
class ObjectVirtualTail { public: unsigned char m_unknown_000[4]; };

class ObjectVbptrCarrier : public virtual ObjectVirtualTail
{
public:
	unsigned char m_unknown_06c[4];
};

class ObjectVtable
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void setTeam(Team *team);
};

class BfmeObjectDlinkBase
{
public:
	Object *dlink_next_TeamMemberList() const;
};

class ObjectHead
{
public:
	OVERRIDE<ThingTemplate> m_template;
	unsigned char m_unknown_008[0x38 - 0x08];
	float m_x;
	float m_y;
	unsigned char m_unknown_040[0x68 - 0x40];
};

class Object : public ObjectVtable, public BfmeObjectDlinkBase, public ObjectHead,
	public ObjectVbptrCarrier
{
public:
	unsigned char m_unknown_070[0x88 - 0x70];
	Object *m_next;
	unsigned char m_unknown_08c[0x1a4 - 0x8c];
	unsigned char m_disabledBits;
	unsigned char m_unknown_1a5[0x204 - 0x1a5];
	AIUpdateInterface *m_aiUpdateInterface;
	unsigned char m_unknown_208[0x23c - 0x208];
	Team *m_team;

	const ThingTemplate *getTemplate() const
	{
		return m_template.operator->();
	}

	Player *getControllingPlayer() const;
};

#define callMemberFunction(object,ptrToMember)  ((object).*(ptrToMember))

template<class OBJCLASS>
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameCommon.h
class DLINK_ITERATOR
{
public:
	typedef OBJCLASS* (OBJCLASS::*GetNextFunc)() const;
private:
	OBJCLASS* m_cur;
	GetNextFunc m_getNextFunc;
public:
	DLINK_ITERATOR(OBJCLASS* cur, GetNextFunc getNextFunc) : m_cur(cur), m_getNextFunc(getNextFunc)
	{
	}

	void advance()
	{
		if (m_cur)
			m_cur = callMemberFunction(*m_cur, m_getNextFunc)();
	}

	Bool done() const
	{
		return m_cur == 0;
	}

	OBJCLASS* cur() const
	{
		return m_cur;
	}
};

class ObjectTypes
{
public:
	Bool isInSet(const ThingTemplate *tmpl) const;
};

class GameLogic { public: Object *getFirstObject(); };
extern GameLogic *TheGameLogic;

class Team
{
public:
	unsigned char m_unknown_000[4];
	TeamPrototype *m_prototype;
	unsigned char m_unknown_008[0x0c - 0x08];
	Object *m_teamMemberListHead;
	unsigned char m_unknown_010[0x31 - 0x10];
	Bool m_active;
	unsigned char m_unknown_032[0xe4 - 0x32];
	Bool m_isRecruitabilitySet;
	Bool m_isRecruitable;

	Bool Rva000F12B0(const ThingTemplate *desired, int minimum);

	Bool Rva000F10F0(Object **recruit, float *distanceSquared,
		Object *candidate, ThingTemplate *desired, Coord3D *teamHome);

	int Rva000F2D50(const ThingTemplate *type, const ObjectTypes *types,
		int maxCount, Team *source);

	Coord3D *getEstimateTeamPosition(Coord3D *out) const;
	Team *_bfme_nextInInstanceList() const;

	DLINK_ITERATOR<Object> iterate_TeamMemberList() const
	{
		return DLINK_ITERATOR<Object>(m_teamMemberListHead, Object::dlink_next_TeamMemberList);
	}
};

// DLINK_ITERATOR<Team> written out, as AIPlayerGetPlayerSuperweaponValue.cpp does.
// The second member is needed: it keeps the current team in its frame slot, as
// retail does.
class BfmeTeamInstanceIterator
{
public:
	BfmeTeamInstanceIterator(Team *head) : m_cur(head), m_getNextFunc(0) {}
	Bool done() const { return m_cur == 0; }
	Team *cur() const { return m_cur; }
	void advance()
	{
		if (m_cur)
			m_cur = m_cur->_bfme_nextInInstanceList();
	}

private:
	Team *m_cur;
	int m_getNextFunc;
};

static __forceinline Player *recruitmentTeamOwner(const Team *team)
{
	if (team->m_prototype == 0)
		return 0;
	return team->m_prototype->m_owningPlayer;
}

Bool Team::Rva000F10F0(Object **recruit, float *distanceSquared,
	Object *candidate, ThingTemplate *desired, Coord3D *teamHome)
{
	Player *myPlayer = recruitmentTeamOwner(this);

	if (!candidate->getTemplate()->isEquivalentTo(desired))
	{
		if (!isInBuildVariations(desired, candidate->getTemplate()))
			return false;
	}

	if (candidate->getControllingPlayer() != myPlayer)
		return false;

	Team *candidateTeam = candidate->m_team;
	Bool isDefaultTeam = false;
	if (candidateTeam == myPlayer->m_defaultTeam)
		isDefaultTeam = true;
	if (!candidateTeam->m_active)
		return false;

	TeamPrototype *candidatePrototype = candidateTeam->m_prototype;
	if (candidatePrototype->m_productionPriority >=
		m_prototype->m_productionPriority)
		return false;

	Bool teamIsRecruitable = isDefaultTeam;
	if (candidatePrototype->m_isAIRecruitable)
		teamIsRecruitable = true;
	if (candidateTeam->m_isRecruitabilitySet)
		teamIsRecruitable = candidateTeam->m_isRecruitable;
	if (!teamIsRecruitable)
		return false;

	if (candidate->m_aiUpdateInterface != 0 &&
		!candidate->m_aiUpdateInterface->m_recruitable)
		return false;
	if ((candidate->m_disabledBits & 8) != 0)
		return false;

	float dx = teamHome->x - candidate->m_x;
	float dy = teamHome->y - candidate->m_y;
	if (isDefaultTeam && *recruit == 0)
	{
		*distanceSquared = dx * dx + dy * dy;
		*recruit = candidate;
		return true;
	}
	if (dx * dx + dy * dy > *distanceSquared)
		return false;
	*distanceSquared = dx * dx + dy * dy;
	*recruit = candidate;
	return true;
}

// Retail000F12B0/297B counts the same eligible recruitment candidates.
// GameLogic::getFirstObject follows ILT000358BE to00383090 (this+A8);
// the Object forward link at+88 is witnessed as m_next.
Bool Team::Rva000F12B0(const ThingTemplate *desired, int minimum)
{
	Player *myPlayer = recruitmentTeamOwner(this);
	int count = 0;
	for (Object *candidate = TheGameLogic->getFirstObject();
		candidate != 0; candidate = candidate->m_next)
	{
		if (!candidate->getTemplate()->isEquivalentTo(desired))
		{
			if (!isInBuildVariations(desired, candidate->getTemplate()))
				continue;
		}

		if (candidate->getControllingPlayer() != myPlayer)
			continue;

		Team *candidateTeam = candidate->m_team;
		Bool isDefaultTeam = false;
		if (candidateTeam == myPlayer->m_defaultTeam)
			isDefaultTeam = true;
		if (!candidateTeam->m_active)
			continue;

		TeamPrototype *candidatePrototype = candidateTeam->m_prototype;
		if (candidatePrototype->m_productionPriority >=
			m_prototype->m_productionPriority)
			continue;

		Bool teamIsRecruitable = isDefaultTeam;
		if (candidatePrototype->m_isAIRecruitable)
			teamIsRecruitable = true;
		if (candidateTeam->m_isRecruitabilitySet)
			teamIsRecruitable = candidateTeam->m_isRecruitable;
		if (!teamIsRecruitable)
			continue;

		if (candidate->m_aiUpdateInterface != 0 &&
			!candidate->m_aiUpdateInterface->m_recruitable)
			continue;
		if ((candidate->m_disabledBits & 8) != 0)
			continue;

		++count;

	}
	return count >= minimum;
}

// Retail 000F2D50 (475B: ret 10h at +1D8; the dump row stopped at 468). Its
// caller 002F5CA0 (through ILT 000043F9) passes the destination team as this,
// then a template, an object list, a count and the source team. The body moves
// up to maxCount matching members of the source prototype's teams to this team,
// nearest to this team's estimated position first, and returns how many moved.
// Object vtable slot 20 (+50) receives the destination team, so it is named
// setTeam here from use. The method name is not established.
int Team::Rva000F2D50(const ThingTemplate *type, const ObjectTypes *types,
	int maxCount, Team *source)
{
	Coord3D center;
	int recruited = 0;
	getEstimateTeamPosition(&center);

	while (recruited < maxCount)
	{
		Object *best = 0;
		float bestDistanceSquared = 0.0f;

		for (BfmeTeamInstanceIterator team(source->m_prototype->m_teamInstanceListHead);
			!team.done(); team.advance())
		{
			Team *current = team.cur();
			if (!current)
				continue;
			if (recruited >= maxCount)
				break;

			for (DLINK_ITERATOR<Object> iter = current->iterate_TeamMemberList();
				!iter.done(); iter.advance())
			{
				Object *candidate = iter.cur();
				if (candidate == 0)
					continue;
				Bool matches = false;
				if (type != 0)
				{
					if (candidate->getTemplate()->isEquivalentTo(type))
						matches = true;
					if (isInBuildVariations(type, candidate->getTemplate()))
						matches = true;
				}
				if (types != 0 && types->isInSet(candidate->getTemplate()))
					matches = true;
				if (!matches)
					continue;

				if (candidate->m_aiUpdateInterface != 0 &&
					!candidate->m_aiUpdateInterface->m_recruitable)
					continue;
				if ((candidate->m_disabledBits & 8) != 0)
					continue;

				float dx = center.x - candidate->m_x;
				float dy = center.y - candidate->m_y;
				if (best != 0 && dx * dx + dy * dy > bestDistanceSquared)
					continue;
				best = candidate;
				bestDistanceSquared = dx * dx + dy * dy;
			}
		}

		if (best == 0)
			break;
		++recruited;
		best->setTeam(this);
	}
	return recruited;
}
