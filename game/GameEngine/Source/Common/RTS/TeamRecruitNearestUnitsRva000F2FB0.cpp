// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x000F2FB0 (531 bytes): Team::recruitNearestUnitsRva000F2FB0. The views
// are those of TeamRva000F10F0Recruit.cpp, which holds the related recruitment
// tests and the ledger row of the static helper isInBuildVariations (0x000F1030).
// The helper is repeated here because VC7.1 gives it a private register
// convention that its caller must see.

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
};

class Player
{
public:
	unsigned char m_unknown_000[0x230];
	Team *m_defaultTeam;
};

class AIUpdateInterface
{
public:
	unsigned char m_unknown_000[0x32c];
	Bool m_recruitable;
};

class Object
{
public:
	unsigned char m_unknown_000[4];
	OVERRIDE<ThingTemplate> m_template;
	unsigned char m_unknown_008[0x38 - 0x08];
	float m_x;
	float m_y;
	unsigned char m_unknown_040[0x88 - 0x40];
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

class GameLogic { public: Object *getFirstObject(); };
extern GameLogic *TheGameLogic;

class ObjectTypes
{
public:
	Bool isInSet(const ThingTemplate *candidate) const;
};

// Object's virtual team setter, slot 20.
class ObjectTeamSetterView
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void setTeam(Team *team);
};

class Team
{
public:
	unsigned char m_unknown_000[4];
	TeamPrototype *m_prototype;
	unsigned char m_unknown_008[0x31 - 0x08];
	Bool m_active;
	unsigned char m_unknown_032[0xe4 - 0x32];
	Bool m_isRecruitabilitySet;
	Bool m_isRecruitable;

	int recruitNearestUnitsRva000F2FB0(const ThingTemplate *desired, ObjectTypes *objectTypes, int maxCount, float maxDist);
	Coord3D *getEstimateTeamPosition(Coord3D *position) const;
};

static __forceinline Player *recruitmentTeamOwner(const Team *team)
{
	if (team->m_prototype == 0)
		return 0;
	return team->m_prototype->m_owningPlayer;
}

// Retail 000F2FB0/531B recruits up to maxCount of the owning player's nearest
// units that match the template (or one of its build variations) or the object
// types, from teams with a lower production priority, and returns the number
// recruited. BFME 2's Team::rva003A1AA3 is the same loop.
int Team::recruitNearestUnitsRva000F2FB0(const ThingTemplate *desired, ObjectTypes *objectTypes, int maxCount, float maxDist)
{
	Player *myPlayer = recruitmentTeamOwner(this);
	float maxDistSqr = maxDist * maxDist;
	float distSqr = maxDistSqr;
	int count = 0;
	Coord3D home;
	getEstimateTeamPosition(&home);
	while (count < maxCount)
	{
		Object *recruit = 0;
		for (Object *candidate = TheGameLogic->getFirstObject();
			candidate != 0; candidate = candidate->m_next)
		{
			Player *player = candidate->getControllingPlayer();
			if (player != myPlayer)
				continue;

			Bool match = false;
			if (desired)
			{
				if (candidate->getTemplate()->isEquivalentTo(desired))
					match = true;
				if (isInBuildVariations(desired, candidate->getTemplate()))
					match = true;
			}
			if (!(objectTypes && objectTypes->isInSet(candidate->getTemplate())) && !match)
				continue;

			Team *candidateTeam = candidate->m_team;
			Bool isDefaultTeam = false;
			if (candidateTeam == player->m_defaultTeam)
				isDefaultTeam = true;
			if (candidateTeam == this)
				continue;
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

			float dx = home.x - candidate->m_x;
			float dy = home.y - candidate->m_y;
			if (dx * dx + dy * dy > distSqr)
				continue;
			distSqr = dx * dx + dy * dy;
			recruit = candidate;
		}
		if (recruit == 0)
			break;
		++count;
		reinterpret_cast<ObjectTeamSetterView *>(recruit)->setTeam(this);
		distSqr = maxDistSqr;
	}
	return count;
}
