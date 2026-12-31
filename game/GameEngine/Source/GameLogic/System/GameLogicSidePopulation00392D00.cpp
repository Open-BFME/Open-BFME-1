// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// ?CreateMPPlayers@GameLogic@@QAEXURva00392D00SkirmishFlag@@H@Z
// Retail 0x00392D00..0x00393631 (2353 bytes, ret 0x0C at +0x92E).
//
// Identity (BFME 1 target evidence): the sole caller is GameLogic::startNewGame
// (0x00394260), which calls ILT 0x000298E3 at +0x6EB with its own GameLogic
// receiver in ECX, after pushing the load-progress base 3 and building an
// 8-byte by-value object whose second word is startNewGame's encoded skirmish
// flag (0x637AB774 / 0x412A3267, tested through Rva00389840). The body reads
// GameLogic+0x118 (m_loadScreen, name_oracle) and the progress arrays at
// +0x120/+0x128 (initTimeOutValues' m_progressCompleteTimeout). It is the
// side-population block of Zero Hour's startNewGame (GameLogic.cpp, from
// `progressCount = LOAD_PROGRESS_SIDE_POPULATION` through the per-slot
// addSide/addTeam loop), moved into its own GameLogic member.
//
// Donor provenance: BFME 2 inputs/reference/open-bfme-2 @ e2e99959950e,
// Code/GameEngine/Source/GameLogic/System/GameLogicInit.cpp
// GameLogic::CreateMPPlayers (lines 3717-3920) supplied the BFME statement
// order: slot names first ("Player_%d" / "Observer_%d"), the PlyrCreeps
// enemy list, the unused findSideInfo(name) before addSide, the start-position
// byte +2 test feeding playerAIType. BFME 1 differs from the donor: the
// skirmish flag is the encoded by-value object, the first loop skips slots for
// which GameInfo vslot 13 is true, slot names live at GameSlot+0x2C, start
// money is GameInfo+0x50 and there is no living-world id.
//
// Name (EA evidence): targets/game/reverse/ea_evidence.csv records
// 0x00392D00 -> GameLogic::CreateMPPlayers with kind=chain, strength=strong
// (ea-worldbuilder-labels.md), which is this row's own name now.
//
// Compiler shape notes (measured in build/wf/0x00392d00, see handoff.md):
// - UnicodeString::compare(const WideChar*) must be inlined; only __forceinline
//   inlines it in this 2.3 KB body, and its loop must leave through `break`
//   with the difference tested after the loop (retail's tail layout).
// - Rva00389840 (BigObfHookWrappers.cpp) is inlined into retail's body; a
//   static copy of its source reproduces that without a second external
//   definition of ?Rva00389840@@YAHHH@Z.
// - `game` is assigned after the TheGameInfo test, as in the BFME 2 donor
//   (retail tests EAX, then copies it to EBX).
// - Start money reads the key through key() directly so the value is pushed
//   first; the other keys go through the inline conversion operator (key
//   first for playerIsHuman).
// - The inline accessors (getNameKey, getColor, the night colour) and
//   `name = playerName` stay as written: replacing them with direct field
//   reads or set() rotates scratch registers elsewhere in the body.
#include <string.h>
#include <wchar.h>
#include "../../../../Libraries/Source/string/StringBase.h"
template<> inline void StringBase<char>::concat(const char *s) { concat(s, (int)strlen(s)); }
template<> inline void StringBase<char>::concat(const StringBase<char> &s) { concat(s.str(), s.getLength()); }
template<> inline void StringBase<char>::set(const char *s) { set(s, (int)strlen(s)); }
template<> inline bool StringBase<char>::isEmpty() const { return !m_data || m_data->length == 0; }
#include "ascii_string.h"

