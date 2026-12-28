// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Ob1 /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source
// stlport
// Player::initFromDict(const Dict *), retail 0x000DB020, 3751 bytes.
// PlayerList::newGame is the only caller. Zero Hour's twin is Player.cpp:808;
// evidence in targets/game/reverse/identity_evidence/0x000db020.md.
// BFME copies the scripts and teams of a skirmish side to the player: a human
// takes the side named "SkirmishHuman", a computer player the side that
// findSkirmishSide or findSkirmishTemplateSide returns.
// The bodies of both compare overloads and of setPlayerType are visible on
// purpose: retail inlines them at some sites, knows that compare can't throw,
// and keeps the two EH states of setPlayerType's dead allocations.
#define __PLACEMENT_VEC_NEW_INLINE
#include "ascii_string.h"
#include "unicode_string.h"
#define ASCIISTRING_H
#define UNICODESTRING_H
#include "Lib/BaseType.h"
#include "Common/Debug.h"
#include "Common/Dict.h"
#include <vector>
#include <hash_map>

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@Squad@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000D1970Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@Squad@@MAEXPAVXfer@@@Z")() throw(...);

// 0x0005FEB0
template <> inline int StringBase<char>::compare(const StringBase<char> &str) const
{
	int otherLength = str.m_data ? str.m_data->length : 0;
	const char *otherData = str.m_data ? str.m_data->data : (const char *)"";
	int length = m_data ? m_data->length : 0;
	const char *data = m_data ? m_data->data : (const char *)"";
	int result = memcmp(data, otherData, length < otherLength ? length : otherLength);
	return result ? result : length - otherLength;
}
// 0x000A2BB0
template <> __declspec(noinline) inline int StringBase<char>::compare(const char *str) const
{
	const int strLen = str ? (int)strlen(str) : 0;
	const int len = m_data ? m_data->length : 0;
	const char *data = m_data ? m_data->data : "";
	int result = memcmp(data, str, len < strLen ? len : strLen);
	if (result == 0)
		result = len - strLen;
	return result;
}
inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->~StringBase<unsigned short>();
}
inline UnicodeString &UnicodeString::operator=(const UnicodeString &r)
{
	((StringBase<unsigned short> *)this)->set(*(const StringBase<unsigned short> *)&r);
	return *this;
}
class Deletable { public: virtual ~Deletable(); };
class Gen0035E3B0;
class Host0035E450 { public: Gen0035E3B0 *create(); };
class ScriptList : public Deletable
{
public:
	ScriptList *duplicate() { return (ScriptList *)((Host0035E450 *)this)->create(); }
};
class Rva0019BE80TeamRec { public: int append(const Dict *); };
class BfmeIndexedNodesFM { public: void bfmeRelease(int); };
struct PlayerSideInfo
{
	int field_0;
	Dict dict;
	ScriptList *scripts;
	char field_c[12];
	Dict *getDict() { return &dict; }
};
struct PlayerTeamNode
{
	short next, previous, reserved, free;
	int generation;
	Dict dict;
};
struct PlayerTeamList
{
	char prefix[12];
	_STL::vector<PlayerTeamNode> nodes;
	short numActive, freeHead;
	int getFirst() { return nodes[0].next; }
	int getNext(int i) { return nodes[i].next; }
	Dict *getDict(int i) { return &nodes[i].dict; }
};
struct PlayerSidesList
{
	char prefix[0x28];
	int numSides;
	PlayerSideInfo sides[32];
	int numSkirmishSides;
	PlayerSideInfo skirmishSides[32];
	PlayerTeamList teams, skirmishTeams;
	PlayerSideInfo *getSide(int i) { return i < 0 || i >= numSides ? 0 : &sides[i]; }
	PlayerSideInfo *getSkirmishSide(int i) { return i < 0 || i >= numSkirmishSides ? 0 : &skirmishSides[i]; }
};
class SidesList;
extern SidesList *TheSidesList;
#define SIDES ((PlayerSidesList *)TheSidesList)
extern const StaticNameKey TheKey_playerFaction, TheKey_playerDisplayName, TheKey_playerName, TheKey_playerIsSkirmish,
	TheKey_multiplayerStartIndex, TheKey_playerIsHuman, TheKey_playerIsPreorder, TheKey_playerAIType,
	TheKey_skirmishDifficulty, TheKey_playerStartMoney, TheKey_teamOwner, TheKey_teamName;
extern const StaticNameKey TheKey_playerFactionIcon;
// Not a Zero Hour WellKnownKey: retail 0x012A7990 holds { 0, "playerFactionIcon" }.
const StaticNameKey TheKey_playerFactionIcon("playerFactionIcon");
#define KEY(name) ((name).key())

