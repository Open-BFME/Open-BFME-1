// ?AddHordeMember@SlaughterHordeContain@@UAEXPAVObject@@@Z
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Retail 0x0024ED40, 1066 bytes: SlaughterHordeContain vtable slot 30. Pays the
// slaughter bounty for a member, shows the cash text, grants experience,
// hands the member's team and upgrades to the container, then destroys it.
// Adapted from Open-BFME-2 SlaughterHordeContainAddHordeMember.cpp.
#include <math.h>
#include "ascii_string.h"

class UnicodeString : public StringBase<unsigned short>
{
public:
	UnicodeString() {}
	~UnicodeString() {}
	UnicodeString(const UnicodeString &that);
	void __cdecl format(UnicodeString format, ...);
};
#include "../../../../../../Libraries/Source/math/MathCoord3D.h"

#pragma pointers_to_members(full_generality, single_inheritance)
enum CommandSourceType { CMD_FROM_PLAYER = 0, CMD_FROM_SCRIPT, CMD_FROM_AI };
enum DamageType { DAMAGE_TYPE_8 = 8 };
enum DeathType { DEATH_NORMAL = 0 };

template<int N> class SlotGap : public SlotGap<N - 1> { public: virtual void gap(char (*)[N]); };
template<> class SlotGap<1> { public: virtual void gap(char (*)[1]); };

void j_00020824(); void j_0001cd91(); void j_0001e0ab(); void j_000389f6();
void j_0002abf8(); void j_00024938(); void j_0003a45e(); void j_00047681();
void j_00025eeb(); void j_00010096(); void j_00008337(); void j_0002ead2();
void j_00031f8e(); void j_00016b67(); void j_0001aa7d(); void j_00014506();
void j_0001d0de(); void j_00024d70(); void j_0001f253(); void j_00001f41(); void j_000084b8();

#define THUNK(CLASS, RET, ARGS, TARGET) \
	typedef RET (CLASS::*Call) ARGS; \
	union { void (*raw)(); Call member; } call; \
	call.raw = TARGET;

class Object;
class Money
{
public:
	void deposit(unsigned int amount, bool playSound);
};
class ScoreKeeper
{
public:
	__forceinline void addMoneyEarned(int amount) { THUNK(ScoreKeeper, void, (int), j_0003a45e) (this->*call.member)(amount); }
};
class Player
{
public:
	Money *getMoney() { return &m_money; }
	ScoreKeeper *getScoreKeeper() { return &m_scoreKeeper; }
	__forceinline int adjustBountyForLivingWorld(int bounty) { THUNK(Player, int, (int), j_00024938) return (this->*call.member)(bounty); }
	char m_pad00[0x48];
	Money m_money;
	char m_pad49[0x1c4 - 0x49];
	unsigned int m_color;
	char m_pad1c8[0x348 - 0x1c8];
	ScoreKeeper m_scoreKeeper;
};
class PlayerList
{
public:
	__forceinline int countPlayers(bool includeObservers) { THUNK(PlayerList, int, (bool), j_000389f6) return (this->*call.member)(includeObservers); }
};
// Per-player-count money scale at GlobalData +0xEE0.
class Rva00083240Thunk
{
public:
	float unidentified_00009e12(int players) const;
};
class GlobalData
{
public:
	char m_pad000[0xee0];
	Rva00083240Thunk m_multiPlayMults;
};
// This unit's GameLogic view emits an inline destroyObject that differs from
// retail's 0x0038B0C0; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define destroyObject destroyObject_LocalView
class GameLogic
{
public:
	__forceinline bool isInMultiplayerOrSkirmishGame() { THUNK(GameLogic, bool, (), j_0001e0ab) return (this->*call.member)(); }
	__forceinline Object *findObjectByID(int id) { THUNK(GameLogic, Object *, (int), j_0001f253) return (this->*call.member)(id); }
	__forceinline void destroyObject(Object *object) { THUNK(GameLogic, void, (Object *), j_0001d0de) (this->*call.member)(object); }
};
class GameTextInterface : public SlotGap<10>
{
public:
	virtual UnicodeString fetch(const char *label, bool *exists = 0);
};
class InGameUI : public SlotGap<94>
{
public:
	virtual void addFloatingText(const UnicodeString &text, const Coord3D *position, unsigned int color);
};
static __forceinline float multiPlayMoneyMult(GlobalData *data, int players)
{
	return data->m_multiPlayMults.unidentified_00009e12(players);
}
extern GlobalData *TheWritableGlobalData;
extern PlayerList *ThePlayerList;
extern GameLogic *TheGameLogic;
extern GameTextInterface *TheGameText;
extern InGameUI *TheInGameUI;

static __forceinline float randomReal(float lo, float hi, char *file, int line)
{
	typedef float (*Call)(float, float, char *, int);
	return ((Call)j_00047681)(lo, hi, file, line);
}
#define GameClientRandomValueReal(lo, hi, line) randomReal(lo, hi, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\HordeContain\\SlaughterHordeContain.cpp", line)

