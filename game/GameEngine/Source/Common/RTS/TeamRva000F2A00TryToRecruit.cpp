// Retail 000F2A00 (674B, ret 12) is Team::tryToRecruit: the closest recruitable
// object of a template. A horde template that lists two unit types also accepts
// the two units separately and joins them when that pair is closer than a
// ready-made horde. AIPlayer::selectTeamToReinforce calls it through ILT
// 0001A2B2 where Zero Hour calls tryToRecruit, and tools/ilt_oracle.py confirms
// the decorated name for that slot. Structure from Open-BFME-2
// Team::tryToRecruit; layout and callees from retail. The body of Rva000F10F0
// has to be visible here: it tells VC7.1 that the addresses of the locals do not
// escape. Declaring `recruit` before the module-info reference keeps it out of
// the dead tTemplate argument slot.

// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_NO_EXCEPTIONS 1

#include "ascii_string.h"
#include <vector>
#include <string.h>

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

enum { OBJECT_STATUS_BIT_67 = 67 };	// meaning unproven

class HordeModuleData
{
public:
	UnsignedInt getNameCount() const { return m_names.size(); }
	const AsciiString *getName(Int i) const { return m_names[i]; }

private:
	unsigned char m_unmodelled_000[0x23c];
	_STL::vector<const AsciiString *> m_names;
};

class ModuleData
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual const HordeModuleData *getHordeModuleData() const = 0;
};

class ModuleInfo
{
public:
	struct Nugget
	{
		void *m_name;
		void *m_tag;
		const ModuleData *m_data;
		Int m_interfaceMask;
		Bool m_copiedFromDefault;
		Bool m_inheritable;
		Bool m_overrideable;
	};

	Int getCount() const { return m_info.size(); }
	const ModuleData *getNthData(Int i) const
	{
		if (i >= 0 && i < m_info.size())
			return m_info[i].m_data;
		return 0;
	}

private:
	_STL::vector<Nugget> m_info;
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

	const ModuleInfo &getBehaviorModuleInfo_LocalView() const { return m_behaviorModuleInfo; }

	Bool isEquivalentTo(const ThingTemplate *) const;

private:
	unsigned char m_unmodelled_00c[0x20 - 0x0c];
	AsciiString m_name;
	unsigned char m_unmodelled_024[0x294 - 0x24];
	ModuleInfo m_behaviorModuleInfo;
	unsigned char m_unmodelled_2a0[0x2d0 - 0x2a0];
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

// class-gate: allow Coord3D retail's ILT slot for tryToRecruit spells the parameter PBVCoord3D@@ (class key, confirmed exact by tools/ilt_oracle.py); the canonical header's struct spelling is contradicted
#include "../../../../Libraries/Source/math/MathCoord3D.h"

class Player;
class Team;

template <int NUMBITS>
class BitFlags
{
public:
	explicit BitFlags(Int bit)
	{
		memset(m_bits, 0, sizeof(m_bits));
		m_bits[bit >> 5] |= 1u << (bit & 31);
	}

	unsigned int m_bits[(NUMBITS + 31) / 32];
};

class ThingFactory
{
public:
	ThingTemplate *findTemplate(const AsciiString &name);
};
extern ThingFactory *TheThingFactory;

class Object;
class HordeContain
{
public:
	virtual void slot00() = 0; virtual void slot01() = 0; virtual void slot02() = 0; virtual void slot03() = 0;
	virtual void slot04() = 0; virtual void slot05() = 0; virtual void slot06() = 0; virtual void slot07() = 0;
	virtual void slot08() = 0; virtual void slot09() = 0; virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0; virtual void slot15() = 0;
	virtual void slot16() = 0; virtual void slot17() = 0; virtual void slot18() = 0; virtual void slot19() = 0;
	virtual void slot20() = 0; virtual void slot21() = 0; virtual void slot22() = 0; virtual void slot23() = 0;
	virtual void slot24() = 0; virtual void slot25() = 0; virtual void slot26() = 0;
	virtual Bool slot27(Object *other) = 0;
	virtual Object *slot28(Object *other, Object *leader, Int flags) = 0;
};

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
	unsigned char m_unknown_08c[0x90 - 0x8c];
	unsigned char m_status;
	unsigned char m_unknown_091[0x1a4 - 0x91];
	unsigned char m_disabledBits;
	unsigned char m_unknown_1a5[0x1fc - 0x1a5];
	void *m_contain;
	unsigned char m_unknown_200[4];
	AIUpdateInterface *m_aiUpdateInterface;
	unsigned char m_unknown_208[0x23c - 0x208];
	Team *m_team;