class PlayerTemplate
{
public:
	char m_pad00[8];
	AsciiString m_side;
	char m_pad0C[0xbc - 0xc];
	bool m_observer;
};
class PlayerTemplateStore
{
public:
	const PlayerTemplate *findPlayerTemplate(NameKeyType key) const;
};
extern PlayerTemplateStore *ThePlayerTemplateStore;
class GameInfo
{
public:
	virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0C();
	virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1C();
	virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2C();
	virtual void s30(); virtual bool s34(); // +0x34
};
extern GameInfo *TheGameInfo;
class GameLogic;
extern GameLogic *TheGameLogic;
struct GameLogicModeView { char m_pad[0x10c]; int m_gameMode; };
class ScriptEngine;
extern ScriptEngine *TheScriptEngine;
struct ScriptEngineView { char m_pad[0x17620]; int m_difficulty; };
class Money { public: void deposit(unsigned int amount, bool flag); int m_words[3]; };
class Handicap { public: void readFromDict(const Dict *); int m_words[4]; };
class Rva000C9330Player { public: void readColorsFromDict(const Dict *); };
class Rva000D1C30Owner { public: bool findSkirmishTemplateSide(int *); };
class Player;
class AIPlayer
{
public:
	AIPlayer(Player *player);
	virtual ~AIPlayer();
	char m_pad04[0x28];
	int m_difficulty;
	char m_pad30[0x78 - 0x30];
};
class AISkirmishPlayer { public: AISkirmishPlayer(Player *player); char m_body[0xa0]; };
struct AiDataView { char m_pad[0x65]; bool m_forceSkirmishAI; };
struct AIView
{
	const AiDataView *getAiData() { return m_data; }
	char m_pad[0x14];
	AiDataView *m_data;
};
class AI;
extern AI *TheAI;
class Rva000E6090 { public: Rva000E6090(); virtual ~Rva000E6090(); int m_words[2]; };
class TunnelTracker { public: TunnelTracker(); virtual ~TunnelTracker(); int m_words[7]; };
class Squad
{
public:
	Squad() : idsBegin(0), idsEnd(0), idsCapacity(0), objectsBegin(0), objectsEnd(0), objectsCapacity(0) {}
	virtual ~Squad();
	unsigned int idsBegin, idsEnd, idsCapacity, objectsBegin, objectsEnd, objectsCapacity;
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Squad, "?loadPostProcess@Squad@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Squad, "?name@Rva000D1970Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Squad, "?xfer@Squad@@MAEXPAVXfer@@@Z" )
};
typedef _STL::hashtable<_STL::pair<const int, Relationship>, int, _STL::hash<int>, _STL::_Select1st<_STL::pair<const int, Relationship> >, _STL::equal_to<int>, _STL::allocator<_STL::pair<const int, Relationship> > > PlayerRelationTable;
typedef _STL::hashtable<_STL::pair<const unsigned int, Relationship>, unsigned int, _STL::hash<unsigned int>, _STL::_Select1st<_STL::pair<const unsigned int, Relationship> >, _STL::equal_to<unsigned int>, _STL::allocator<_STL::pair<const unsigned int, Relationship> > > TeamRelationTable;
namespace _STL
{
template <> void PlayerRelationTable::clear();
template <> void TeamRelationTable::clear();
}
struct PlayerRelations { void *m_vtable; PlayerRelationTable m_map; };
struct TeamRelations { void *m_vtable; TeamRelationTable m_map; };

class Player
{
public:
	void initFromDict(const Dict *);
	void init(const PlayerTemplate *);
	void setPlayerType(PlayerType, bool);
	bool findSkirmishSide(int *);
	void rva000D1E30(const AsciiString &);
	void readColors(const Dict *d) { ((Rva000C9330Player *)this)->readColorsFromDict(d); }

private:
	char m_pad00[8];
	UnicodeString m_playerDisplayName;
	Handicap m_handicap;
	AsciiString m_playerName;
	NameKeyType m_playerNameKey;
	int m_playerIndex;
	AsciiString m_side;
	PlayerType m_playerType;
	char m_pad30[0x48 - 0x30];
	Money m_money;
	char m_pad54[0x220 - 0x54];
	AIPlayer *m_ai;
	int m_mpStartIndex;
	Rva000E6090 *m_resourceGatheringManager;
	TunnelTracker *m_tunnelSystem;
	char m_pad230[0x5c];
	PlayerRelations *m_playerRelations;
	TeamRelations *m_teamRelations;
	char m_pad294[3];
	bool m_isPreorder;
	char m_pad298[7];
	bool m_attackedBy[32];
	char m_pad2BF[5];
	int m_attackedFrame[32];
	unsigned short m_344;
	char m_pad346[0x654 - 0x346];
	Squad *m_squads[10];
	Squad *m_currentSelection;
	char m_pad680[0x18];
	AsciiString m_factionIcon;
};