// Same for the tracker query: its retail body is in ExperienceTrackerBFMEXfer.cpp.
#define isAcceptingExperiencePoints isAcceptingExperiencePoints_LocalView
class ExperienceTracker
{
public:
	__forceinline bool isAcceptingExperiencePoints() const { THUNK(ExperienceTracker, bool, () const, j_00025eeb) return (this->*call.member)(); }
	__forceinline void addExperiencePoints(float points, bool a, bool b, bool c, bool d) { THUNK(ExperienceTracker, void, (float, bool, bool, bool, bool), j_00010096) (this->*call.member)(points, a, b, c, d); }
};
class SlaughterDrawableView
{
public:
	__forceinline void setDrawableHidden(bool hidden) { THUNK(SlaughterDrawableView, void, (bool), j_00008337) (this->*call.member)(hidden); }
};
class AICommandInterface
{
public:
	__forceinline void aiIdle(CommandSourceType source) { THUNK(AICommandInterface, void, (CommandSourceType), j_00024d70) (this->*call.member)(source); }
};
class AIUpdateInterface
{
public:
	AICommandInterface *commands() { return (AICommandInterface *)((char *)this + 0x20); }
};
class ThingTemplate { public: char m_pad00[0x20]; AsciiString m_name; const AsciiString &getName() const { return m_name; } };
class UpgradeMask
{
public:
	__forceinline bool testForAll(const UpgradeMask &that) const { THUNK(UpgradeMask, bool, (const UpgradeMask &) const, j_00031f8e) return (this->*call.member)(that); }
	int m_words[3];
};
class Team;
class Object : public SlotGap<10>
{
public:
	virtual SlaughterDrawableView *getDrawable();
	__forceinline const ThingTemplate *getTemplate() const { THUNK(Object, const ThingTemplate *, () const, j_000084b8) return (this->*call.member)(); }
	__forceinline Player *getControllingPlayer() const { THUNK(Object, Player *, () const, j_00020824) return (this->*call.member)(); }
	__forceinline int getBountyValue() const { THUNK(Object, int, () const, j_0001cd91) return (this->*call.member)(); }
	__forceinline bool getAttributeModifierMultiplier(int type, float *multiplier) const { THUNK(Object, bool, (int, float *) const, j_0002abf8) return (this->*call.member)(type, multiplier); }
	__forceinline void resetAllUpgrades() { THUNK(Object, void, (), j_0002ead2) (this->*call.member)(); }
	void updateUpgradeModules();
	__forceinline void mergeUpgrades(const UpgradeMask &mask) { THUNK(Object, void, (const UpgradeMask &), j_00016b67) (this->*call.member)(mask); }
	__forceinline void kill(DamageType damage, DeathType death) { THUNK(Object, void, (DamageType, DeathType), j_00014506) (this->*call.member)(damage, death); }
	__forceinline void setBuilder(const Object *builder) { THUNK(Object, void, (const Object *), j_00001f41) (this->*call.member)(builder); }
	const Coord3D *getPosition() const { return &m_position; }
	int getID() const { return m_id; }
	int getBuilderID() const { return m_builderID; }
	bool testStatus(int bit) const { return (m_status[bit >> 5] & (1 << (bit & 31))) != 0; }
	AIUpdateInterface *getAI() const { return m_ai; }
	ExperienceTracker *getExperienceTracker() const { return m_experienceTracker; }
	Object *getContainedBy() const { return m_containedBy; }
	const UpgradeMask &getUpgrades() const { return m_upgrades; }
	Team *getTeam() const { return m_team; }
	bool hasUpgrades(const UpgradeMask &m) const { return m_upgrades.testForAll(m); }

	char m_pad04[0x38 - 4];
	Coord3D m_position;
	char m_pad44[0x74 - 0x44];
	int m_id;
	char m_pad78[4];
	int m_builderID;
	char m_pad80[0x90 - 0x80];
	unsigned int m_status[2];
	char m_pad98[0x204 - 0x98];
	AIUpdateInterface *m_ai;
	char m_pad208[0x210 - 0x208];
	ExperienceTracker *m_experienceTracker;
	Object *m_containedBy;
	char m_pad218[0x224 - 0x218];
	UpgradeMask m_upgrades;
	char m_pad230[0x23c - 0x230];
	Team *m_team;
};
class HordeInterfaceLow : public SlotGap<56> { public: virtual bool isSlaughterHorde(); };
class HordeInterfaceGap : public HordeInterfaceLow
{
public:
#define S(N) virtual void high##N();
	S(57) S(58) S(59) S(60) S(61) S(62) S(63) S(64) S(65) S(66) S(67) S(68) S(69) S(70)
	S(71) S(72) S(73) S(74) S(75) S(76) S(77) S(78) S(79) S(80) S(81) S(82) S(83)
#undef S
	virtual unsigned int getMemberCount(int);
};
class Rva0002F8DD { public: void forward(void *argument); };
struct SlaughterHordeContainModuleData
{
	char m_pad000[0x1a8];
	float m_bountyMultiplier;
};
class SlaughterHordeContain : public SlotGap<27>
{
public:
	virtual HordeInterfaceGap *getHordeInterface(Object *object);
	virtual void slot28();
	virtual void slot29();
	virtual void AddHordeMember(Object *member);
	void recordSlaughterCounts(Object *member) { ((Rva0002F8DD *)this)->forward(member); }
	__forceinline void admit(Object *member) { THUNK(SlaughterHordeContain, void, (Object *), j_0001aa7d) (this->*call.member)(member); }
	Object *getObject() const { return m_object; }

