// ?doBountyForKill@Player@@QAEXPBVObject@@0@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport

// Retail calls the ILT entry 0x0001E0AB (body 0x00382C20).
#include "PreRTS.h"
#include "Common/UnicodeString.h"
#include "GameClient/Color.h"
#include "GameClient/GameText.h"

#include "../../../Include/Common/ScalarTypes.h"




// This pinned IAT slot is MSVCR71.dll!ceil (0x01359394).
extern "C" __declspec(dllimport) double __cdecl ceil(double value);

class Object
{
public:
	Int getBountyValueRva001C9310() const;
	Bool getAttributeModifierBonus(Int which, Real *value) const;

	const Coord3D *getPosition() const
	{
		return reinterpret_cast<const Coord3D *>(reinterpret_cast<const char *>(this) + 0x38);
	}
};

// The value query at 0x001C9310 loads template+0x448 and optionally scales it
// by Object+0x210 / +0x28; its semantic method name is not established.
// Both direct calls retain their independently decoded retail ILTs.
extern "C" void __identifier("?value@Rva001C9310@@QAEHXZ")() throw(...);
inline Int Object::getBountyValueRva001C9310() const
{
    typedef Int (Object::*Query)() const;
    union { void (*raw)(); Query method; } target;
    target.raw = __identifier("?value@Rva001C9310@@QAEHXZ");
    return (this->*target.method)();
}
#pragma comment(linker, "/alternatename:?getAttributeModifierBonus@Object@@QBE_NHPAM@Z=?j_0000bece@@YAXXZ")

class ScoreKeeper
{
public:
	void addMoneyEarned(Int amount);
};

// Retail 0x000E8B20, the counter at +0x348 the ledger names by address.
class Gen_000E8AF0
{
public:
	void bfmeAddCount(Int amount);
};

class Rva00027D6DMoney
{
public:
	void unidentified_00027d6d(UnsignedInt amount, Bool playSound);
};

class Player
{
public:
	void doBountyForKill(const Object *killer, const Object *victim);

	Rva00027D6DMoney *getMoney()
	{
		return reinterpret_cast<Rva00027D6DMoney *>(reinterpret_cast<char *>(this) + 0x48);
	}

	ScoreKeeper *getScoreKeeper()
	{
		return reinterpret_cast<ScoreKeeper *>(reinterpret_cast<char *>(this) + 0x348);
	}

private:
	unsigned char m_unreconstructed_00[0x260];
	Real m_cashBountyPercent;
};

extern "C" void __identifier("?isInMultiplayerOrSkirmishGame@GameLogicPortraitShim@@QAE_NXZ")() throw(...);
class GameLogicShim
{
public:
	__forceinline Bool unidentified_0001e0ab()
	{
		union { void (*symbol)(); Bool (GameLogicShim::*member)(); } call;
		call.symbol = &__identifier("?isInMultiplayerOrSkirmishGame@GameLogicPortraitShim@@QAE_NXZ");
		return (this->*call.member)();
	}
};

class GameLogicPortraitShim
{
};

// Retail ILT 0x389F6 reaches PlayerList::unidentified_000df510 at 0xDF510.
class PlayerList
{
public:
	Int unidentified_000df510(Bool includeFields);
};

// Retail ILT 0x9E12 reaches the existing const float accessor at 0x83240.
class Gen_00083240
{
public:
	Real bfmeGet0(Int index) const;
};

class Rva000C97C0PlayerThunk
{
public:
	Int unidentified_00024938(Int bounty);
};

// Binding only: retail ILT 0x24938 reaches the existing 0xC97C0 body.
// Both declarations use int __thiscall(int); keep the opaque caller name.
#pragma comment(linker, "/alternatename:?unidentified_00024938@Rva000C97C0PlayerThunk@@QAEHH@Z=?adjustBountyForLivingWorld@Rva000C97C0Player@@QAEHH@Z")