// BFME's UnicodeString is a StringBase<wchar_t> wrapper; retail inlines its
// C-string compare (wcslen through the CRT import, then a word loop).
class UnicodeString : public StringBase<wchar_t>
{
public:
	~UnicodeString() {}
	__forceinline int compare(const wchar_t *s) const
	{
		int thatLen = s ? (int)wcslen(s) : 0;
		int thisLen = getLength();
		const wchar_t *thisData = str();
		int n = thisLen < thatLen ? thisLen : thatLen;
		int c = 0;
		while (n > 0)
		{
			if (*thisData != *s)
			{
				c = *thisData - *s;
				break;
			}
			++thisData;
			++s;
			--n;
		}
		if (c != 0)
			return c;
		return thisLen - thatLen;
	}
};

typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;
#define TRUE true
#define FALSE false
#define MAX_SLOTS 8

enum NameKeyType { NAMEKEY_INVALID = 0 };

class StaticNameKey
{
public:
	NameKeyType key() const;
	inline operator NameKeyType() const { return key(); }
private:
	mutable NameKeyType m_key;
	const char *m_name;
};

// WellKnownKeys order (8-byte keys from 0x012A7918): playerName, playerIsHuman,
// playerIsSkirmish, playerDisplayName, playerFaction, playerEnemies,
// playerAllies, playerStartMoney, playerColor, playerNightColor,
// multiplayerStartIndex, skirmishDifficulty, multiplayerIsLocal,
// playerIsPreorder, then BFME's playerAIType (0x012A7988).
extern const StaticNameKey TheKey_playerName;
extern const StaticNameKey TheKey_playerIsHuman;
extern const StaticNameKey TheKey_playerIsSkirmish;
extern const StaticNameKey TheKey_playerDisplayName;
extern const StaticNameKey TheKey_playerFaction;
extern const StaticNameKey TheKey_playerEnemies;
extern const StaticNameKey TheKey_playerAllies;
extern const StaticNameKey TheKey_playerStartMoney;
extern const StaticNameKey TheKey_playerColor;
extern const StaticNameKey TheKey_playerNightColor;
extern const StaticNameKey TheKey_multiplayerStartIndex;
extern const StaticNameKey TheKey_skirmishDifficulty;
// Retail records this key non-const (?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A).
extern StaticNameKey TheKey_multiplayerIsLocal;
extern const StaticNameKey TheKey_playerIsPreorder;
extern const StaticNameKey TheKey_playerAIType;
extern const StaticNameKey TheKey_teamName;
extern const StaticNameKey TheKey_teamOwner;
extern const StaticNameKey TheKey_teamIsSingleton;

class Dict
{
public:
	Dict(Int numPairsToPreAllocate = 0);
	~Dict() { releaseData(); }
	void clear();
	void setBool(NameKeyType key, Bool value);
	void setInt(NameKeyType key, Int value);
	void setAsciiString(NameKeyType key, const AsciiString &value);
	void setUnicodeString(NameKeyType key, const UnicodeString &value);
private:
	void releaseData();
	void *m_data;
};

AsciiString KEYNAME(NameKeyType nk);

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};
extern NameKeyGenerator *TheNameKeyGenerator;

class PlayerTemplate
{
public:
	NameKeyType getNameKey() const { return m_nameKey; }
private:
	NameKeyType m_nameKey;
};

class PlayerTemplateStore
{
public:
	const PlayerTemplate *getNthPlayerTemplate(Int i) const;
	const PlayerTemplate *findPlayerTemplate(NameKeyType namekey) const;
};
extern PlayerTemplateStore *ThePlayerTemplateStore;

// The night colour accessor is read through a TU-local name: retail's only
// ?getNightColor@MultiplayerColorDefinition@@QBEHXZ body is the 4-byte
// accessor at 0x0008DE80 (MultiplayerColorDefinitionGetNightColor.cpp).
class MultiplayerColorDefinition
{
public:
	Int getColor() const { return m_color; }
	Int getNightColorRva008DE80() const { return m_colorNight; }
private:
	char m_pad00[0x10];
	Int m_color;			// +0x10
	char m_pad14[0x0c];
	Int m_colorNight;		// +0x20
};

