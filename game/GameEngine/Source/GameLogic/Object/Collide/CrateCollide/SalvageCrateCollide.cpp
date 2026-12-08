// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /MD /EHsc /Iinputs/reference/shims/stringbaseunicode /Iinputs/reference/shims/asciistring_downloadmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /DBFME_MODULE_NO_MPO
// stlport
#define Matrix4x4 Matrix4
#define __PLACEMENT_VEC_NEW_INLINE

#include "PreRTS.h"
#include <vector>
#include "Common/GlobalData.h"
#include "Common/Player.h"
#include "GameClient/GameText.h"
#include "GameLogic/Object.h"
#include "GameLogic/Module/SalvageCrateCollide.h"

// Retail inlines ~UnicodeString: temporaries are released by a direct call to
// StringBase<unsigned short>::releaseBuffer (0x008881D0), not the ??1UnicodeString stub.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

struct BfmeSalvageModuleDataLayout
{
	char prefix[0x68];
	Int minimumMoney;
	Int maximumMoney;
};

struct BfmeSalvageLayout
{
	void *vtable;
	BfmeSalvageModuleDataLayout *moduleData;
	Object *object;
};

class GameLogicPortraitShim
{
public:
	Bool isInMultiplayerOrSkirmishGame();
};

class Gen_00083240
{
public:
	Real bfmeGet0(Int index) const;
};

class Rva000C97C0Player
{
public:
	Int adjustBountyForLivingWorld(Int bounty);
};

class BfmeQ1254
{
public:
	char prefix[0x1c4];
	UnsignedInt field1c4;
};

class BfmeS1254
{
public:
	BfmeQ1254 *bfmeGet1254();
};

class BfmeA1254
{
public:
	void bfmeDraw1254(BfmeS1254 *object, Int text);
};

class GameLogic;
class PlayerList;

extern GameLogic *TheGameLogic;
extern PlayerList *ThePlayerList;		// retail [0x012ED748]
extern void j_0002dcfe();
extern void j_000389f6();
extern void j_0003a45e();

static __forceinline Int bfmeCurrentPlayerIndex(PlayerList *players)
{
	class PlayerListCall {};
	typedef Int (PlayerListCall::*Function)(Bool);
	union { void (*raw)(); Function member; } target;
	target.raw = j_000389f6;
	return (reinterpret_cast<PlayerListCall *>(players)->*target.member)(FALSE);
}

static __forceinline void bfmeAddMoneyEarned(ScoreKeeper *scoreKeeper, Int amount)
{
	class ScoreKeeperCall {};
	typedef void (ScoreKeeperCall::*Function)(Int);
	union { void (*raw)(); Function member; } target;
	target.raw = j_0003a45e;
	(reinterpret_cast<ScoreKeeperCall *>(scoreKeeper)->*target.member)(amount);
}

static __forceinline void bfmeDrawSalvageText(
	BfmeA1254 *draw, BfmeS1254 *object, Int text)
{
	typedef void (BfmeA1254::*Function)(BfmeS1254 *, Int);
	union { void (*raw)(); Function member; } target;
	target.raw = j_0002dcfe;
	(draw->*target.member)(object, text);
}

SalvageCrateCollide::SalvageCrateCollide(Thing *thing, const ModuleData *moduleData)
	: CrateCollide(thing, moduleData)
{
}

SalvageCrateCollide::~SalvageCrateCollide()
{
}

void SalvageCrateCollide::doMoney(Object *other)
{
	BfmeSalvageModuleDataLayout *md =
		reinterpret_cast<BfmeSalvageLayout *>(this)->moduleData;
	Int money;

	if (md->minimumMoney != md->maximumMoney)
		money = GetGameLogicRandomValue(md->minimumMoney, md->maximumMoney,
			"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Collide\\CrateCollide\\SalvageCrateCollide.cpp", 0xc4);
	else
		money = md->minimumMoney;

	if (money > 0) {
		if (reinterpret_cast<GameLogicPortraitShim *>(TheGameLogic)->
			isInMultiplayerOrSkirmishGame()) {
			Int playerIndex = bfmeCurrentPlayerIndex(ThePlayerList);
			Real factor = reinterpret_cast<Gen_00083240 *>(
				reinterpret_cast<char *>(TheWritableGlobalData) + 0xee0)->bfmeGet0(playerIndex);
			money = static_cast<Int>(money * factor);
		}

		Player *player = other->getControllingPlayer();
		if (player != NULL) {
			money = reinterpret_cast<Rva000C97C0Player *>(player)->
				adjustBountyForLivingWorld(money);
			reinterpret_cast<Money *>(reinterpret_cast<char *>(player) + 0x48)->deposit(money);
			bfmeAddMoneyEarned(
				reinterpret_cast<ScoreKeeper *>(reinterpret_cast<char *>(player) + 0x348), money);
		}

		UnicodeString moneyString;
		moneyString.format(TheGameText->fetch("GUI:AddCash"), money);
		bfmeDrawSalvageText(reinterpret_cast<BfmeA1254 *>(this),
			reinterpret_cast<BfmeS1254 *>(other), reinterpret_cast<Int>(&moneyString));
	}
}

class ExperienceTracker
{
public:
	Bool gainExpForLevel(Int levels, Bool canScaleForBonus, Bool provideFeedback);
};

struct Rva00218270Slot
{
	Object *m_object;
	float m_distance;
};

struct Rva00218270Cursor
{
	std::vector<Rva00218270Slot> m_entries;
	Rva00218270Slot *m_current;
};

class Rva00218270Wrap
{
public:
	Object *next()
	{
		if (m_cursor->m_current == m_cursor->m_entries.end())
			return 0;
		return (m_cursor->m_current++)->m_object;
	}

private:
	Rva00218270Cursor *m_cursor;
};

// 0x00218270, RET 4. The sweep consumes the iterator passed on the stack.
// No surviving use of an incoming this pointer distinguishes its source ABI.
void __stdcall Rva00218270Sweep(Rva00218270Wrap *units)
{
	for (Object *unit = units->next(); unit; unit = units->next())
	{
		// This TU's Zero Hour Object view puts the tracker at +0x1AC.
		// BFME 1's object.h and this range scan both place it at +0x210.
		ExperienceTracker *tracker = *reinterpret_cast<ExperienceTracker *const *>(
			reinterpret_cast<const char *>(unit) + 0x210);
		if (tracker)
			tracker->gainExpForLevel(1, true, false);
	}
}