class InGameUI
{
public:
#define INGAME_UI_SLOT(n) virtual void slot##n() = 0
	INGAME_UI_SLOT(00); INGAME_UI_SLOT(01); INGAME_UI_SLOT(02); INGAME_UI_SLOT(03);
	INGAME_UI_SLOT(04); INGAME_UI_SLOT(05); INGAME_UI_SLOT(06); INGAME_UI_SLOT(07);
	INGAME_UI_SLOT(08); INGAME_UI_SLOT(09); INGAME_UI_SLOT(10); INGAME_UI_SLOT(11);
	INGAME_UI_SLOT(12); INGAME_UI_SLOT(13); INGAME_UI_SLOT(14); INGAME_UI_SLOT(15);
	INGAME_UI_SLOT(16); INGAME_UI_SLOT(17); INGAME_UI_SLOT(18); INGAME_UI_SLOT(19);
	INGAME_UI_SLOT(20); INGAME_UI_SLOT(21); INGAME_UI_SLOT(22); INGAME_UI_SLOT(23);
	INGAME_UI_SLOT(24); INGAME_UI_SLOT(25); INGAME_UI_SLOT(26); INGAME_UI_SLOT(27);
	INGAME_UI_SLOT(28); INGAME_UI_SLOT(29); INGAME_UI_SLOT(30); INGAME_UI_SLOT(31);
	INGAME_UI_SLOT(32); INGAME_UI_SLOT(33); INGAME_UI_SLOT(34); INGAME_UI_SLOT(35);
	INGAME_UI_SLOT(36); INGAME_UI_SLOT(37); INGAME_UI_SLOT(38); INGAME_UI_SLOT(39);
	INGAME_UI_SLOT(40); INGAME_UI_SLOT(41); INGAME_UI_SLOT(42); INGAME_UI_SLOT(43);
	INGAME_UI_SLOT(44); INGAME_UI_SLOT(45); INGAME_UI_SLOT(46); INGAME_UI_SLOT(47);
	INGAME_UI_SLOT(48); INGAME_UI_SLOT(49); INGAME_UI_SLOT(50); INGAME_UI_SLOT(51);
	INGAME_UI_SLOT(52); INGAME_UI_SLOT(53); INGAME_UI_SLOT(54); INGAME_UI_SLOT(55);
	INGAME_UI_SLOT(56); INGAME_UI_SLOT(57); INGAME_UI_SLOT(58); INGAME_UI_SLOT(59);
	INGAME_UI_SLOT(60); INGAME_UI_SLOT(61); INGAME_UI_SLOT(62); INGAME_UI_SLOT(63);
	INGAME_UI_SLOT(64); INGAME_UI_SLOT(65); INGAME_UI_SLOT(66); INGAME_UI_SLOT(67);
	INGAME_UI_SLOT(68); INGAME_UI_SLOT(69); INGAME_UI_SLOT(70); INGAME_UI_SLOT(71);
	INGAME_UI_SLOT(72); INGAME_UI_SLOT(73); INGAME_UI_SLOT(74); INGAME_UI_SLOT(75);
	INGAME_UI_SLOT(76); INGAME_UI_SLOT(77); INGAME_UI_SLOT(78); INGAME_UI_SLOT(79);
	INGAME_UI_SLOT(80); INGAME_UI_SLOT(81); INGAME_UI_SLOT(82); INGAME_UI_SLOT(83);
	INGAME_UI_SLOT(84); INGAME_UI_SLOT(85); INGAME_UI_SLOT(86); INGAME_UI_SLOT(87);
	INGAME_UI_SLOT(88); INGAME_UI_SLOT(89); INGAME_UI_SLOT(90); INGAME_UI_SLOT(91);
	INGAME_UI_SLOT(92); INGAME_UI_SLOT(93);
#undef INGAME_UI_SLOT
	virtual void addFloatingText(const UnicodeString &text, const Coord3D *position,
		UnsignedInt color) = 0;
};

extern const Real g_rva01075350;
extern Real g_bfmeUint32Scale;
extern const Real g_bfmeDirectionWeight1285;
// Retail spells this global `GameLogic *TheGameLogic` (?TheGameLogic@@3PAVGameLogic@@A),
// defined once in GameLogic.cpp. The call below goes through the TU-local view
// type, cast at the use.
class GameLogic;
extern GameLogic *TheGameLogic;
// Retail's global at 0x012ED748 is EA's PlayerList *ThePlayerList, defined in
// game/GameEngine/Source/Common/RTS/PlayerList.cpp; only that TU may define it.
extern PlayerList *ThePlayerList;
extern GlobalData *TheWritableGlobalData;
extern InGameUI *TheInGameUI;

// Object kill accounting at 0x001C9490 calls ILT 0x00003864 -> 0x000D5160
// immediately after Player::addSkillPointsForKill. The GUI:AddCash literal,
// Money deposit and ScoreKeeper increment agree with the Zero Hour method.
// BFME adds attribute and living-world modifiers and displays at the victim.
void Player::doBountyForKill(const Object *killer, const Object *victim)
{
	register const Object *killerObject = killer;
	register const Object *victimObject = victim;
	if (!killerObject || !victimObject)
		return;
	if ((*(reinterpret_cast<const unsigned char *>(victimObject) + 0x90) & 0x4) != 0)
		return;

	Int zero = 0;
	Int victimBounty = victimObject->getBountyValueRva001C9310();
	UnsignedInt bounty = victimBounty;
	Real bountyPercent;
	killerObject->getAttributeModifierBonus(0xf, &bountyPercent);
	if (bountyPercent == g_rva01075350)
		bountyPercent = m_cashBountyPercent;

	Real roundedBounty = (Real)ceil((double)((Real)bounty * bountyPercent));
	bounty = (UnsignedInt)fast_float2long_round(roundedBounty);

	if (((GameLogicShim *)TheGameLogic)->unidentified_0001e0ab())
	{
		const Int playerIndex = ThePlayerList->unidentified_000df510(false);
		const Real factor = ((Gen_00083240 *)((char *)TheWritableGlobalData + 0xee0))->bfmeGet0(playerIndex);
		bounty = (UnsignedInt)(bounty * factor);
	}

	bounty = (UnsignedInt)((Rva000C97C0PlayerThunk *)this)->unidentified_00024938((Int)bounty);
	if (bounty == zero)
		return;

	getMoney()->unidentified_00027d6d(bounty, true);
	reinterpret_cast<Gen_000E8AF0 *>(getScoreKeeper())->bfmeAddCount((Int)bounty);

	// This scope lets the conversion scratch share the later string home.
	{
		Coord3D pos;
		UnicodeString moneyString;
		moneyString.format(TheGameText->fetch("GUI:AddCash"), bounty);
		pos.set(victimObject->getPosition());
		pos.z += 10.0f;
		TheInGameUI->addFloatingText(moneyString, &pos, GameMakeColor(255, 255, 0, 255));
	}
}
