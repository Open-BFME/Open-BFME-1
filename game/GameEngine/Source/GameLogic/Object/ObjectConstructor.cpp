// cl: /DNDEBUG /MD /EHsc /vd1 /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Object::Object, retail 0x001D29A0, 4246 bytes, ret 0x14 (the fifth argument is
// the compiler's virtual base flag). Called through ILT 0x00047F5A from
// GameLogic::friend_createObject at 0x003830C0.
// Layout and callee evidence: identity_evidence/001D29A0-object-constructor-abi.md.
// Zero Hour's Object.cpp gave the outline. Members and interfaces whose meaning
// is not proven keep their offset or address as a name.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Both arms are the same, so the test emits nothing. It only counts as one more
// use of the value while the compiler hands out registers.
#define COUNT_USE(v)                                                                                         \
	{                                                                                                        \
		if (v)                                                                                               \
			_ReadWriteBarrier();                                                                             \
		else                                                                                                 \
			_ReadWriteBarrier();                                                                             \
	}
#include "../../../../Libraries/Source/string/StringBase.h"
template <> inline StringBase<char>::~StringBase() { releaseBuffer(); }
template <> inline bool StringBase<char>::isEmpty() const { return !m_data || !m_data->length; }
template <> inline bool StringBase<char>::isNotEmpty() const { return m_data && m_data->length; }
#include "ascii_string.h"
#include <list>
#include <vector>
#include <bitset>
enum ObjectID { INVALID_ID = 0 };
enum ObjectStatusType { OBJECT_STATUS_NONE = 0 };
class ThingTemplate;
class Team;
class Object;
class ModuleData;
// The enum is part of the template: with it, and only with it, retail's thunk
// table confirms the names of this constructor and of its callers.
template <int N, class E = void> class BitFlags {
public:
	std::bitset<N> m_bits;
};
class Overridable {
public:
	const Overridable *getFinalOverride() const;
	const Overridable *finalOverride() const {
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	void *m_vtable;
	Overridable *m_nextOverride;
};
class Snapshot {
public:
	virtual ~Snapshot() {};
	virtual void snapshot() {};
};
class GeometryInfo : public Snapshot {
public:
	GeometryInfo(const GeometryInfo &);
	~GeometryInfo();
	char m_04[0x58];
};
struct ModuleNugget {
	AsciiString m_name, m_tag;
	const ModuleData *m_data;
	int m_0c, m_10;
};
class ModuleInfo {
public:
	std::vector<ModuleNugget> m_modules;
	int getCount() const { return m_modules.size(); }
	AsciiString getNthName(int) const;
	const ModuleData *getNthData(int i) const {
		return i >= 0 && (unsigned)i < (unsigned)getCount() ? m_modules[i].m_data : 0;
	}
};
class ThingTemplate : public Overridable {
public:
	char m_08[0x20 - 8];
	AsciiString m_name;
	char m_24[0x60 - 0x24];
	GeometryInfo m_geometryInfo;
	char m_bc[12];
	BitFlags<224> m_kindOf;
	char m_e4[0x294 - 0xe4];
	ModuleInfo m_behaviorModuleInfo;
	char m_2a0[0x3a4 - 0x2a0];
	float m_3a4, m_3a8;
	int m_3ac;
	char m_3b0[0x424 - 0x3b0];
	unsigned m_occlusionDelay;
	unsigned getOcclusionDelay() const { return m_occlusionDelay; }
	const AsciiString &getName() const { return m_name; }
	float friend_calcVisionRange() const { return m_3a4; }
	float friend_calcShroudClearingRange() const { return m_3a8; }
	bool canPossiblyHaveAnyWeapon() const;
	bool isKindOf(int n) const { return m_kindOf.m_bits.test(n); }
};
class Thing {
public:
	Thing(const ThingTemplate *);
protected:
	virtual ~Thing();
public:
	const ThingTemplate *m_template;
	char m_08[0x58];
	const ThingTemplate *getTemplate() const {
		if (!m_template)
			return 0;
		return (const ThingTemplate *)m_template->finalOverride();
	}
	bool isKindOf(int n) const { return getTemplate()->isKindOf(n); }
};
// Each base of Object comes as a pair: the class whose own table retail stores first, under the name the
// ledger has for that table, and an Rva class named after the table Object puts in its place.
class __declspec(novtable) Rva00C9EE44Snapshot : public Snapshot {};
class BfmeCtorFirstBase001BDE10 {
public:
	virtual void a0() {};
};
class BfmeCtorVirtualBase001BDE10 {
public:
	virtual void v0() {};
	virtual void v1() {};
	virtual void v2() {};
	virtual void v3() {};
	virtual void v4() {};
};
class BfmeCtor001BDE10 : public BfmeCtorFirstBase001BDE10, public virtual BfmeCtorVirtualBase001BDE10 {
public:
	~BfmeCtor001BDE10() {}
};
class __declspec(novtable) Rva00C9EDB8VirtualBase : public BfmeCtorVirtualBase001BDE10 {};
class __declspec(novtable) Rva00C9EE28Slots {
public:
	virtual void a0() {};
};
class __declspec(novtable) Rva00C9EE28 : public Rva00C9EE28Slots, public virtual Rva00C9EDB8VirtualBase {
public:
	// Same layout as BfmeCtor001BDE10 (0x001BDE10). Its empty destructor stores the two tables that its
	// constructor stores, without setting the virtual base pointer a second time.
	Rva00C9EE28() { ((BfmeCtor001BDE10 *)this)->BfmeCtor001BDE10::~BfmeCtor001BDE10(); }
};
class Rva001BDE50 {
public:
	virtual void b0() {};
};
class __declspec(novtable) Rva00C9EE00 : public Rva001BDE50 {};
class Rva001BDE60 {
public:
	virtual void c0() {};
};
class __declspec(novtable) Rva00C9EDD0 : public Rva001BDE60 {};
class WeaponSet {
public:
	WeaponSet();
	virtual ~WeaponSet();
	char m_04[0x34];
};
struct TriggerInfo {
	void *m_trigger;
	bool m_4, m_5, m_6, m_7;
	TriggerInfo() :
		m_trigger(0),
		m_4(false),
		m_5(false),
		m_6(false),
		m_7(false) {}
};
struct Pair310 {
	unsigned a, b;
};
class BehaviorModule;
class AIUpdateInterface;
class ExperienceTracker;
class SpecialAbilityUpdate;
enum SpecialPowerType { SPECIAL_2B = 43 };
struct Rva001D29A0Pair {
	int a, b;
	Rva001D29A0Pair() :
		a(-1),
		b(-1) {}
};
class Object : public Thing,
			   public Rva00C9EE44Snapshot,
			   public Rva00C9EE28,
			   public Rva00C9EE00,
			   public Rva00C9EDD0 {
public:
	Object(const ThingTemplate *, const BitFlags<86, ObjectStatusType> &, Team *, ObjectID);
protected:
	virtual ~Object();
public:
	virtual void snapshot() {};
	virtual void a0() {};
	virtual void b0() {};
	virtual void c0() {};
	virtual void v0() {};
	BehaviorModule *findModule(int key) const;
	virtual void setTeam(Team *);
	void setID(unsigned);
	void rva001CA2E0();
	SpecialAbilityUpdate *findSpecialAbilityUpdate(SpecialPowerType) const;
	unsigned m_id, m_producerID, m_builderID;
	void *m_drawable;
	AsciiString m_name;
	Object *m_next, *m_prev;
	BitFlags<86, ObjectStatusType> m_status;
	Rva001D29A0Pair m_9c, m_a4;
	GeometryInfo m_geometryInfo;
	GeometryInfo *m_108;
	void *m_10c;
	BitFlags<320> m_110;
	char m_138[0x30];
	int m_168;
	char m_16c[0x18];
	bool m_184, m_185, m_186;
	void *m_group;
	int m_18c, m_190;
	float m_visionRange, m_198, m_19c;
	int m_1a0;
	BitFlags<32> m_disabledMask;
	unsigned m_disabledTillFrame[11];
	BehaviorModule *m_1d4, *m_1d8, *m_1dc, *m_1e0, *m_defectionHelper, *m_1e8, *m_1ec;
	BehaviorModule **m_behaviors;
	bool m_1f4, m_1f5;
	BehaviorModule *m_1f8;
	void *m_contain, *m_body;
	AIUpdateInterface *m_ai;
	BehaviorModule *m_physics;
	void *m_20c;
	ExperienceTracker *m_experienceTracker;
	void *m_214, *m_218, *m_21c;
	float m_220;
	BitFlags<192> m_224;
	Team *m_team;
	AsciiString m_originalTeamName;
	unsigned m_indicatorColor;
	AsciiString m_248;
	unsigned m_24c, m_250, m_254, m_258;
	struct DLINK_TeamMemberList {
		Object *m_prev, *m_next;
		DLINK_TeamMemberList() :
			m_prev(0),
			m_next(0) {}
		~DLINK_TeamMemberList() {}
	} m_dlink_TeamMemberList;
	WeaponSet m_weaponSet;
	unsigned m_29c, m_2a0;
	int m_2a4;
	unsigned m_2a8, m_2ac, m_2b0, m_2b4, m_2b8, m_2bc;
	BitFlags<128> m_2c0;
	unsigned m_soleHealingBenefactorID, m_soleHealingBenefactorExpirationFrame;
	TriggerInfo m_triggerInfo[5];
	unsigned m_enteredOrExitedFrame;
	int m_304, m_308, m_30c;
	std::list<Pair310> m_310;
	int m_layer, m_318;
	unsigned m_31c, m_320, m_324, m_328, m_32c, m_330, m_334, m_338, m_33c;
	bool m_isSelectable, m_341, m_342;
	unsigned char m_scriptStatus, m_privateStatus;
	bool m_345;
	unsigned char m_numTriggerAreasActive;
	bool m_347, m_isReceivingDifficultyBonus;
	unsigned m_34c;
	std::vector<void *> m_350, m_35c;
	bool m_368, m_369, m_36a;
	unsigned m_36c;
	int m_370;
	std::vector<void *> m_374;
	unsigned m_380;
	bool m_384;
	unsigned m_388, m_38c, m_390[2], m_398;
	bool m_39c;
	unsigned m_3a0, m_3a4;
	bool m_3a8;
	int m_3ac;
	std::vector<void *> m_3b0;
};
class GameLogic {
public:
	ObjectID allocateObjectID();
	void removeObjectFromLookupTable(Object *);
	void addObjectToLookupTable(Object *);
	void registerObject(Object *);
	char m_00[0x3c];
	unsigned m_frame;
	unsigned getFrame() { return m_frame; }
};
extern GameLogic *TheGameLogic;
void Object::setID(unsigned id) {
	if (m_id != id) {
		if (m_id)
			TheGameLogic->removeObjectFromLookupTable(this);
		m_id = id;
		if (m_id)
			TheGameLogic->addObjectToLookupTable(this);
	}
}
enum NameKeyType { NAMEKEY_INVALID = 0 };
class ModuleData : public Snapshot {
public:
	NameKeyType m_moduleTagNameKey;
	unsigned m_08;
	void setModuleTagNameKey(NameKeyType k) { m_moduleTagNameKey = k; }
};
class __declspec(novtable) Module {
public:
	virtual void p0(); // the destructor slot
	virtual void p1();
	virtual void p2();
	virtual void p3();
	virtual int getModuleNameKey() const;
	virtual void onObjectCreated();
	const ModuleData *m_data;
};
extern "C" void __identifier("?Rva00119FC0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119EC0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119ed0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F40ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F50ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F60ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F70ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F80ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F90ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119fa0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119fb0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?Rva00119EE0@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119EF0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f00@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f10@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f20@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?Rva001B2AC0Zero@@YAHXZ")() throw(...);
class __declspec(novtable) BehaviorModuleInterface {
public:
	virtual void *getBody()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119EC0ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *unused1()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva001B2AC0Zero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *getContain()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_00119ed0@@QAEHXZ");
		return (this->*call.member)();
	}
	virtual void *p3()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119EE0@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *p4()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119EF0ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *p5()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_00119f00@@QAEHXZ");
		return (this->*call.member)();
	}
	virtual void *p6()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_00119f10@@QAEHXZ");
		return (this->*call.member)();
	}
	virtual void *p7()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_00119f20@@QAEHXZ");
		return (this->*call.member)();
	}
	virtual void *p8()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ");
		return (this->*call.member)();
	}
	virtual void *p9()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_00119f30@@QAEHXZ");
		return (this->*call.member)();
	}
	virtual void *p10()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119F40ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *p11()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119F50ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *p12()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119F60ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *p13()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119F70ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *p14()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119F80ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *p15()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119F90ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
	virtual void *p16()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_00119fa0@@QAEHXZ");
		return (this->*call.member)();
	}
	virtual void *p17()
	{
		union { void (*symbol)(); void * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_00119fb0@@QAEHXZ");
		return (this->*call.member)();
	}
	virtual AIUpdateInterface *getAIUpdateInterface()
	{
		union { void (*symbol)(); AIUpdateInterface * (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119FC0ReturnZero@@YAHXZ");
		return (this->*call.member)();
	}
};
class __declspec(novtable) ObjectModule : public Module {
public:
	Object *m_object;
	Object *getObject() { return m_object; }
	const Object *getObject() const { return m_object; }
};
class __declspec(novtable) BehaviorModule : public ObjectModule, public BehaviorModuleInterface {};
enum UpdateSleepTime { UPDATE_SLEEP_FOREVER = 0x3fffffff, UPDATE_SLEEP_NONE = 1 };
class __declspec(novtable) UpdateModuleInterface {
public:
	virtual UpdateSleepTime update();
};

class __declspec(novtable) UpdateModule : public BehaviorModule, public UpdateModuleInterface {
public:
	unsigned m_nextCallFrameAndPhase;
	int m_indexInLogic, m_pad;

protected:
	void setWakeFrame(Object *, UpdateSleepTime);
};
class UpdateModuleWaker : public UpdateModule {
public:
	void wake(Object *obj, UpdateSleepTime when) { setWakeFrame(obj, when); }
};
// The helpers are the same objects, but the ledger names their tables after three different base lists, so
// ObjectHelper is only the first 12 bytes here and the two interfaces are bases of each helper.
class __declspec(novtable) ObjectHelper {
public:
	ObjectHelper(Thing *, const ModuleData *);
protected:
	virtual ~ObjectHelper();
public:
	Object *getObject() { return m_object; }
	const ModuleData *m_data;
	Object *m_object;
};
class __declspec(novtable) ModuleInterface {
public:
	ModuleInterface(Thing *t, const ModuleData *d) { ((ObjectHelper *)(void *)this)->ObjectHelper::ObjectHelper(t, d); }
	virtual ~ModuleInterface();
	const ModuleData *m_data;
	Object *m_object;
};
class __declspec(novtable) Rva0002514EMultiBase : public ModuleInterface, public BehaviorModuleInterface, public UpdateModuleInterface {
public:
	Rva0002514EMultiBase(Thing *t, const ModuleData *d) : ModuleInterface(t, d) {}
	virtual ~Rva0002514EMultiBase();
};
class __declspec(novtable) DefectionHelperBase : public UpdateModule {
public:
	DefectionHelperBase(Thing *t, const ModuleData *d) { ((ObjectHelper *)this)->ObjectHelper::ObjectHelper(t, d); }
};
struct SMCPair {
	unsigned a, b;
};
class ObjectSMCHelper : public Rva0002514EMultiBase {
public:
	__forceinline ObjectSMCHelper(Thing *t, const ModuleData *d) :
		Rva0002514EMultiBase(t, d) {}
protected:
	virtual ~ObjectSMCHelper();
public:
	virtual UpdateSleepTime update();
	unsigned m_nextCallFrameAndPhase;
	int m_indexInLogic, m_pad;
	std::list<SMCPair> m_smcList;
};
class ObjectRecoveryHelper : public ObjectHelper, public BehaviorModuleInterface, public UpdateModuleInterface {
public:
	__forceinline ObjectRecoveryHelper(Thing *t, const ModuleData *d) :
		ObjectHelper(t, d) {
		((UpdateModuleWaker *)(void *)this)->wake(getObject(), UPDATE_SLEEP_FOREVER);
	}
protected:
	virtual ~ObjectRecoveryHelper();
public:
	virtual UpdateSleepTime update();
	unsigned m_nextCallFrameAndPhase;
	int m_indexInLogic, m_pad;
};
extern "C" void __identifier("?apply@Gen00256E20@@QAEIXZ")() throw(...);
class ObjectRepulsorHelper : public ObjectHelper, public BehaviorModuleInterface, public UpdateModuleInterface {
public:
	ObjectRepulsorHelper(Thing *t, const ModuleData *d) :
		ObjectHelper(t, d) {}
protected:
	virtual ~ObjectRepulsorHelper();
public:
	virtual UpdateSleepTime update()
	{
		struct __single_inheritance Body {};
		union { void (*symbol)(); UpdateSleepTime (Body::*member)(); } call;
		call.symbol = &__identifier("?apply@Gen00256E20@@QAEIXZ");
		return (reinterpret_cast<Body *>(static_cast<UpdateModuleInterface *>(this))->*call.member)();
	}
	unsigned m_nextCallFrameAndPhase;
	int m_indexInLogic, m_pad;
};
class ObjectDefectionHelper : public DefectionHelperBase {
public:
	__forceinline ObjectDefectionHelper(Thing *t, const ModuleData *d) :
		DefectionHelperBase(t, d) {
		m_24 = 0;
		m_28 = 0;
		m_20 = 0;
		m_2c = false;
	}
protected:
	virtual ~ObjectDefectionHelper();
public:
	virtual UpdateSleepTime update();
	unsigned m_20, m_24;
	float m_28;
	bool m_2c;
};
class ObjectGuardingHelper : public UpdateModule {
public:
	ObjectGuardingHelper(Thing *, const ModuleData *);
	unsigned m_20;
	std::list<void *> m_24;
};
// The matched constructor files this object under another class name.
class BfmeOwnerZY : public UpdateModule {
public:
	BfmeOwnerZY(void *, void *);
	unsigned m_20;
	std::list<void *> m_24;
};
class ObjectWeaponStatusHelper : public ObjectHelper, public BehaviorModuleInterface, public UpdateModuleInterface {
public:
	__forceinline ObjectWeaponStatusHelper(Thing *t, const ModuleData *d) :
		ObjectHelper(t, d) {
		((UpdateModuleWaker *)(void *)this)->wake(getObject(), UPDATE_SLEEP_NONE);
	}
protected:
	virtual ~ObjectWeaponStatusHelper();
public:
	virtual UpdateSleepTime update();
	unsigned m_nextCallFrameAndPhase;
	int m_indexInLogic, m_pad;
};
class FiringTracker : public UpdateModule {
public:
	FiringTracker(Thing *, const ModuleData *);
	char m_20[0x3c];
};
// The ledger names these tables after the matched constructors.
class Rva001BDC80 : public ModuleData {};
class __declspec(novtable) ObjectSMCHelperModuleData : public Rva001BDC80 {};
class Rva001BDC40 : public ModuleData {};
class __declspec(novtable) ObjectRecoveryHelperModuleData : public Rva001BDC40 {};
class Rva001BDC60 : public ModuleData {};
class __declspec(novtable) ObjectRepulsorHelperModuleData : public Rva001BDC60 {};
class Rva001BDC00 : public ModuleData {};
class __declspec(novtable) ObjectDefectionHelperModuleData : public Rva001BDC00 {};
class Rva001BDC20 : public ModuleData {};
class __declspec(novtable) ObjectGuardingHelperModuleData : public Rva001BDC20 {};
class Rva001BDCA0 : public ModuleData {};
class __declspec(novtable) ObjectWeaponStatusHelperModuleData : public Rva001BDCA0 {};
class Rva001C0CF0 : public ModuleData {};
class __declspec(novtable) FiringTrackerModuleData : public Rva001C0CF0 {};
class NameKeyGenerator {
public:
	NameKeyType nameToKey(const char *);
};
extern NameKeyGenerator *TheNameKeyGenerator;
enum AttitudeType { ATTITUDE_UNUSED };
class TeamPrototype {
public:
	char m_00[0x1d4];
	int m_initialTeamAttitude;
	AttitudeType getInitialTeamAttitude() const { return (AttitudeType)m_initialTeamAttitude; }
	AsciiString getAttackPriorityName() const;
};
class Team {
public:
	void *m_00;
	TeamPrototype *m_prototype;
	const TeamPrototype *getPrototype() { return m_prototype; }
};
class Player {
public:
	char m_00[0x230];
	Team *m_defaultTeam;
	Team *getDefaultTeam() const { return m_defaultTeam; }
};
class PlayerList {
public:
	char m_00[0x14];
	Player *m_neutralPlayer;
	Player *getNeutral() { return m_neutralPlayer; }
};
extern PlayerList *ThePlayerList;
class AIData {
public:
	char m_00[0x64];
	bool m_enableRepulsors;
};
class AI {
public:
	char m_00[0x14];
	AIData *m_data;
	const AIData *getAiData() const { return m_data; }
};
extern AI *TheAI;
enum ModuleType { MODULETYPE_BEHAVIOR = 0 };
class ModuleFactory {
public:
	Module *newModule(Thing *, const AsciiString &, const ModuleData *, ModuleType);
};
extern ModuleFactory *TheModuleFactory;
class AttackPriorityInfo {
public:
	AsciiString getName() const;
};
class AIUpdateInterface {
public:
	void setAttitude(AttitudeType);
	char m_00[0x70];
	const AttackPriorityInfo *m_attackInfo;
};
class ScriptEngine {
public:
	const AttackPriorityInfo *getAttackInfo(const AsciiString &);
};
extern ScriptEngine *TheScriptEngine;
class ExperienceTracker {
public:
	ExperienceTracker(Object *);
	char m_00[0x30];
};
class SpecialAbilityUpdate {
public:
	char m_00[0xe4];
	bool m_e4;
};
class Radar {
public:
	void addObject(Object *);
};
extern Radar *TheRadar;
// 0x00594FD0 through ILT 0x0003C0AB, under the name the ledger already has. It adds the object to a list
// here, so the name is probably wrong.
class BfmeHostBU;
class BfmeSubBU {
  public:
	void bfmeUnlinkBU(BfmeHostBU *);
};
class AptPalantir {
public:
	char m_00[0x2b8];
	BfmeSubBU m_2b8;
};
extern AptPalantir *TheAptPalantir;
inline BehaviorModule *Object::findModule(int key) const {
	BehaviorModule *m = 0;
	for (BehaviorModule **b = m_behaviors; *b; ++b)
		if ((*b)->getModuleNameKey() == key) {
			m = *b;
			break;
		}
	return m;
}
Object::Object(const ThingTemplate *tt, const BitFlags<86, ObjectStatusType> &status, Team *team, ObjectID id) :
	Thing(tt),
	m_id(0),
	m_producerID(0),
	m_builderID(0),
	m_drawable(0),
	m_next(0),
	m_prev(0),
	m_status(status),
	m_geometryInfo(tt->m_geometryInfo),
	m_108((GeometryInfo *)((char *)this + 0xac)),
	m_10c((void *)tt->m_bc),
	m_168(0),
	m_184(false),
	m_185(false),
	m_186(false),
	m_group(0),
	m_18c(0),
	m_19c(0),
	m_1d4(0),
	m_1d8(0),
	m_1dc(0),
	m_1e0(0),
	m_defectionHelper(0),
	m_1e8(0),
	m_1ec(0),
	m_behaviors(0),
	m_1f4(false),
	m_1f5(false),
	m_contain(0),
	m_body(0),
	m_ai(0),
	m_physics(0),
	m_20c(0),
	m_experienceTracker(0),
	m_214(0),
	m_218(0),
	m_21c(0),
	m_220(-1.0f),
	m_team(0),
	m_indicatorColor(0),
	m_24c(0),
	m_250(0),
	m_254(0),
	m_258(0),
	m_29c(0),
	m_2a0(0),
	m_2a8(0),
	m_2ac(0),
	m_2b0(0),
	m_2b4(0),
	m_2b8(0),
	m_2bc(0),
	m_soleHealingBenefactorID(0),
	m_soleHealingBenefactorExpirationFrame(0),
	m_enteredOrExitedFrame(0),
	m_304(0),
	m_308(0),
	m_30c(0),
	m_layer(1),
	m_318(1),
	m_31c(0),
	m_320(0),
	m_324(0),
	m_328(0),
	m_32c(0),
	m_334(0),
	m_338(0),
	m_33c(0),
	m_341(false),
	m_342(false),
	m_scriptStatus(0),
	m_privateStatus(0),
	m_345(false),
	m_numTriggerAreasActive(0),
	m_347(false),
	m_isReceivingDifficultyBonus(false),
	m_34c(0),
	m_368(false),
	m_369(false),
	m_36a(false),
	m_36c(0),
	m_370(-1),
	m_380(0),
	m_384(false),
	m_388(0),
	m_38c(0),
	m_398(0),
	m_39c(false),
	m_3a0(0),
	m_3a4(0),
	m_3a8(false),
	m_3ac(-1) {
	for (int i = 0; i < 11; ++i)
		m_disabledTillFrame[i] = 0;
	m_2a4 = -1;
	((std::bitset<64> *)m_390)->reset();
	if (!TheGameLogic || !tt)
		return;
	tt = (const ThingTemplate *)tt->finalOverride();
	const float vision = tt->friend_calcVisionRange();
	m_visionRange = vision;
	m_198 = tt->friend_calcShroudClearingRange();
	if (m_198 == -1.0f)
		m_198 = vision;
	m_1a0 = tt->m_3ac;
	COUNT_USE(tt)
	COUNT_USE(tt)
	AsciiString modName;
	if (id == 0)
		setID(TheGameLogic->allocateObjectID());
	else
		setID(id);
	int totalModules = tt->m_behaviorModuleInfo.getCount() + 7;
	m_behaviors = new BehaviorModule *[totalModules + 1];
	for (int i = 0; i <= totalModules; ++i)
		m_behaviors[i] = 0;
	BehaviorModule **curB = m_behaviors;
	const ModuleInfo &mi = tt->m_behaviorModuleInfo;
	setTeam(team ? team : ThePlayerList->getNeutral()->getDefaultTeam());
	static const NameKeyType smcKey = TheNameKeyGenerator->nameToKey("ModuleTag_SMCHelper");
	static ObjectSMCHelperModuleData smcData;
	smcData.m_moduleTagNameKey = smcKey;
	m_1dc = (BehaviorModule *)(void *)new ObjectSMCHelper(this, &smcData);
	*curB++ = m_1dc;
	static const NameKeyType recoveryKey = TheNameKeyGenerator->nameToKey("ModuleTag_RecoveryHelper");
	static ObjectRecoveryHelperModuleData recoveryData;
	recoveryData.m_moduleTagNameKey = recoveryKey;
	m_1d8 = (BehaviorModule *)(void *)new ObjectRecoveryHelper(this, &recoveryData);
	*curB++ = m_1d8;
	if (TheAI && TheAI->getAiData()->m_enableRepulsors && getTemplate()->isKindOf(45)) {
		static const NameKeyType repulsorKey = TheNameKeyGenerator->nameToKey("ModuleTag_RepulsorHelper");
		static ObjectRepulsorHelperModuleData repulsorData;
		repulsorData.setModuleTagNameKey(repulsorKey);
		m_1d4 = (BehaviorModule *)(void *)new ObjectRepulsorHelper(this, &repulsorData);
		*curB++ = m_1d4;
	}
	if (!tt->isKindOf(6) && !tt->isKindOf(96) && !tt->isKindOf(135)) {
		static const NameKeyType defectionKey = TheNameKeyGenerator->nameToKey("ModuleTag_DefectionHelper");
		static ObjectDefectionHelperModuleData defectionData;
		defectionData.setModuleTagNameKey(defectionKey);
		m_defectionHelper = new ObjectDefectionHelper(this, &defectionData);
		*curB++ = m_defectionHelper;
	}
	static const NameKeyType guardingKey = TheNameKeyGenerator->nameToKey("ModuleTag_GuardingHelper");
	static ObjectGuardingHelperModuleData guardingData;
	guardingData.setModuleTagNameKey(guardingKey);
	m_1e8 = (ObjectGuardingHelper *)(void *)new BfmeOwnerZY((Thing *)this, (ModuleData *)&guardingData);
	*curB++ = m_1e8;
	if (tt->canPossiblyHaveAnyWeapon()) {
		static const NameKeyType wsKey = TheNameKeyGenerator->nameToKey("ModuleTag_WeaponStatusHelper");
		static ObjectWeaponStatusHelperModuleData wsData;
		wsData.setModuleTagNameKey(wsKey);
		m_1e0 = (BehaviorModule *)(void *)new ObjectWeaponStatusHelper(this, &wsData);
		*curB++ = m_1e0;
		static const NameKeyType firingKey = TheNameKeyGenerator->nameToKey("ModuleTag_FiringTrackerHelper");
		static FiringTrackerModuleData firingData;
		firingData.setModuleTagNameKey(firingKey);
		m_1ec = new FiringTracker(this, &firingData);
		*curB++ = m_1ec;
	}
	for (int modIdx = 0; modIdx < mi.getCount(); ++modIdx) {
		modName = mi.getNthName(modIdx);
		if (modName.isEmpty())
			continue;
		BehaviorModule *newMod = (BehaviorModule *)TheModuleFactory->newModule(
			this, modName, mi.getNthData(modIdx), MODULETYPE_BEHAVIOR);
		*curB++ = newMod;
		void *body = newMod->getBody();
		if (body)
			m_body = body;
		void *contain = newMod->getContain();
		if (contain)
			m_contain = contain;
		AIUpdateInterface *ai = newMod->getAIUpdateInterface();
		if (ai)
			m_ai = ai;
		static NameKeyType physicsKey = TheNameKeyGenerator->nameToKey("PhysicsBehavior");
		if (newMod->getModuleNameKey() == physicsKey)
			m_physics = newMod;
	}
	// The -1 in this test keeps the constant alive up to here, which puts it in ebp
	// and the geometry pointer in edi.
	COUNT_USE((int)this == -1)
	*curB = 0;
	static NameKeyType squishKey = TheNameKeyGenerator->nameToKey("SquishCollide");
	if (findModule(squishKey))
		m_1f4 = true;
	static NameKeyType emotionKey = TheNameKeyGenerator->nameToKey("EmotionTrackerUpdate");
	m_1f8 = findModule(emotionKey);
	SpecialAbilityUpdate *ability = findSpecialAbilityUpdate(SPECIAL_2B);
	if (ability && ability->m_e4)
		m_1f5 = true;
	AIUpdateInterface *ai = m_ai;
	if (ai) {
		ai->setAttitude(m_team->getPrototype()->getInitialTeamAttitude());
		if (m_team && m_team->getPrototype() &&
			m_team->getPrototype()->getAttackPriorityName().isNotEmpty()) {
			AsciiString name = m_team->getPrototype()->getAttackPriorityName();
			const AttackPriorityInfo *info = TheScriptEngine->getAttackInfo(name);
			if (info && info->getName().isNotEmpty())
				ai->m_attackInfo = info;
		}
	}
	m_experienceTracker = new ExperienceTracker(this);
	m_248 = tt->getName();
	for (BehaviorModule **b = m_behaviors; *b; ++b)
		(*b)->onObjectCreated();
	m_isSelectable = tt->isKindOf(1);
	m_341 = true;
	TheRadar->addObject(this);
	TheGameLogic->registerObject(this);
	if (TheAptPalantir)
		TheAptPalantir->m_2b8.bfmeUnlinkBU((BfmeHostBU *)this);
	m_330 = TheGameLogic->getFrame() + tt->getOcclusionDelay();
	rva001CA2E0();
}