// 0x000C9240
inline void Player::setPlayerType(PlayerType type, bool skirmish)
{
	m_playerType = type;

	delete m_ai;
	m_ai = 0;

	if (type == PLAYER_COMPUTER)
	{
		if (skirmish || reinterpret_cast<AIView *>(TheAI)->getAiData()->m_forceSkirmishAI)
			m_ai = reinterpret_cast<AIPlayer *>(new AISkirmishPlayer(this));
		else
			m_ai = new AIPlayer(this);
	}
}
// ?initFromDict@Player@@QAEXPBVDict@@@Z
void Player::initFromDict(const Dict *d)
{
	AsciiString tmplname = d->getAsciiString(KEY(TheKey_playerFaction));
	const PlayerTemplate *pt = ThePlayerTemplateStore->findPlayerTemplate(TheNameKeyGenerator->nameToKey(tmplname.str()));
	init(pt);
	m_playerDisplayName = d->getUnicodeString(KEY(TheKey_playerDisplayName));
	AsciiString pname = d->getAsciiString(KEY(TheKey_playerName));
	m_playerName = pname;
	m_playerNameKey = TheNameKeyGenerator->nameToKey(pname.str());

	bool exists;
	bool skirmish = false;
	bool forceHuman = false;
	if (!pt->m_observer && d->getBool(KEY(TheKey_playerIsSkirmish), &exists))
	{
		for (int spIdx = 0; spIdx < SIDES->numSkirmishSides; ++spIdx)
		{
			AsciiString spFaction = SIDES->getSkirmishSide(spIdx)->getDict()->getAsciiString(KEY(TheKey_playerFaction));
			const PlayerTemplate *spt = ThePlayerTemplateStore->findPlayerTemplate(TheNameKeyGenerator->nameToKey(spFaction.str()));
			if (spt && spt->m_side.StringBase<char>::compare(m_side) == 0)
			{
				skirmish = true;
				break;
			}
		}
		if (!skirmish)
			forceHuman = true;
	}

	m_mpStartIndex = d->getInt(KEY(TheKey_multiplayerStartIndex), &exists);
	readColors(d);

	if (d->getBool(KEY(TheKey_playerIsHuman)) || forceHuman)
	{
		setPlayerType(PLAYER_HUMAN, false);
		if (d->getBool(KEY(TheKey_playerIsPreorder), &exists))
			m_isPreorder = true;
		if (SIDES->numSkirmishSides > 0
			&& d->getAsciiString(KEY(TheKey_playerName)).compare("ReplayObserver") != 0
			&& tmplname.compare("FactionObserver") != 0)
		{
			if (TheGameInfo->s34())
			{
				AsciiString wanted = "PlayerHuman";
				for (int i = 0; i < SIDES->numSkirmishSides; ++i)
				{
					PlayerSideInfo *side = SIDES->getSkirmishSide(i);
					if (side)
					{
						Dict *sideDict = side->getDict();
						if (sideDict)
						{
							AsciiString sideName = sideDict->getAsciiString(KEY(TheKey_playerName));
							if (sideName.StringBase<char>::compare(wanted) == 0)
							{
								readColors(sideDict);
								break;
							}
						}
					}
				}
			}
			if (d->getType(KEY(TheKey_playerAIType)) != Dict::DICT_ASCIISTRING)
			{
				AsciiString wanted = "SkirmishHuman";
				for (int i = 0; i < SIDES->numSkirmishSides; ++i)
				{
					if (SIDES->getSkirmishSide(i)->getDict()->getAsciiString(KEY(TheKey_playerName)).compare(wanted) == 0)
					{
						if (SIDES->getSkirmishSide(i)->scripts)
						{
							ScriptList *source = SIDES->getSkirmishSide(i)->scripts;
							SIDES->getSide(m_playerIndex)->scripts = source->duplicate();
							AsciiString originalName = SIDES->getSkirmishSide(i)->getDict()->getAsciiString(KEY(TheKey_playerName));
							for (int j = SIDES->skirmishTeams.nodes[0].next; j; j = SIDES->skirmishTeams.nodes[j].next)
							{
								if (SIDES->skirmishTeams.nodes[j].dict.getAsciiString(KEY(TheKey_teamOwner)).compare(originalName) == 0)
								{
									Dict teamDict(SIDES->skirmishTeams.nodes[j].dict);
									AsciiString teamName = teamDict.getAsciiString(KEY(TheKey_teamName));
									if (teamName.compare(AsciiString("team") + originalName) == 0)
										teamDict.setAsciiString(KEY(TheKey_teamName), AsciiString("team") + pname);
									teamDict.setAsciiString(KEY(TheKey_teamOwner), pname);
									((Rva0019BE80TeamRec *)&SIDES->teams)->append(&teamDict);
								}
							}
						}
						break;
					}
				}
			}
			skirmish = false;
			if (((GameLogicModeView *)TheGameLogic)->m_gameMode != 6)
				rva000D1E30(pname);
		}
	}
	else
		setPlayerType(PLAYER_COMPUTER, skirmish);

	if (skirmish)
	{
		int skirmishNdx;
		{
			int foundIndex;
			if (!(TheGameInfo->s34() ? findSkirmishSide(&foundIndex) : ((Rva000D1C30Owner *)this)->findSkirmishTemplateSide(&foundIndex)))
				return;
			skirmishNdx = foundIndex;
		}
		int diffInt = d->getInt(KEY(TheKey_skirmishDifficulty), &exists);
		int difficulty = ((ScriptEngineView *)TheScriptEngine)->m_difficulty;
		if (exists)
			difficulty = diffInt;
		if (m_ai)
			m_ai->m_difficulty = difficulty;
		if (TheGameInfo->s34())
		{
			PlayerSideInfo *side = SIDES->getSkirmishSide(skirmishNdx);
			if (side)
				readColors(side->getDict());
		}
		if (TheGameInfo->s34() || d->getType(KEY(TheKey_playerAIType)) != Dict::DICT_ASCIISTRING)
		{
			ScriptList *scripts = SIDES->getSkirmishSide(skirmishNdx)->scripts->duplicate();
			delete SIDES->getSide(m_playerIndex)->scripts;
			SIDES->getSide(m_playerIndex)->scripts = scripts;
			int next;
			for (int i = SIDES->teams.nodes[0].next; i; i = next)
			{
				next = SIDES->teams.nodes[i].next;
				if (SIDES->teams.nodes[i].dict.getAsciiString(KEY(TheKey_teamOwner)).compare(pname) == 0)
					((BfmeIndexedNodesFM *)&SIDES->teams)->bfmeRelease(i);
			}
			AsciiString originalName = SIDES->getSkirmishSide(skirmishNdx)->getDict()->getAsciiString(KEY(TheKey_playerName));
			for (int j = SIDES->skirmishTeams.nodes[0].next; j; j = SIDES->skirmishTeams.nodes[j].next)
			{
				if (SIDES->skirmishTeams.nodes[j].dict.getAsciiString(KEY(TheKey_teamOwner)).compare(originalName) == 0)
				{
					Dict teamDict(SIDES->skirmishTeams.nodes[j].dict);
					AsciiString teamName = teamDict.getAsciiString(KEY(TheKey_teamName));
					if (teamName.compare(AsciiString("team") + originalName) == 0)
						teamDict.setAsciiString(KEY(TheKey_teamName), AsciiString("team") + pname);
					teamDict.setAsciiString(KEY(TheKey_teamOwner), pname);
					((Rva0019BE80TeamRec *)&SIDES->teams)->append(&teamDict);
				}
			}
		}
		if (!TheGameInfo->s34())
			rva000D1E30(pname);
	}

	if (m_resourceGatheringManager)
	{
		delete m_resourceGatheringManager;
		m_resourceGatheringManager = 0;
	}
	m_resourceGatheringManager = new Rva000E6090;
	if (m_tunnelSystem)
	{
		delete m_tunnelSystem;
		m_tunnelSystem = 0;
	}
	m_tunnelSystem = new TunnelTracker;

	m_handicap.readFromDict(d);
	m_playerRelations->m_map.clear();
	m_teamRelations->m_map.clear();
	int i;
	bool *attackedBy = m_attackedBy;
	for (i = 0; i < 32; ++i)
	{
		attackedBy[i] = false;
		m_attackedFrame[i] = 0;
	}
	m_344 = 0;

	int money = d->getInt(KEY(TheKey_playerStartMoney), &exists);
	if (exists)
		m_money.deposit(money, false);

	for (i = 0; i < 10; ++i)
	{
		if (m_squads[i])
		{
			delete m_squads[i];
			m_squads[i] = 0;
		}
		m_squads[i] = new Squad;
	}
	if (m_currentSelection)
	{
		delete m_currentSelection;
		m_currentSelection = 0;
	}
	m_currentSelection = new Squad;

	m_factionIcon = d->getAsciiString(KEY(TheKey_playerFactionIcon), &exists);
}