class MultiplayerSettings
{
public:
	MultiplayerColorDefinition *getColor(Int which);
};
extern MultiplayerSettings *TheMultiplayerSettings;

// MapMetaData keeps one 20-byte record per start position from +0x54
// (populateRandomSideAndColor reads the faction set at +8); only byte +2 is
// read here.
struct Rva00392D00StartPosition
{
	char m_pad0[2];
	Bool m_flag02;			// +0x02
	char m_pad3[0x11];
};

class MapMetaData
{
public:
	char m_pad00[0x54];
	Rva00392D00StartPosition m_startPositions[MAX_SLOTS];	// +0x54
};

class MapCache
{
public:
	const MapMetaData *findMap(AsciiString mapName);
};
extern MapCache *TheMapCache;

class GameSlot
{
public:
	Bool isHuman() const;
	Bool isOccupied() const;
	UnicodeString getName() const;
	Int getState() const { return m_state; }
	Int getColor() const { return m_color; }
	Int getStartPos() const { return m_startPos; }
	Int getPlayerTemplate() const { return m_playerTemplate; }
	Int getTeamNumber() const { return m_teamNumber; }
	void *m_vtbl;
	Int m_state;			// +0x04
	char m_pad08[4];
	Int m_color;			// +0x0C
	Int m_startPos;			// +0x10
	Int m_playerTemplate;	// +0x14
	Int m_teamNumber;		// +0x18
	char m_pad1c[0x10];
	AsciiString m_name2C;	// +0x2C, the slot's side name (Player_N / Observer_N)
};

// GameInfo vtable (retail 0x01102F7C): getLocalSlotNum at +0x14, and a Bool
// query at +0x34 whose base body (0x00098F40) returns false.
class GameInfo
{
public:
	virtual Int slot00();
	virtual Int slot01();
	virtual void reset();
	virtual void startGame(Int gameID);
	virtual Bool amIHost() const;
	virtual Int getLocalSlotNum() const;
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual Bool slot13();
	GameSlot *getSlot(Int slotNum);
	AsciiString getMap() const;
	Bool isPlayerPreorder(Int index);
	char m_pad04[0x4c];
	Int m_startMoney50;		// +0x50
};
extern GameInfo *TheGameInfo;

class SidesInfo
{
public:
	Dict *getDict() { return &m_dict; }
private:
	void *m_pad0;
	Dict m_dict;			// +0x04
};

// SidesList::addSide is the body the ledger names BfmeThingCMC::bfmeAddCMC
// (0x0019A780 via ILT 0x0001CA12); addTeam is m_teamrec (+0x630) append
// (0x0019BA40 via ILT 0x00045DC7), as in GameLogicDup003865B0.cpp.
class BfmeThingCMC
{
public:
	Int bfmeAddCMC(void *d);
};

class Rva0019BE80TeamRec
{
public:
	Int append(const Dict *d);
};

class SidesList
{
public:
	SidesInfo *findSideInfo(AsciiString name, Int *index = 0);
};
extern SidesList *TheSidesList;

class Rva009EB960 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void update(); };
extern Rva009EB960 *Rva0134FAA0;
void Rva0090F050();

extern "C" unsigned long __stdcall bfme_timeGetTime(void);

// The obfuscated hook wrapper retail inlines here: the same source as
// BFME_OBF_WRAPPER(Rva00389840, g_Slot012BC84C, Obf003882C0, Gen00385AE0) in
// game/GameEngine/Source/Common/BigObfHookWrappers.cpp.
typedef int (__cdecl *BigObfHook)(void *, void *, __int64);
struct BigObfSlot
{
	BigObfHook m_hook;
	BigObfHook m_alt;
	char m_pad[0x80];
	void *m_a;
	void *m_b;
};
extern BigObfSlot g_Slot012BC84C;
class Obf003882C0
{
public:
	Obf003882C0(int *a, int *b);
	unsigned int m_bits[8];
};
extern "C" void __identifier("?d_00385ae0@@YAXXZ")() throw(...);
static __forceinline int __cdecl Gen00385AE0(int a, int b)
{
    typedef int (__cdecl *Function)(int, int);
    return reinterpret_cast<Function>(&__identifier("?d_00385ae0@@YAXXZ"))(a, b);
}

