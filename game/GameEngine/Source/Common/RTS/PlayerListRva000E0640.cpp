// cl: /DNDEBUG /MD /EHsc
//
// ?Rva000E0640@PlayerList@@QAEPAVTeam@@VAsciiString@@PAVMapObject@@@Z
// Retail 0x000E0640..0x000E09C1 (897 bytes, ret 8).
//
// Finds the team an owner string names. An owner of the form
// "Plyr<faction>/<team>" is matched against the side whose playerFaction is
// "Faction<faction>", then against that side's team records. Without a match
// the neutral player's default team is returned.
//
// Structure follows the matched Open-BFME-2 body PlayerListValidateTeam.cpp.
// GameLogicLoadAllObjects0038F7B0.cpp, the only caller, passes ThePlayerList, a
// by-value AsciiString and its MapObject, which this body never reads.
// Class PlayerList is proven by that receiver and by the m_players[0] tail.
// The thunk table contradicts Zero Hour's name validateTeam with these
// arguments, so the method name stays address-derived.
//
// class-gate: allow AsciiString retail inlines the forwarders to the StringBase<char> substring constructor, compare and releaseBuffer here; the canonical header calls them out of line

typedef int Int;
typedef bool Bool;

enum NameKeyType { NAMEKEY_INVALID = 0 };

template <typename T>
class StringBase
{
	friend class AsciiString;

	struct Header
	{
		Int references;
		unsigned short length;
		unsigned short capacity;
		T data[1];
	};

	StringBase() : m_data(0) {}
	StringBase(const StringBase<T> &source, int start, int len);
	~StringBase() { releaseBuffer(); }
	void releaseBuffer();

public:
	void set(const StringBase &other);
	bool startsWith(const char *prefix, int len) const;
	int compare(const StringBase &other) const;
	int getLength() const { return m_data ? m_data->length : 0; }

private:
	Header *m_data;
};

class AsciiString : public StringBase<char>
{
public:
	AsciiString() {}
	AsciiString(const AsciiString &source, int start, int len) : StringBase<char>(source, start, len) {}
	~AsciiString() {}
};

// Rva00194810Split.cpp: splits a name on its first '/'.
class BfmeWordEL : public AsciiString
{
};

namespace _STL
{
template <class First, class Second>
struct pair
{
	First first;
	Second second;
	~pair(); // 0x000DFB20
};
}

typedef _STL::pair<AsciiString, AsciiString> AsciiStringPair;

// The splitter's own unit names the returned pair BfmePairEL. A definition of
// that class here would give its destructor a body retail does not have, so the
// call goes through a type that returns the pair itself.
struct BfmePairEL;
BfmePairEL __cdecl Rva00194810(const BfmeWordEL &name);
typedef AsciiStringPair (__cdecl *SplitName)(const BfmeWordEL &name);

// Two string references assigned from one pair, in the manner of a tie().
// The same shape exists out of line at 0x000DF920.
struct StringPairTie
{
	StringPairTie(AsciiString &first, AsciiString &second) : m_first(first), m_second(second) {}
	void operator=(const AsciiStringPair &pair)
	{
		m_first.set(pair.first);
		m_second.set(pair.second);
	}

	AsciiString &m_first;
	AsciiString &m_second;
};

class StaticNameKey
{
public:
	NameKeyType key() const;
};

extern const StaticNameKey TheKey_playerFaction;
extern const StaticNameKey TheKey_playerName;
extern const StaticNameKey TheKey_teamOwner;
extern const StaticNameKey TheKey_teamName;

class Dict
{
public:
	AsciiString getAsciiString(NameKeyType key, Bool *exists = 0) const;

private:
	void *m_data;
};

class SidesInfo
{
public:
	Dict *getDict() { return &m_dict; }

private:
	void *m_buildList;
	Dict m_dict; // +0x04
	char m_prefix[0x10];
};

// Element of the vector SidesListWriteTeams.cpp walks: a chain of slots
// headed by slot 0.
struct TeamInfoSlot
{
	short m_next;
	char m_unknown02[0x0a];
	Dict m_dict; // +0x0C
};

class SidesList
{
public:
	Int getNumSides() const { return m_numSides; }
	SidesInfo *getSideInfo(Int side) { return side >= 0 && side < m_numSides ? &m_sides[side] : 0; }
	TeamInfoSlot *getTeams() const { return m_teams; }
	Int getFirstTeamID() const { return getTeams()[0].m_next; }
	Int getNextTeamID(Int id) const { return getTeams()[id].m_next; }
	Dict *getTeamDict(Int id) { return &getTeams()[id].m_dict; }

private:
	char m_prefix[0x28];
	Int m_numSides;       // +0x28
	SidesInfo m_sides[32]; // +0x2C
	char m_unknown32c[0x63c - 0x32c];
	TeamInfoSlot *m_teams; // +0x63C
};

class Team;

class TeamFactory
{
public:
	Team *findTeam(const AsciiString &name);
	Team *findTeam(const AsciiString &owner, const AsciiString &name);
};

extern TeamFactory *TheTeamFactory;
extern SidesList *TheSidesList;

class Player
{
public:
	Team *getDefaultTeam() { return m_defaultTeam; }

private:
	char m_unknown00[0x230];
	Team *m_defaultTeam; // +0x230
};

class MapObject;

class PlayerList
{
public:
	Team *Rva000E0640(AsciiString owner, MapObject *mapObject);
	Player *getNeutralPlayer() { return m_players[0]; }

private:
	char m_prefix[0x14];
	Player *m_players[1]; // +0x14
};

Team *PlayerList::Rva000E0640(AsciiString owner, MapObject *mapObject)
{
	Team *team = TheTeamFactory->findTeam(owner);
	if (team)
		return team;

	AsciiString playerPart;
	StringPairTie(playerPart, owner) = ((SplitName)Rva00194810)(static_cast<BfmeWordEL &>(owner));
	if (playerPart.startsWith("Plyr", 4))
	{
		AsciiString playerSuffix(playerPart, 4, playerPart.getLength() - 4);
		for (Int i = 0; i < TheSidesList->getNumSides(); ++i)
		{
			Dict *sideDict = TheSidesList->getSideInfo(i)->getDict();
			Bool exists;
			AsciiString faction = sideDict->getAsciiString(TheKey_playerFaction.key(), &exists);
			if (exists && faction.startsWith("Faction", 7))
			{
				AsciiString factionName(faction, 7, faction.getLength() - 7);
				if (factionName.compare(playerSuffix) == 0)
				{
					AsciiString playerName = sideDict->getAsciiString(TheKey_playerName.key());
					for (Int id = TheSidesList->getFirstTeamID(); id != 0; id = TheSidesList->getNextTeamID(id))
					{
						Dict *teamDict = TheSidesList->getTeamDict(id);
						AsciiString teamOwner = teamDict->getAsciiString(TheKey_teamOwner.key(), &exists);
						if (teamOwner.compare(playerName) == 0)
						{
							AsciiString teamName = teamDict->getAsciiString(TheKey_teamName.key(), &exists);
							team = TheTeamFactory->findTeam(teamOwner, teamName);
							if (team)
								return team;
						}
					}
				}
			}
		}
	}
	return getNeutralPlayer()->getDefaultTeam();
}