	const SlaughterHordeContainModuleData *m_moduleData;
	Object *m_object;
	char pad00c[0xd4 - 0xc];
	Team *m_originalTeam;
	char pad0D8[0x9bc - 0xd8];
	unsigned int m_memberCount;
	AsciiString m_memberTemplateName;
};

__forceinline long fast_float2long_round(float f)
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}
__forceinline float fast_float_ceil(float f) { return (float)ceil((double)f); }
#define REAL_TO_INT_CEIL(x) (fast_float2long_round(ceil(x)))
#define REAL_TO_INT_CEIL_FAST(x) (fast_float2long_round(fast_float_ceil(x)))

void SlaughterHordeContain::AddHordeMember(Object *member)
{
	if (!member)
		return;
	Player *player = member->getControllingPlayer();
	if (!player)
		return;
	const SlaughterHordeContainModuleData *data = m_moduleData;
	Object *me = getObject();
	int value = member->getBountyValue();
	if (value > 0 && data->m_bountyMultiplier > 0)
	{
		float money = (float)REAL_TO_INT_CEIL_FAST(value * data->m_bountyMultiplier);
		Money *wallet = player->getMoney();
		if (wallet)
		{
			if (TheGameLogic->isInMultiplayerOrSkirmishGame())
				money *= multiPlayMoneyMult(TheWritableGlobalData, ThePlayerList->countPlayers(false));
			float multiplier = 1.0f;
			if (me->getAttributeModifierMultiplier(12, &multiplier))
				money *= multiplier;
			money = (float)player->adjustBountyForLivingWorld(REAL_TO_INT_CEIL(money));
			int amount = (int)money;
			player->getMoney()->deposit(amount, true);
			player->getScoreKeeper()->addMoneyEarned(amount);
		}
		UnicodeString moneyString;
		moneyString.format(TheGameText->fetch("GUI:AddCash"), REAL_TO_INT_CEIL_FAST(money));
		Coord3D pos;
		pos.x = member->m_position.x;
		pos.y = member->m_position.y;
		pos.z = member->m_position.z;
		pos.x += GameClientRandomValueReal(-10.0f, 10.0f, 244);
		pos.y += GameClientRandomValueReal(-10.0f, 10.0f, 245);
		pos.z += GameClientRandomValueReal(10.0f, 20.0f, 246);
		unsigned int color = me->getControllingPlayer()->m_color | 0xe6000000;
		TheInGameUI->addFloatingText(moneyString, &pos, color);
		ExperienceTracker *tracker = me->getExperienceTracker();
		if (tracker && tracker->isAcceptingExperiencePoints())
			tracker->addExperiencePoints((float)REAL_TO_INT_CEIL(money), true, true, true, false);
	}
	SlaughterDrawableView *draw = member->getDrawable();
	if (draw)
		draw->setDrawableHidden(true);
	bool transfer = data->m_bountyMultiplier == 0;
	if (transfer)
	{
		recordSlaughterCounts(member);
		Team *team = member->getTeam();
		bool changed = false;
		if (m_originalTeam != team)
		{
			me->resetAllUpgrades();
			changed = true;
			m_originalTeam = member->getTeam();
		}
		if (!me->getUpgrades().testForAll(member->getUpgrades()))
		{
			me->mergeUpgrades(member->getUpgrades());
			changed = true;
		}
		if (changed)
			me->updateUpgradeModules();
	}
	if (member->m_status[1] & 0x20)
	{
		admit(member);
	}
	else
	{
		member->kill(DAMAGE_TYPE_8, DEATH_NORMAL);
		TheGameLogic->destroyObject(member);
	}
	if (transfer)
	{
		if (me->getAI())
			me->getAI()->commands()->aiIdle(CMD_FROM_AI);
		int id = me->getBuilderID();
		if (id && id != me->getID())
		{
			Object *builder = TheGameLogic->findObjectByID(id);
			if (builder)
			{
				builder->kill(DAMAGE_TYPE_8, DEATH_NORMAL);
				me->setBuilder(0);
			}
		}
	}
	HordeInterfaceGap *horde = getHordeInterface(member);
	if (horde && horde->isSlaughterHorde() == true)
	{
		if (transfer)
		{
			m_memberCount = horde->getMemberCount(0);
			m_memberTemplateName = member->getTemplate()->m_name;
		}
		Object *parent = member->getContainedBy();
		if (parent)
			TheGameLogic->destroyObject(parent);
	}
}
