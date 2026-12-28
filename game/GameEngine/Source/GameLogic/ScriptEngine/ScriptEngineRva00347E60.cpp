// ??0ScriptEngine@@QAE@XZ
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include <vector>
#include <list>
#include <map>
#include <utility>

// ScriptEngine constructor at retail RVA 0x00347E60.
//
// GameEngine::init calls this constructor through an ILT. The body installs
// the ScriptEngine vtable at 0x010E7A30 and the Snapshot vtable at 0x010E7A18.
//
// Retail stores and the unwind map prove the array counts and offsets below.
// Address-based member names retain fields that the evidence does not name.

#include "ascii_string.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva003433F0@ScriptEngine@@IAEXABVAsciiString@@0PAVTeam@@@Z")() throw(...);
extern "C" void __identifier("?Rva003490C0@ScriptEngine@@QAEXABVAsciiString@@PAVScriptAction@@PAVTeam@@@Z")() throw(...);
extern "C" void __identifier("?adjustToppleDirection@ScriptEngine@@UAEXPAVObject@@PAUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?bfmeAppend@Gen_0034E210@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeCallZC@BfmeOwnZC@@QAEXABVBfmeRoomZC@@PAX@Z")() throw(...);
extern "C" void __identifier("?bfmeDropEM@BfmeThingEM@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeForget@Gen_00339940@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1047D@BfmeD1047@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1047E@BfmeD1047@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGuardedCM@BfmeOwnCM@@QAEDPAX000@Z")() throw(...);
extern "C" void __identifier("?bfmeMakeCJ@BfmeOwnCJ@@QAEPAXPAX00@Z")() throw(...);
extern "C" void __identifier("?didUnitExist@ScriptEngine@@UAE_NABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?doObjectTypeListMaintenance@ScriptEngine@@UAEXABVAsciiString@@0_N@Z")() throw(...);
extern "C" void __identifier("?evaluateConditions@ScriptEngine@@UAE_NPAVScript@@PAVTeam@@PAVPlayer@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva00336C30@@QAEPAXH@Z")() throw(...);
extern "C" void __identifier("?get@Rva00336C60@@QAEPAXH@Z")() throw(...);
extern "C" void __identifier("?getCurrentPlayer@ScriptEngine@@QAEPAVPlayer@@XZ")() throw(...);
extern "C" void __identifier("?getObjectTypes@ScriptEngine@@UAEPAVObjectTypes@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getQualifiedTriggerAreaByName@ScriptEngine@@UAEPAVPolygonTrigger@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getSkirmishEnemyPlayer@ScriptEngine@@UAEPAVPlayer@@XZ")() throw(...);
extern "C" void __identifier("?getTeamNamed@ScriptEngine@@UAEPAVTeam@@VAsciiString@@_N@Z")() throw(...);
extern "C" void __identifier("?getTeamPrototypeNamed@ScriptEngine@@QAEPAVTeamPrototype@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getUnitNamedByValue@ScriptEngine@@UAEPAVObject@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?insert@Rva0034DEB0OwnerA@@QAEXHABVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?insert@Rva0034DEB0OwnerB@@QAEXHABVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?insert@Rva0034DEB0OwnerC@@QAEXHABVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?insert@Rva0034DEB0OwnerD@@QAEXHABVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?invokePair@Rva0034C4D0Host@@QAEXPAXPAURva0034C4D0Pair@@@Z")() throw(...);
extern "C" void __identifier("?isAudioComplete@Rva0034E5B0ScriptEngine@@UAE_NABVAsciiString@@_N@Z")() throw(...);
extern "C" void __identifier("?isScienceAcquired@ScriptEngine@@UAE_NHW4ScienceType@@_N@Z")() throw(...);
extern "C" void __identifier("?isSpecialPowerComplete@ScriptEngine@@QAE_NHABVAsciiString@@_NH@Z")() throw(...);
extern "C" void __identifier("?isSpecialPowerMidway@ScriptEngine@@QAE_NHABVAsciiString@@_NH@Z")() throw(...);
extern "C" void __identifier("?isSpecialPowerTriggered@ScriptEngine@@QAE_NHABVAsciiString@@_NH@Z")() throw(...);
extern "C" void __identifier("?isSpeechComplete@Rva0034E810ScriptEngine@@UAE_NABVAsciiString@@_N@Z")() throw(...);
extern "C" void __identifier("?isUpgradeComplete@ScriptEngine@@QAE_NHABVAsciiString@@_NH@Z")() throw(...);
extern "C" void __identifier("?m@Rva0034E490@@QAE_NABUBFMEFindAsciiStringView@@_N@Z")() throw(...);
extern "C" void __identifier("?m@Rva0034E520@@QAE_NABUBFMEFindAsciiStringView@@_N@Z")() throw(...);
extern "C" void __identifier("?newMap@ScriptEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?notifyOfAcquiredScience@ScriptEngine@@QAEXHW4ScienceType@@@Z")() throw(...);
extern "C" void __identifier("?resolveUnit@ScriptEngine@@UAEPAVObject@@PAVScriptActionParameter@@@Z")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva00349730@ScriptEngine@@QAEXPAVObject@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?set@Rva003368B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?set@Rva003368C0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?set@Rva003368D0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?transferObjectName@ScriptEngine@@QAEXABVAsciiString@@PAVObject@@@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class Xfer;
class Object;
class SequentialScript;
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../Include/Common/ObjectID.h"
#include "../../../Include/Common/Enums/ScienceType.h"