static int __cdecl Rva00389840(int a, int b)
{
	BigObfHook hook = g_Slot012BC84C.m_hook;
	if (hook)
		goto hot;
	if (g_Slot012BC84C.m_alt)
	{
hot:
		void *pa = g_Slot012BC84C.m_a;
		void *pb = g_Slot012BC84C.m_b;
		Obf003882C0 o(&a, &b);
		return hook(pa, pb, (__int64)(int)&o);
	}
	return Gen00385AE0(a, b);
}

// startNewGame's encoded skirmish flag, passed by value: the caller writes
// only the second word.
struct Rva00392D00SkirmishFlag
{
	UnsignedInt m_unused;
	UnsignedInt m_value;
};

class LoadScreen
{
public:
	virtual void v0();
	virtual void update(Int percent);
};

class GameLogic
{
public:
	void CreateMPPlayers(Rva00392D00SkirmishFlag isSkirmish, Int progressBase);
	void updateLoadProgressRva00392D00(Int progress)
	{
		if (m_loadScreen)
			m_loadScreen->update(progress);
	}
	void lastHeardFrom(Int playerID)
	{
		if (playerID >= 0 && playerID < MAX_SLOTS)
			m_progressCompleteTimeout[playerID] = bfme_timeGetTime();
	}
	char m_pad000[0x118];
	LoadScreen *m_loadScreen;						// +0x118
	char m_pad11c[4];
	Bool m_progressComplete[MAX_SLOTS];				// +0x120
	UnsignedInt m_progressCompleteTimeout[MAX_SLOTS];	// +0x128
};