	const ThingTemplate *getTemplate() const
	{
		return m_template.operator->();
	}

	Player *getControllingPlayer() const;
	Object *getNextObject() const { return m_next; }
	Bool isDestroyed() const { return (m_status & 1) != 0; }
	void *getContain() const { return m_contain; }
	void *unidentified_001BFE20() const;
	// 0x001CD540 is defined with a volatile pointer parameter (ObjectRva001CD540PropagateStatus.cpp).
	void rva001CD540(const BitFlags<86> * volatile mask, Bool set);
};

class GameLogic { public: Object *getFirstObject(); };
extern GameLogic *TheGameLogic;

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

	Object *tryToRecruit(const ThingTemplate *tTemplate, const Coord3D *teamHome, Real maxDist);
	Bool Rva000F10F0(Object **recruit, float *distanceSquared,
		Object *candidate, ThingTemplate *desired, Coord3D *teamHome);

};

static __forceinline Player *recruitmentTeamOwner(const Team *team)
{
	if (team->m_prototype == 0)
		return 0;
	return team->m_prototype->m_owningPlayer;
}

// Copy of the matched body in TeamRva000F10F0Recruit.cpp, so that VC7.1 sees that
// it keeps none of the addresses it is given.
inline __declspec(noinline) Bool Team::Rva000F10F0(Object **recruit, float *distanceSquared,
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

Object *Team::tryToRecruit(const ThingTemplate *tTemplate, const Coord3D *teamHome, Real maxDist)
{
	Real distSqr = maxDist * maxDist;
	Real distSqr0 = distSqr;
	Real distSqr1 = distSqr;
	Object *recruit = 0;
	ThingTemplate *template0 = 0;
	ThingTemplate *template1 = 0;
	Bool isHorde = false;
	Object *recruit0 = 0;
	Object *recruit1 = 0;
	const ModuleInfo &mi = tTemplate->getBehaviorModuleInfo_LocalView();
	Int count = mi.getCount();
	for (Int i = 0; i < count; i++)
	{
		const ModuleData *md = mi.getNthData(i);
		if (md == 0)
			continue;
		const HordeModuleData *hd = md->getHordeModuleData();
		if (hd == 0)
			continue;
		if (hd->getNameCount() > 1)
		{
			template0 = TheThingFactory->findTemplate(*hd->getName(0));
			template1 = TheThingFactory->findTemplate(*hd->getName(1));
			if (template0 && template1)
				isHorde = true;
			else
				isHorde = false;
		}
		break;
	}

	for (Object *obj = TheGameLogic->getFirstObject(); obj; obj = obj->getNextObject())
	{
		if (obj->isDestroyed())
			continue;
		if (Rva000F10F0(&recruit, &distSqr, obj, (ThingTemplate *)tTemplate, (Coord3D *)teamHome))
			continue;
		if (!isHorde)
			continue;
		if (Rva000F10F0(&recruit0, &distSqr0, obj, template0, (Coord3D *)teamHome))
			continue;
		Rva000F10F0(&recruit1, &distSqr1, obj, template1, (Coord3D *)teamHome);
	}

	if (isHorde && recruit0 && recruit1)
	{
		if (recruit != 0 && (distSqr < distSqr0 || distSqr < distSqr1))
		{
			recruit->rva001CD540(&BitFlags<86>(OBJECT_STATUS_BIT_67), false);
			return recruit;
		}
		if (distSqr0 < distSqr1)
		{
			Object *object = recruit0;
			recruit0 = recruit1;
			recruit1 = object;
		}
		Object *leader = recruit0;
		HordeContain *contain = leader->getContain() ? (HordeContain *)leader->unidentified_001BFE20() : 0;
		if (contain && contain->slot27(recruit1))
		{
			Object *r = contain->slot28(recruit1, leader, 0);
			if (r)
				recruit = r;
		}
	}
	if (recruit)
		recruit->rva001CD540(&BitFlags<86>(OBJECT_STATUS_BIT_67), false);
	return recruit;
}