struct ScriptCounter
{
	int value;
	bool isCountdownTimer;
};

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual bool loadIniFilesFromLegend();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual void draw();

private:
	void *m_name;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Snapshot
{
public:
	Snapshot() {}
	virtual ~Snapshot();

protected:
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

class Template
{
public:
	Template();

protected:
	~Template();

private:
	char m_data[124];
};

// ??0ActionTemplate@@QAE@XZ -- the implicit element ctor the ScriptEngine
// constructor pushes to the EH vector constructor iterator for
// m_actionTemplates (retail 0x0033B090 through ILT 0x000030F8).
class ConditionTemplate : public Template {};
// ??1ConditionTemplate@@QAE@XZ -- the implicit element destructor pushed with
// it (retail 0x00339590 through ILT 0x0001053C, tail-jumping ??1Template).
class ActionTemplate : public Template {};

// The EH unwind map also pushes the element constructors and destructors of the
// STL members below, and each is reached through its own ILT slot, so retail's
// DIR32 operand is the thunk rather than the body. symbols.csv pins each name at
// its thunk (ilt_oracle CONFIRMED the naming against that slot):
//   ??0?$map@VAsciiString@@HU?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@H@_STL@@@3@@_STL@@QAE@XZ
//       ILT 0x0002BC01 -> 0x00744050, m_170E0[32] (retail stores it at 0x0042BC01)
//   ??1?$map@VAsciiString@@HU?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@H@_STL@@@3@@_STL@@QAE@XZ
//       ILT 0x0001AF00 -> 0x00742E30, the same array's unwind (0x0041AF00)
//   ??_F?$vector@W4ScienceType@@V?$allocator@W4ScienceType@@@_STL@@@_STL@@QAEXXZ
//       ILT 0x0003EE50 -> 0x0073D8A0, m_17474[32] default construct (0x0043EE50)
//   ??0ConditionTemplate@@QAE@XZ
//       ILT 0x0003ECF7 -> 0x00739580, m_conditionTemplates[184] element ctor
//       (0x0043ECF7; the destructor above is ILT 0x0001053C)
// The decorated spellings, so `repair_queue.py pass-test` can find this unit.

// The element class the ScriptEngine constructor pushes to the EH vector
// constructor iterator for m_attackPriorityInfo. Its constructor body is retail
// 0x0034C5E0 (ledger ??0Rva0034C5E0@@QAE@XZ) and its destructor body is retail
// 0x0034E2E0 (ledger ??1Rva0034C5E0@@UAE@XZ, the same class renamed from the
// separate Rva0034E2E0 placeholder: both bodies install vtable 0x010E7D00).
// The class keeps the address-derived name of its constructor site.
class Rva0034C5E0
{
public:
	Rva0034C5E0();
	virtual ~Rva0034C5E0();

private:
	AsciiString m_name;
	int m_defaultPriority;
	void *m_priorityMap;
};

struct NamedReveal
{
	NamedReveal(void) {}

	AsciiString m_revealName;
	AsciiString m_waypointName;
	float m_radiusToReveal;
	AsciiString m_playerName;
};

#include "../../../../Libraries/Include/Lib/Coord2D.h"

struct BreezeInfo
{
	float m_direction;
	Coord2D m_directionVec;
	float m_intensity;
	float m_lean;
	float m_randomness;
	short m_breezePeriod;
	short m_breezeVersion;
};

class ObjectTypes;

typedef _STL::pair<AsciiString, AsciiString> ScriptNamePair;

struct Rva00347E60PointerPair
{
	void *m_begin;
	void *m_end;
	Rva00347E60PointerPair() : m_begin(0), m_end(0) {}
};

class ScriptEngine : public SubsystemInterface, public Snapshot
{
public:
	ScriptEngine();
	virtual ~ScriptEngine();
	virtual void init();
	virtual void reset();
	virtual void update();

protected:
	// Snapshot slots 1-3 of retail's table 0x010E7A18; ilt_oracle confirms each name.
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer(Xfer &xfer);

	void setGlobalDifficulty(int difficulty) { m_gameDifficulty = difficulty; }

	_STL::vector<SequentialScript *> m_sequentialScripts;             // +0x0C
	int m_00018;
	ActionTemplate m_actionTemplates[543];                            // +0x1C
	ConditionTemplate m_conditionTemplates[184];                      // +0x10720
	_STL::map<ScriptNamePair, ScriptCounter> m_16040;
	_STL::map<ScriptNamePair, unsigned int> m_1604C;
	_STL::map<ScriptNamePair, ObjectID> m_16058;
	_STL::map<ScriptNamePair, bool> m_16064;
	_STL::map<AsciiString, bool> m_16070;
	Rva0034C5E0 m_attackPriorityInfo[256];                            // +0x1607C
	int m_numAttackInfo;                                              // +0x1707C
	int m_17080;
	int m_17084;
	AsciiString m_17088;
	int m_callingTeam;
	int m_callingObject;
	int m_conditionTeam;
	int m_conditionObject;
	_STL::vector<_STL::pair<AsciiString, ObjectID> > m_1709C;
	bool m_firstUpdate;
	int m_currentPlayer;
	int m_170B0;
	int m_170B4;
	bool m_170B8;
	int m_170BC;
	int m_170C0;
	int m_170C4;
	int m_170C8;
	int m_170CC;
	int m_170D0;
	int m_170D4;
	int m_170D8;
	int m_170DC;
	_STL::map<AsciiString, int> m_170E0[32];
	_STL::list<AsciiString> m_17260;
	_STL::list<_STL::pair<AsciiString, unsigned int> > m_17264;
	_STL::list<_STL::pair<AsciiString, unsigned int> > m_17268;
	_STL::list<AsciiString> m_1726C;
	_STL::list<AsciiString> m_17270;
	_STL::list<_STL::pair<AsciiString, ObjectID> > m_17274[32];
	_STL::list<_STL::pair<AsciiString, ObjectID> > m_172F4[32];
	_STL::list<_STL::pair<AsciiString, ObjectID> > m_17374[32];
	_STL::list<_STL::pair<AsciiString, ObjectID> > m_173F4[32];
	_STL::vector<ScienceType> m_17474[32];
	_STL::list<_STL::pair<AsciiString, Coord3D> > m_175F4;
	Rva00347E60PointerPair m_namedReveals;                     // +0x175F8
	void *m_17600;                                    // +0x17600
	BreezeInfo m_breezeInfo;                                          // +0x17604
	int m_gameDifficulty;
	bool m_17624;
	_STL::vector<ObjectTypes *> m_17628;
	bool m_objectsShouldReceiveDifficultyBonus;                       // +0x17634
	bool m_ChooseVictimAlwaysUsesNormal;                              // +0x17635
	bool m_17636;
	bool m_17637;
	bool m_useLogicDebugFrame;                                        // +0x17638
	double m_17640;
	double m_17648;
	double m_17650;
	double m_17658;
public:
	BFME_TABLE_SLOT( tableSlot09, SubsystemInterface, "?newMap@ScriptEngine@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot10, SubsystemInterface, "?get@Rva00336C30@@QAEPAXH@Z" )
	BFME_TABLE_SLOT( tableSlot11, SubsystemInterface, "?get@Rva00336C60@@QAEPAXH@Z" )
	BFME_TABLE_SLOT( tableSlot12, SubsystemInterface, "?set@Rva003368C0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, SubsystemInterface, "?set@Rva003368B0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot14, SubsystemInterface, "?set@Rva003368D0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot15, SubsystemInterface, "?Rva003433F0@ScriptEngine@@IAEXABVAsciiString@@0PAVTeam@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, SubsystemInterface, "?getTeamPrototypeNamed@ScriptEngine@@QAEPAVTeamPrototype@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot17, SubsystemInterface, "?getTeamNamed@ScriptEngine@@UAEPAVTeam@@VAsciiString@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot18, SubsystemInterface, "?getSkirmishEnemyPlayer@ScriptEngine@@UAEPAVPlayer@@XZ" )
	BFME_TABLE_SLOT( tableSlot19, SubsystemInterface, "?getCurrentPlayer@ScriptEngine@@QAEPAVPlayer@@XZ" )
	BFME_TABLE_SLOT( tableSlot20, SubsystemInterface, "?getObjectTypes@ScriptEngine@@UAEPAVObjectTypes@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot21, SubsystemInterface, "?doObjectTypeListMaintenance@ScriptEngine@@UAEXABVAsciiString@@0_N@Z" )
	BFME_TABLE_SLOT( tableSlot22, SubsystemInterface, "?getQualifiedTriggerAreaByName@ScriptEngine@@UAEPAVPolygonTrigger@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot23, SubsystemInterface, "?evaluateConditions@ScriptEngine@@UAE_NPAVScript@@PAVTeam@@PAVPlayer@@@Z" )
	BFME_TABLE_SLOT( tableSlot24, SubsystemInterface, "?bfmeGuardedCM@BfmeOwnCM@@QAEDPAX000@Z" )
	BFME_TABLE_SLOT( tableSlot25, SubsystemInterface, "?Rva003490C0@ScriptEngine@@QAEXABVAsciiString@@PAVScriptAction@@PAVTeam@@@Z" )
	BFME_TABLE_SLOT( tableSlot26, SubsystemInterface, "?resolveUnit@ScriptEngine@@UAEPAVObject@@PAVScriptActionParameter@@@Z" )
	BFME_TABLE_SLOT( tableSlot27, SubsystemInterface, "?getUnitNamedByValue@ScriptEngine@@UAEPAVObject@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot28, SubsystemInterface, "?didUnitExist@ScriptEngine@@UAE_NABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot29, SubsystemInterface, "?rva00349730@ScriptEngine@@QAEXPAVObject@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot30, SubsystemInterface, "?bfmeForget@Gen_00339940@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot31, SubsystemInterface, "?transferObjectName@ScriptEngine@@QAEXABVAsciiString@@PAVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot32, SubsystemInterface, "?bfmeDropEM@BfmeThingEM@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot33, SubsystemInterface, "?bfmeGo1047D@BfmeD1047@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot34, SubsystemInterface, "?bfmeGo1047E@BfmeD1047@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot35, SubsystemInterface, "?insert@Rva0034DEB0OwnerA@@QAEXHABVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( tableSlot36, SubsystemInterface, "?insert@Rva0034DEB0OwnerB@@QAEXHABVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( tableSlot37, SubsystemInterface, "?insert@Rva0034DEB0OwnerC@@QAEXHABVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( tableSlot38, SubsystemInterface, "?insert@Rva0034DEB0OwnerD@@QAEXHABVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( tableSlot39, SubsystemInterface, "?notifyOfAcquiredScience@ScriptEngine@@QAEXHW4ScienceType@@@Z" )
	BFME_TABLE_SLOT( tableSlot40, SubsystemInterface, "?bfmeAppend@Gen_0034E210@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot41, SubsystemInterface, "?m@Rva0034E520@@QAE_NABUBFMEFindAsciiStringView@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot42, SubsystemInterface, "?m@Rva0034E490@@QAE_NABUBFMEFindAsciiStringView@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot43, SubsystemInterface, "?isAudioComplete@Rva0034E5B0ScriptEngine@@UAE_NABVAsciiString@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot44, SubsystemInterface, "?isSpeechComplete@Rva0034E810ScriptEngine@@UAE_NABVAsciiString@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot45, SubsystemInterface, "?isSpecialPowerTriggered@ScriptEngine@@QAE_NHABVAsciiString@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot46, SubsystemInterface, "?isSpecialPowerMidway@ScriptEngine@@QAE_NHABVAsciiString@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot47, SubsystemInterface, "?isSpecialPowerComplete@ScriptEngine@@QAE_NHABVAsciiString@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot48, SubsystemInterface, "?isUpgradeComplete@ScriptEngine@@QAE_NHABVAsciiString@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot49, SubsystemInterface, "?isScienceAcquired@ScriptEngine@@UAE_NHW4ScienceType@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot50, SubsystemInterface, "?adjustToppleDirection@ScriptEngine@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot51, SubsystemInterface, "?invokePair@Rva0034C4D0Host@@QAEXPAXPAURva0034C4D0Pair@@@Z" )
	BFME_TABLE_SLOT( tableSlot52, SubsystemInterface, "?bfmeCallZC@BfmeOwnZC@@QAEXABVBfmeRoomZC@@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot53, SubsystemInterface, "?bfmeMakeCJ@BfmeOwnCJ@@QAEPAXPAX00@Z" )
};

// dir32,0x012F0760 and dir32,0x012F0764: this constructor clears the two
// script-frame counters, and retail's operand dwords put the first store at
// 0x012F0760 and the second at 0x012F0764.  The earlier spellings were crossed
// (the 0x012F0764 name sat on the 0x012F0760 store) and the dir32 rule does not
// read "scriptFrame012F0760" as an address either, so both counters now keep
// the address as their name and the inner assignment clears 0x012F0760 first,
// matching retail's store order.
int g_Va012F0760 = 0;
int g_Va012F0764 = 0;
extern bool g_012F075D;
#define LogicCanAppContinue g_012F075D
extern bool g_012F075C;
#define ClientCanAppContinue g_012F075C

// Slot 2 of the Snapshot table 0x010E7A18, through thunk 0x00401456.
const char *ScriptEngine::GetSnapshotName()
{
	return "ScriptEngine";
}

ScriptEngine::ScriptEngine()
	: m_00018(0),
	  m_numAttackInfo(0),
	  m_17080(0),
	  m_17084(0),
	  m_callingTeam(0),
	  m_callingObject(0),
	  m_conditionTeam(0),
	  m_conditionObject(0),
	  m_firstUpdate(true),
	  m_currentPlayer(0),
	  m_170B0(0),
	  m_170B4(0),
	  m_170B8(false),
	  m_170BC(0),
	  m_170C0(0),
	  m_170C4(0),
	  m_170C8(0),
	  m_170CC(0),
	  m_170D0(0),
	  m_170D4(0),
	  m_170D8(0),
	  m_170DC(0),
	  m_17600(0),
	  m_17624(false),
	  m_objectsShouldReceiveDifficultyBonus(true),
	  m_ChooseVictimAlwaysUsesNormal(false),
	  m_17636(false),
	  m_17637(false),
	  m_useLogicDebugFrame(true),
	  m_17640(0.0),
	  m_17648(0.0),
	  m_17650(0.0),
	  m_17658(0.0)
{
	setGlobalDifficulty(1);
	LogicCanAppContinue = true;
	ClientCanAppContinue = true;
	g_Va012F0764 = g_Va012F0760 = 0;
}