void GameLogic::CreateMPPlayers(Rva00392D00SkirmishFlag isSkirmish, Int progressBase)
{
	if (!TheGameInfo)
		return;
	GameInfo *game = TheGameInfo;
	Int i;
	for (i = 0; i < MAX_SLOTS; ++i)
	{
		GameSlot *slot = game->getSlot(i);
		if (!slot || !slot->isOccupied())
			continue;
		if (game->slot13())
			continue;

		AsciiString playerName;
		if (slot->getPlayerTemplate() >= 0)
			playerName.format("Player_%d", slot->getStartPos() + 1);
		else
			playerName.format("Observer_%d", i + 1);
		slot->m_name2C = playerName;
	}

	AsciiString creepsName("PlyrCreeps");
	AsciiString creepsEnemies;
	Bool hasCreepsSide = TheSidesList->findSideInfo(creepsName) != 0;

	for (i = 0; i < MAX_SLOTS; ++i)
	{
		Rva0134FAA0->update();
		Rva0090F050();

		GameSlot *slot = game->getSlot(i);
		if (!slot || !slot->isHuman())
		{
			m_progressComplete[i] = TRUE;
			lastHeardFrom(i);
		}
		if (!slot || !slot->isOccupied())
			continue;

		Dict player;
		player.clear();
		const AsciiString &name = slot->m_name2C;
		creepsEnemies.concat(" ");
		creepsEnemies.concat(name);
		player.setAsciiString(TheKey_playerName, name);
		player.setBool(TheKey_playerIsHuman, slot->isHuman());
		player.setUnicodeString(TheKey_playerDisplayName, slot->getName());
		const PlayerTemplate *templateData;
		if (slot->getPlayerTemplate() >= 0)
			templateData = ThePlayerTemplateStore->getNthPlayerTemplate(slot->getPlayerTemplate());
		else
			templateData = ThePlayerTemplateStore->findPlayerTemplate(TheNameKeyGenerator->nameToKey("FactionObserver"));
		if (templateData)
			player.setAsciiString(TheKey_playerFaction, KEYNAME(templateData->getNameKey()));
		if (game->isPlayerPreorder(i))
			player.setBool(TheKey_playerIsPreorder, TRUE);

		AsciiString enemies;
		AsciiString allies;
		Int team = slot->getTeamNumber();
		for (Int j = 0; j < MAX_SLOTS; ++j)
		{
			Rva0134FAA0->update();
			Rva0090F050();

			GameSlot *teamSlot = game->getSlot(j);
			if (i == j || !teamSlot->isOccupied())
				continue;

			Bool enemy = FALSE;
			if (team == -1 || teamSlot->getTeamNumber() != team)
				enemy = TRUE;
			if (enemy)
			{
				if (!enemies.isEmpty())
					enemies.concat(" ");
				enemies.concat(teamSlot->m_name2C);
			}
			else
			{
				if (!allies.isEmpty())
					allies.concat(" ");
				allies.concat(teamSlot->m_name2C);
			}
		}
		if (hasCreepsSide)
		{
			enemies.concat(" ");
			enemies.concat(creepsName);
		}
		player.setAsciiString(TheKey_playerAllies, allies);
		player.setAsciiString(TheKey_playerEnemies, enemies);

		player.setInt(TheKey_playerColor, TheMultiplayerSettings->getColor(slot->getColor())->getColor());
		player.setInt(TheKey_playerNightColor, TheMultiplayerSettings->getColor(slot->getColor())->getNightColorRva008DE80());
		player.setInt(TheKey_multiplayerStartIndex, slot->getStartPos());
		player.setBool(TheKey_multiplayerIsLocal, slot->isHuman() && (slot->getName().compare(game->getSlot(game->getLocalSlotNum())->getName().str()) == 0));

		if (game->m_startMoney50 >= 0)
			player.setInt(TheKey_playerStartMoney.key(), game->m_startMoney50);

		Int start = slot->getStartPos();
		if (start >= 0 && start < MAX_SLOTS)
		{
			const MapMetaData *metadata = TheMapCache->findMap(game->getMap());
			if (metadata)
			{
				const Rva00392D00StartPosition &position = metadata->m_startPositions[start];
				if (!position.m_flag02)
					player.setAsciiString(TheKey_playerAIType, AsciiString::TheEmptyString);
			}
		}

		if (Rva00389840(isSkirmish.m_value, isSkirmish.m_value))
		{
			player.setBool(TheKey_playerIsSkirmish, true);
			switch (slot->getState())
			{
			case 2: player.setInt(TheKey_skirmishDifficulty, 0); break;
			case 3: player.setInt(TheKey_skirmishDifficulty, 1); break;
			case 4: player.setInt(TheKey_skirmishDifficulty, 2); break;
			default: break;
			}
		}

		TheSidesList->findSideInfo(name);
		((BfmeThingCMC *)TheSidesList)->bfmeAddCMC(&player);

		AsciiString teamName;
		teamName.set("team");
		teamName.concat(name);

		player.clear();
		player.setAsciiString(TheKey_teamName, teamName);
		player.setAsciiString(TheKey_teamOwner, name);
		player.setBool(TheKey_teamIsSingleton, true);
		((Rva0019BE80TeamRec *)((char *)TheSidesList + 0x630))->append(&player);

		updateLoadProgressRva00392D00(progressBase + i);
	}

	if (hasCreepsSide)
	{
		SidesInfo *side = TheSidesList->findSideInfo(creepsName);
		side->getDict()->setAsciiString(TheKey_playerAllies, AsciiString(""));
		side->getDict()->setAsciiString(TheKey_playerEnemies, creepsEnemies);
	}
}
