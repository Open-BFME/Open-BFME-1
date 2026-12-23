// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// ?report@BFMEReportDamageSource@@QAEXPAVObject@@H@Z @ 0x001C9490
//
// Scores the loss of an object once, on the object that caused it: the local
// player's kill statistics, both score keepers, skill points and bounty. The
// first argument is the lost object, the second says how (1 or 2 count). Animals
// are not scored.
//
// Every caller that matches in this tree reaches the body under this name with
// an object and a setting. Donor for the shape: BFME 2's Rva00294D61::report
// (open-bfme-2, ObjectReportKillRva00294D61.cpp).

#include "ascii_string.h"

typedef bool Bool;
typedef unsigned int UnsignedInt;

enum Relationship
{
	ENEMIES = 0,
	NEUTRAL = 1,
	ALLIES = 2
};

enum KindOfType
{
	KINDOF_REPORT_FILTER = 0x6c
};

class Object;
class Team;
class Player;
union Rva001C9380VictimArgument;
union Rva001C9380Argument;

// upstream layout: reference/.../Include/Common/Overridable.h
class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride(void) const;
	Overridable *m_nextOverride;
};

// The scoring tests bit 15 of the final override's word at +0xcc.
// Keeping the override chain as a real typed view gives the call at 0x22bb its
// proven ABI while preserving the BFME field offset.
class ThingTemplate : public Overridable
{
public:
	UnsignedInt getAnimalFlag(void) const
	{
		return m_reportFlags & 0x8000U;
	}

	unsigned char m_pad08[0xcc - 0x08];
	UnsignedInt m_reportFlags;
};

// upstream layout: reference/.../Include/GameLogic/ScoreKeeper.h
class ScoreKeeper
{
public:
	void addObjectBuilt(Object *object);
	void addObjectDestroyed(const Object *object);
};

// Team's controlling-player ILT and Player's relationship body are both
// existing named identities, not guessed virtual-slot labels.
class Team
{
public:
	Player *getControllingPlayer(void) const;
};

class Player
{
public:
	Relationship getRelationship(const Team *team) const;
	Bool addSkillPointsForKill(const Object *killer, const Object *victim);
	void doBountyForKill(const Object *killer, const Object *victim);

	const AsciiString &getSide(void) const
	{
		return m_side;
	}

	Team *getDefaultTeam(void) const
	{
		return m_defaultTeam;
	}

	ScoreKeeper *getScoreKeeper(void)
	{
		return &m_scoreKeeper;
	}

private:
	unsigned char m_pad00[0x28];
	AsciiString m_side;
	unsigned char m_pad2c[0x230 - 0x2c];
	Team *m_defaultTeam;
	unsigned char m_pad234[0x348 - 0x234];
	ScoreKeeper m_scoreKeeper;
};

class Thing
{
public:
	virtual ~Thing();

	const ThingTemplate *getTemplate(void) const
	{
		const ThingTemplate *templateObject = m_template;
		if (templateObject == 0)
			return 0;
		if (templateObject->m_nextOverride != 0)
			templateObject = (const ThingTemplate *)templateObject->m_nextOverride->getFinalOverride();
		return templateObject;
	}

	Bool isKindOf(KindOfType kind) const;

	Bool hasReportBeenCounted(void) const
	{
		return m_reported342 != 0;
	}

	void markReportCounted(void)
	{
		m_reported342 = 1;
	}

	ThingTemplate *m_template;
	unsigned char m_pad08[0x214 - 0x08];
	Object *m_containedBy;
	unsigned char m_pad218[0x23c - 0x218];
	Team *m_team;
	unsigned char m_pad240[0x342 - 0x240];
	unsigned char m_reported342;
	unsigned char m_pad343[0x378 - 0x343];
	UnsignedInt m_reportCount378;
	UnsignedInt m_reportCount37c;
};

class Object : public Thing
{
public:
	Player *playerOfTeam(void) const
	{
		return m_team ? m_team->getControllingPlayer() : 0;
	}

	Relationship getRelationship(const Object *other) const;
	// 0x001C9380 hands out the experience for the kill. Its row declares both
	// arguments as unions; seen from here they are an object and a float.
	void rva001c9380(Rva001C9380VictimArgument victim, Rva001C9380Argument allow);
	void giveExperienceForKill(Object *victim, float multiplier)
	{
		typedef void (Object::*View)(Object *, float);
		(this->*reinterpret_cast<View>(&Object::rva001c9380))(victim, multiplier);
	}
};

class StatsCollector
{
public:
	unsigned char m_pad00[0x24];
	UnsignedInt m_alliesKilled;
	UnsignedInt m_neutralsKilled;
	UnsignedInt m_enemiesKilled;
};

class PlayerList
{
public:
	unsigned char m_pad00[0x0c];
	Player *m_localPlayer;
};

extern StatsCollector *TheStatsCollector;
extern PlayerList *ThePlayerList;

class BFMEReportDamageSource : public Object
{
public:
	void report(Object *owner, int setting);
};

void BFMEReportDamageSource::report(Object *victim, int setting)
{
	if (victim->hasReportBeenCounted())
		return;
	victim->markReportCounted();

	if (setting == 1 || setting == 2)
	{
		if (victim->getTemplate()->getAnimalFlag() == 0)
		{
			Player *victimPlayer = victim->playerOfTeam();
			Player *killerPlayer = playerOfTeam();

			if (TheStatsCollector != 0 && ThePlayerList != 0
				&& ThePlayerList->m_localPlayer == killerPlayer)
			{
				if (killerPlayer && victimPlayer)
				{
					switch (killerPlayer->getRelationship(victimPlayer->getDefaultTeam()))
					{
						case ENEMIES:
							++TheStatsCollector->m_enemiesKilled;
							break;
						case ALLIES:
							++TheStatsCollector->m_alliesKilled;
							break;
						default:
							++TheStatsCollector->m_neutralsKilled;
							break;
					}
				}
				else
					++TheStatsCollector->m_neutralsKilled;
			}

			if (victimPlayer != 0)
				victimPlayer->getScoreKeeper()->addObjectBuilt(victim);

			if (getRelationship(victim) == ENEMIES && killerPlayer != victimPlayer)
			{
				if (killerPlayer != 0)
				{
					++m_reportCount37c;
					++m_reportCount378;
					Object *container = m_containedBy;
					if (container != 0 && container->isKindOf(KINDOF_REPORT_FILTER))
					{
						++container->m_reportCount37c;
						++container->m_reportCount378;
					}
					killerPlayer->getScoreKeeper()->addObjectDestroyed(victim);
					killerPlayer->addSkillPointsForKill(this, victim);
					killerPlayer->doBountyForKill(this, victim);
				}

				if (victimPlayer != 0)
				{
					const AsciiString &side = victimPlayer->getSide();
					if (side.compare("Mordor") == 0
						|| side.compare("Isengard") == 0)
						victimPlayer->addSkillPointsForKill(this, victim);
				}

				giveExperienceForKill(victim, 0.0f);
			}
		}
	}
}
