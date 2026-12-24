// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Include
// ScriptActions::executeAction at 0x00303BF0. The readable Zero Hour body is in ScriptActions.cpp.
#include "ascii_string.h"
#include "Lib/Coord3D.h"
class ScriptActionParameter;
enum AudioAffect;
enum EmotionType;

class Parameter
{
public:
	virtual ~Parameter();
	int m_type;
	int m_int;
	float m_real;
	AsciiString m_string;
	Coord3D m_coord;
	int getInt() const { return m_int; }
	float getReal() const { return m_real; }
	const AsciiString &getString() const { return m_string; }
	void Rva0034FEE0(Coord3D *coord) const;
};
struct RGBColor { float red, green, blue; };
class ScriptAction
{
public:
	virtual ~ScriptAction();
	int m_actionType;
	int m_numParms;
	Parameter *m_parms[12];
	int getActionType() const { return m_actionType; }
	Parameter *getParameter(int index, int numParms) const { return index >= 0 && index < numParms ? m_parms[index] : 0; }
	Parameter *getParameter(int index) const { return index >= 0 && index < m_numParms ? m_parms[index] : 0; }
};
class Gen00596B60
{
public:
	void handle(int);
};
class AptPalantir;
extern AptPalantir *TheAptPalantir;

void HideControlBar(bool);
void ShowControlBar(bool);
void doSkyBoxSet(bool);

class GlobalData { public: char pad00[0x1e]; bool m_1E; char pad1F[5]; int m_24; char pad28[0xa28 - 0x28]; float m_A28; };
extern GlobalData *TheWritableGlobalData;
class GameLogic { public: char pad[0x90]; bool m_90; };
extern GameLogic *TheGameLogic;
class Radar { public: char pad[0xd]; bool m_0D; };
extern Radar *TheRadar;
class View
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30(float, float, float);
	virtual void slot31(int);
	virtual void slot32(int);
	virtual void slot33(float, float, float);
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42();
	virtual void slot43();
	virtual void slot44(int);
	virtual void slot45();
	virtual void slot46(int);
	virtual void slot47();
	virtual void slot48();
	virtual void slot49();
	virtual void slot50();
	virtual void slot51();
	virtual void slot52();
	virtual void slot53();
	virtual void slot54();
	virtual void slot55(int);
	virtual void slot56();
	virtual void slot57();
	virtual void slot58();
	virtual void slot59();
	virtual void slot60();
	virtual void slot61();
	virtual void slot62();
	virtual void slot63();
	virtual void slot64();
	virtual void slot65();
	virtual void slot66();
	virtual void slot67();
	virtual void slot68();
	virtual void slot69();
	virtual void slot70();
	virtual void slot71();
	virtual void slot72();
	virtual void slot73();
	virtual void slot74();
	virtual void slot75();
	virtual void slot76();
	virtual void slot77();
	virtual void slot78();
	virtual void slot79();
	virtual void slot80();
	virtual void slot81();
	virtual void slot82();
	virtual void slot83();
	virtual void slot84();
	virtual void slot85();
	virtual void slot86();
	virtual void slot87();
	virtual void slot88();
	virtual void slot89();
	virtual void slot90();
	virtual void slot91();
	virtual void slot92();
	virtual void slot93();
	virtual void slot94();
	virtual void slot95();
	virtual void slot96();
	virtual void slot97();
	virtual void slot98();
	virtual void slot99();
	virtual void slot100();
	virtual void slot101();
	virtual void slot102();
	virtual void slot103();
};
extern View *TheTacticalView;

class GameEngine
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11(int);
};
extern GameEngine *TheGameEngine;

class Display
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42(float, float, float, float);
	virtual void slot43(float);
};
extern Display *TheDisplay;

class AudioManager
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11(int, int, int);
	virtual void slot12(int, int, int);
};
extern AudioManager *TheAudio;

class InGameUI
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20(const AsciiString &, int);
};
extern InGameUI *TheInGameUI;

class ScriptEngine
{
public:
	void setToppleDirection(const AsciiString &, const Coord3D *);
	void AppendDebugMessage(const AsciiString &, bool);
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21(const AsciiString &, const AsciiString &, int);
};
extern ScriptEngine *TheScriptEngine;


class GameClient { public: void Rva004304A0(AsciiString s); };
extern GameClient *TheGameClient;
class ScriptActions
{
public:
	virtual void executeAction( ScriptAction *pAction );
	virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
	virtual void setWindow(bool);
	int m_04;
	int m_08;
	AsciiString m_unnamedUnit;
	void Rva002F8FD0(const AsciiString &, const AsciiString &, const AsciiString &, Coord3D *, float);
	protected: void Rva002EF550(bool, int);
	protected: void doCameraTetherNamed(const AsciiString &, bool, float);
	protected: void doDisplayCountdownTimer(AsciiString, const AsciiString &);
	protected: void doDisplayCounter(AsciiString, const AsciiString &);
	protected: void doHideCountdownTimer(AsciiString);
	protected: void doHideCounter(AsciiString);
	protected: void doMoveTeamTowardsNearest(const AsciiString &, const AsciiString &, AsciiString);
	protected: void doMoveUnitTowardsNearest(const AsciiString &, const AsciiString &, AsciiString);
	protected: void doRadarCreateEvent(Coord3D *, int);
	protected: void doSetPlayerOwnershipOfTypeCounter(ScriptAction *, Parameter *, Parameter *, Parameter *, bool);
	protected: void rva002F7820(Parameter *, Parameter *, int);
	protected: void Rva002ED8C0();
	protected: void Rva002ED960(const AsciiString &);
	protected: void Rva002EDA10(Parameter *, int);
	protected: void Rva002EDA50(float, float, float, float, float);
	protected: void Rva002EDA90(const AsciiString &);
	protected: void Rva002EDAC0(const AsciiString &);
	protected: void Rva002EDAF0();
	protected: void doZoomCamera(float, float, float, float);
	protected: void doPitchCamera(float, float, float, float);
	protected: void doRotateCamera(float, float, float, float);
	protected: void Rva002EDD40(float, float, float, float);
	protected: void Rva002EDDB0(int);
	protected: void doModCameraMoveToSelection();
	protected: void Rva002EDF10(float, float, float, float);
	protected: void Rva002EDF70(float, float, float, float);
	protected: void Rva002EE000(float, float, float, float);
	protected: void Rva002EE060(Parameter *, float, float, float, float, float);
	protected: void Rva002EE100(const AsciiString &, const AsciiString &);
	protected: void Rva002EE160(const AsciiString &, const AsciiString &);
	protected: void updateNamedAttackPrioritySet(const AsciiString &, const AsciiString &);
	protected: void Rva002EE230(const AsciiString &, int);
	protected: void Rva002EE290(Parameter *, int);
	protected: void Rva002EE2D0(const AsciiString &);
	protected: void Rva002EE330(const AsciiString &);
	protected: void Rva002EE390(const AsciiString &);
	protected: void Rva002EE3F0(const AsciiString &, const AsciiString &);
	protected: void Rva002EE450(const AsciiString &);
	protected: void Rva002EE4B0(const AsciiString &);
	protected: void Rva002EE510(const AsciiString &, const AsciiString &);
	protected: void Rva002EE570(const AsciiString &);
	protected: void Rva002EE5E0(Parameter *);
	protected: void Rva002EE610(Parameter *, float, float, float, const AsciiString &);
	protected: void Rva002EE650(Parameter *);
	protected: void doPlayerKill(const AsciiString &);
	protected: void doInGamePopupMessage(const AsciiString &, int, int, int, bool);
	protected: void Rva002EE720(const AsciiString &, int);
	protected: void doNamedCustomColor(const AsciiString &, int);
	protected: void doNamedFlash(const AsciiString &, int, RGBColor const *);
	protected: void Rva002EE860(const AsciiString &);
	protected: void doSoundPlayFromNamed(const AsciiString &, const AsciiString &);
	protected: void doSpeechPlay(const AsciiString &, bool);
	protected: void Rva002EEA10(const AsciiString &);
	protected: void Rva002EEA30();
	protected: void Rva002EEA50();
	protected: void Rva002EEA70(const AsciiString &, const AsciiString &);
	protected: void Rva002EEAF0(Parameter *, const AsciiString &);
	protected: void Rva002EEB60(const AsciiString &);
	protected: void Rva002EEBE0(const AsciiString &, int, const AsciiString &);
	protected: void doObjectRadarCreateEvent(const AsciiString &, int);
	protected: void Rva002EECE0();
	protected: void Rva002EED00();
	protected: void Rva002EED20(bool, bool);
	protected: void Rva002EEDA0(const AsciiString &);
	protected: void doRevealMapEntirePermanently(bool, const AsciiString &);
	protected: void doShroudMapEntire(const AsciiString &);
	protected: void doDisableInput();
	protected: void doEnableInput();
	protected: void doSetBorderShroud(bool);
	protected: void Rva002EF110(const AsciiString &);
	protected: void doResumeSupplyTruckingForIdleUnits(const AsciiString &);
	protected: void Rva002EF2A0(bool, bool, int);
	protected: void doAmbientSoundsPause(bool);
	protected: void Rva002EF310(bool, bool);
	protected: void Rva002EF350(Parameter *, bool);
	protected: void Rva002EF3A0(Parameter *, bool);
	protected: void Rva002EF3E0(Parameter *, bool);
	protected: void Rva002EF410(const AsciiString &);
	protected: void Rva002EF470(const AsciiString &);
	protected: void doLetterBoxMode(bool);
	protected: void Rva002EF5D0(int, int);
	protected: void doFreezeTime();
	protected: void doUnfreezeTime();
	protected: void Rva002EF6C0(Parameter *, bool);
	protected: void doNamedSetStoppingDistance(const AsciiString &, float);
	protected: void doDisableSpecialPowerDisplay();
	protected: void doEnableSpecialPowerDisplay();
	protected: void Rva002EF7B0(Parameter *);
	protected: void Rva002EF7F0(Parameter *);
	protected: void doAudioSetVolume(AudioAffect, float);
	protected: void doSetMoney(const AsciiString &, int);
	protected: void doGiveMoney(const AsciiString &, int);
	protected: void doDisableCountdownTimerDisplay();
	protected: void doEnableCountdownTimerDisplay();
	protected: void doRadarRefresh();
	protected: void Rva002EFA10(Parameter *, bool, float);
	protected: void doStopCameraFollowUnit();
	protected: void Rva002EFAD0(float, float, float);
	protected: void doUnitStopSequentialScript(const AsciiString &);
	protected: void Rva002EFBE0(Parameter *, bool);
	protected: void doSetInfantryLightingOverride(float);
	protected: void Rva002EFC30(bool);
	protected: void doBorderSwitch(int);
	protected: void Rva002EFCF0(Parameter *, int);
	protected: void Rva002EFD70(int);
	protected: void doModifyBuildableStatus(const AsciiString &, int);
	protected: void Rva002EFE20(const AsciiString &);
	protected: void Rva002EFE40(const AsciiString &);
	protected: void doSoundRemoveAllDisabled();
	protected: void doSoundRemoveType(const AsciiString &);
	protected: void doSoundOverrideVolume(const AsciiString &, float);
	protected: void Rva002EFEE0(const AsciiString &);
	protected: void Rva002EFF00();
	protected: void doPlayerAddSkillPoints(const AsciiString &, int);
	protected: void Rva002EFFA0(const AsciiString &, int);
	protected: void Rva002F0020(const AsciiString &, int);
	protected: void doMapSetRankLevelLimit(int);
	protected: void doPlayerGrantScience(const AsciiString &, const AsciiString &);
	protected: void doPlayerPurchaseScience(const AsciiString &, const AsciiString &);
	protected: void doPlayerSetScienceAvailability(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void Rva002F0260(const AsciiString &, int);
	protected: void Rva002F02C0(const AsciiString &);
	protected: void Rva002F0320(const AsciiString &, const AsciiString &);
	protected: void Rva002F0380(const AsciiString &, const AsciiString &);
	protected: void doEvaEnabledDisabled(bool);
	protected: void Rva002F0400(Parameter *, const AsciiString &);
	protected: void doNamedGiveExperiencePoints(const AsciiString &, int);
	protected: void Rva002F04B0(Parameter *, int);
	protected: void doNamedEmoticon(const AsciiString &, const AsciiString &, float);
	protected: void doRevealMapAtWaypointPermanent(const AsciiString &, float, const AsciiString &, const AsciiString &);
	protected: void doUndoRevealMapAtWaypointPermanent(const AsciiString &);
	protected: void Rva002F05D0(bool);
	protected: void doSetOcclusionMode(bool);
	protected: void doSetDrawIconUIMode(bool);
	protected: void doSetDynamicLODMode(bool);
	protected: void doOverrideHulkLifetime(float);
	protected: void doC3CameraEnableSlaveMode(const AsciiString &, const AsciiString &);
	protected: void Rva002F06C0();
	protected: void Rva002F06E0(const AsciiString &, int);
	protected: void doAddCommandBarButton(const AsciiString &, const AsciiString &, int);
	protected: void Rva002F07A0(const AsciiString &, float);
	protected: void doResizeViewGuardband(float, float);
	protected: void doChooseVictimAlwaysUsesNormal(bool);
	protected: void Rva002F08C0(int);
	protected: void Rva002F0930();
	protected: void Rva002F0950();
	protected: void Rva002F0970(Parameter *, Parameter *);
	protected: void Rva002F09E0(Parameter *);
	protected: void doGateClose(const AsciiString &);
	protected: void doGateOpen(const AsciiString &);
	protected: void doSetUnitReferenceToHomeBaseOfPlayer(const AsciiString &, const AsciiString &, bool);
	protected: void Rva002F0CB0(Parameter *);
	protected: void doBuildBuildingOnFoundation(const AsciiString &, const AsciiString &);
	protected: void Rva002F0DC0(bool);
	protected: void Rva002F0DD0(bool);
	protected: void Rva002F0DF0(bool);
	protected: void Rva002F0E10(Parameter *, Parameter *);
	protected: void Rva002F0E50(Parameter *, const AsciiString &, bool);
	protected: void Rva002F0EF0(const AsciiString &, bool);
	protected: void Rva002F0F50();
	protected: void Rva002F0F60(Parameter *, Parameter *);
	protected: void doSelectObject(Parameter *, Parameter *);
	protected: void Rva002F10F0();
	protected: void Rva002F1120(const AsciiString &, int);
	protected: void Rva002F1150(bool);
	protected: void doNamedForceEmotion(const AsciiString &, EmotionType, float);
	protected: void doUnitGainLevel(ScriptActionParameter *, bool);
	protected: void Rva002F1210(int);
	protected: void Rva002F1230(int);
	protected: void Rva002F1250(int);
	protected: void Rva002F1270(int);
	protected: void Rva002F1290(const AsciiString &);
	protected: void Rva002F12B0(Parameter *);
	protected: void Rva002F1520();
	protected: void doNamedBaseUnpack(const AsciiString &, const AsciiString &, bool);
	protected: void doBuildBaseBuilding(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doBuildBaseBuildingInSlot(const AsciiString &, ScriptActionParameter *, const AsciiString &, const AsciiString &);
	protected: void doVictory();
	protected: void doDefeat();
	protected: void doLocalDefeat();
	protected: void doPlaySoundEffectAt(const AsciiString &, const AsciiString &);
	protected: void doDamageTeamMembers(const AsciiString &, float);
	protected: void doMoveToWaypoint(const AsciiString &, const AsciiString &);
	protected: void rva002F22A0(const AsciiString &);
	protected: void doSetTeamState(const AsciiString &, const AsciiString &);
	protected: void Rva002F2440(const AsciiString &, const AsciiString &, bool);
	protected: void doNamedAssignTeam(const AsciiString &, const AsciiString &);
	protected: void doMoveCameraTo(const AsciiString &, float, float, float, float);
	protected: void doSetupCamera(const AsciiString &, float, float, const AsciiString &);
	protected: void doRotateCameraTowardWaypoint(const AsciiString &, float, float, float, bool);
	protected: void doMoveCameraAlongSplinePath(const AsciiString &, float, float, float, float, float, bool);
	protected: void doAttack(const AsciiString &, const AsciiString &);
	protected: void updateTeamAttackPrioritySet(const AsciiString &, const AsciiString &);
	protected: void updateTeamSetAttitude(const AsciiString &, int);
	protected: void doTeamAttackArea(const AsciiString &, const AsciiString &);
	protected: void doTeamEnterNamed(const AsciiString &, const AsciiString &);
	protected: void doTeamExitAll(const AsciiString &);
	protected: void doTeamFollowSkirmishApproachPath(const AsciiString &, const AsciiString &, bool);
	protected: void doTeamMoveToSkirmishApproachPath(const AsciiString &, const AsciiString &);
	protected: void doTeamFollowWaypoints(const AsciiString &, const AsciiString &, bool, bool);
	protected: void doTeamFollowWaypointsExact(const AsciiString &, const AsciiString &, bool);
	protected: void doTeamGuardPosition(const AsciiString &, const AsciiString &);
	protected: void doTeamGuardObject(const AsciiString &, const AsciiString &);
	protected: void doTeamGuardArea(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doTeamHunt(const AsciiString &);
	protected: void doTeamHarvest(const AsciiString &, const AsciiString &);
	protected: void doPlayerRepairStructure(const AsciiString &, const AsciiString &);
	protected: void doBuildTeam(const AsciiString &);
	protected: void doRecruitTeam(const AsciiString &, float, const AsciiString &);
	protected: void doNamedDamage(const AsciiString &, int);
	protected: void doTeamDelete(const AsciiString &, bool);
	protected: void doTeamIncreasePriority(const AsciiString &);
	protected: void doTeamDecreasePriority(const AsciiString &);
	protected: void doTeamKill(const AsciiString &);
	protected: void doDisplayText(const AsciiString &);
	protected: void doDisplayCinematicText(const AsciiString &, const AsciiString &, int);
	protected: void doTeamFlash(const AsciiString &, int, RGBColor const *);
	protected: void doMoviePlayFullScreen(const AsciiString &, bool);
	protected: void Rva002F4080(const AsciiString &, float);
	protected: void Rva002F40E0(const AsciiString &);
	protected: void doTeamRadarCreateEvent(const AsciiString &, int);
	protected: void doCameraMotionBlurJump(const AsciiString &, bool);
	protected: void doRevealMapAtWaypoint(const AsciiString &, float, const AsciiString &);
	protected: void Rva002F4310(const AsciiString &, bool);
	protected: void doMusicTrackChange(const AsciiString &, bool, bool, int, const AsciiString &, int);
	protected: void Rva002F44E0(const AsciiString &, bool, bool, int, const AsciiString &, int);
	protected: void doResetMusicScripting(bool);
	protected: void doTeamEnableStealth(const AsciiString &, bool);
	protected: void doTeamSetStrictControlEnabled(const AsciiString &, bool);
	protected: void doSetStoppingDistance(const AsciiString &, float);
	protected: void doTeamUseCommandButtonAbility(const AsciiString &, const AsciiString &);
	protected: void doTeamUseCommandButtonAbilityOnNamed(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doTeamUseCommandButtonAbilityAtWaypoint(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doTeamSetOverrideRelationToTeam(const AsciiString &, const AsciiString &, int);
	protected: void doTeamRemoveOverrideRelationToTeam(const AsciiString &, const AsciiString &);
	protected: void doTeamRemoveAllOverrideRelations(const AsciiString &);
	protected: void doUnitStartSequentialScript(ScriptActionParameter *, const AsciiString &, int);
	protected: void doTeamStartSequentialScript(const AsciiString &, const AsciiString &, int);
	protected: void doTeamStopSequentialScript(const AsciiString &);
	protected: void doTeamIdleForFramecount(const AsciiString &, int, bool);
	protected: void Rva002F5100(const AsciiString &, bool);
	protected: void doWaterChangeHeight(const AsciiString &, float);
	protected: void Rva002F51D0(const AsciiString &, float, float, float);
	protected: void Rva002F5230(const AsciiString &, int);
	protected: void doSetWarehouseValue(const AsciiString &, int);
	protected: void doSkirmishAttackNearestGroupWithValue(const AsciiString &, int, int);
	protected: void doTeamSpinForFramecount(const AsciiString &, int);
	protected: void doTeamUseCommandButtonOnNamed(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doTeamCaptureNearestUnownedFactionUnit(const AsciiString &);
	protected: void doCreateTeamFromCapturedUnits(const AsciiString &, const AsciiString &);
	protected: void doTeamGiveExperienceLevel(const AsciiString &, const AsciiString &);
	protected: void doTeamGiveExperiencePoints(const AsciiString &, int);
	protected: void doTeamSetExperiencePoints(const AsciiString &, int);
	protected: void doTeamEmoticon(const AsciiString &, const AsciiString &, float);
	protected: void doC3CameraShake(const AsciiString &, float, float, float);
	protected: void doGuardSupplyCenter(const AsciiString &, int);
	protected: void doPlayMovieInGame(const AsciiString &, bool);
	protected: void doSetUnitReference(const AsciiString &, ScriptActionParameter *, bool);
	protected: void doTeamNeedsOpenGate(ScriptActionParameter *, ScriptActionParameter *, bool);
	protected: void doSetTeamReference(const AsciiString &, ScriptActionParameter *, bool);
	protected: void doTeamUpgrade(const AsciiString &, const AsciiString &);
	protected: void doTeamRecruitUnits(const AsciiString &, int, const AsciiString &);
	protected: void Rva002F5CA0(const AsciiString &, int, const AsciiString &, const AsciiString &);
	protected: void doTeamMoveToNearestObjectOfType(const AsciiString &, const AsciiString &);
	protected: void doTeamMoveToNearestObjectOfTypeOwnedByPlayer(const AsciiString &, const AsciiString &, Parameter *);
	protected: void doCounterMathCounter(Parameter *, Parameter *, Parameter *);
	protected: void doCounterMathValue(Parameter *, Parameter *, Parameter *);
	protected: void doTeamGuardTeam(const AsciiString &, const AsciiString &);
	protected: void doSetPlayerMoneyToCounter(Parameter *, Parameter *);
	protected: void doSetPlayerLightPointsToCounter(Parameter *, Parameter *);
	protected: void doSetUnitExperienceToCounter(const AsciiString &, Parameter *);
	protected: void doSetPlayerCommandPointsUsedToCounter(Parameter *, Parameter *);
	protected: void doSetPlayerCommandPointsAvailableToCounter(Parameter *, Parameter *);
	protected: void doSetPlayerCommandPointsTotalToCounter(Parameter *, Parameter *);
	protected: void doSetCommandPointsToBuildTeamToCounter(Parameter *, Parameter *);
	protected: void doSetPlayerKillsOfTypeToCounter(Parameter *, Parameter *, Parameter *);
	protected: void doSetCounterToNumberObjectsPlayerOwnesWithModelCondition(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doTeamSetHealth(Parameter *, Parameter *);
	protected: void doTeamToggleCloseRangeWeapon(const AsciiString &, bool);
	protected: void doNamedToggleCloseRangeWeapon(const AsciiString &, bool);
	protected: void doNamedSetAutoAbility(const AsciiString &, const AsciiString &, bool);
	protected: void doTeamSetAutoAbility(const AsciiString &, const AsciiString &, bool);
	protected: void doSetRefToNearestTeamOfTypeOwnedByPlayer(ScriptActionParameter *, ScriptActionParameter *, ScriptActionParameter *, ScriptActionParameter *);
	protected: void doUnitTeleportToWaypoint(const AsciiString &, const AsciiString &);
	protected: void Rva002F7280(Parameter *, const AsciiString &);
	protected: void Rva002F7340(const AsciiString &, bool, int);
	protected: void doTeamAssimilateWithFirstWalkOnArmy(Parameter *);
	protected: void doUnitAssimilateWithFirstWalkOnArmy(Parameter *);
	protected: void doUnitEnableHouseColor(Parameter *, bool);
	protected: void doTeamEnableHouseColor(Parameter *, bool);
	protected: void doTeamForceEmotion(Parameter *, EmotionType, float);
	protected: void doPlayerForceEmotion(Parameter *, EmotionType, float);
	protected: void doTeamGainLevel(Parameter *, bool);
	protected: void _bfme_doVictoryAndEndGame();
	protected: void doTeamHuntWithCommandButton(const AsciiString &, const AsciiString &);
	protected: void doNamedStopSpecialPowerCountdown(const AsciiString &, const AsciiString &, bool);
	protected: void doNamedSetSpecialPowerCountdown(const AsciiString &, const AsciiString &, int);
	protected: void doNamedAddSpecialPowerCountdown(const AsciiString &, const AsciiString &, int);
	protected: void doNamedFireSpecialPowerAtWaypoint(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doSkirmishFireSpecialPowerAtMostCost(const AsciiString &, const AsciiString &);
	protected: void doFireSpecialPowerOnTeam(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doNamedFireSpecialPowerAtNamed(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doPlayerSetOverrideRelationToTeam(const AsciiString &, const AsciiString &, int);
	protected: void doPlayerRemoveOverrideRelationToTeam(const AsciiString &, const AsciiString &);
	protected: void doTeamSetOverrideRelationToPlayer(const AsciiString &, const AsciiString &, int);
	protected: void doTeamRemoveOverrideRelationToPlayer(const AsciiString &, const AsciiString &);
	protected: void doTeamSetPlayersNearestUnitOfTypeToReference(const AsciiString &, Parameter *, const AsciiString &);
	protected: void doTeamGiveTeamUpgrade(Parameter *, Parameter *);
	protected: void doModCameraLookToward(const AsciiString &);
	protected: void doModCameraFinalLookToward(const AsciiString &);
	protected: void doResetCamera(const AsciiString &, float, float, float);
	protected: void createUnitOnTeamAt(const AsciiString &, const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doTeamAttackNamed(const AsciiString &, const AsciiString &);
	protected: void rva002F9A80(const AsciiString &, const AsciiString &, const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void rva002F9C60(const AsciiString &, const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doNamedUseCommandButtonAbility(const AsciiString &, const AsciiString &);
	protected: void doNamedUseCommandButtonAbilityOnNamed(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doNamedUseCommandButtonAbilityAtWaypoint(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void Rva002F9FF0(Parameter *, const AsciiString &);
	protected: void doNamedUseCommandButtonOnNearestGarrisonedBuilding(const AsciiString &, const AsciiString &);
	protected: void doNamedUseCommandButtonOnNearestKindof(const AsciiString &, const AsciiString &, int);
	protected: void Rva002FA7C0(Parameter *, const AsciiString &);
	protected: void doNamedUseCommandButtonOnNearestEnemyBuildingClass(const AsciiString &, const AsciiString &, int);
	protected: void doUnitSetModelConditionForDuration(const AsciiString &, const AsciiString &, float, float);
	protected: void doTeamSetModelConditionForDuration(const AsciiString &, const AsciiString &, float, float);
	protected: void doForceObjectSelection(const AsciiString &, const AsciiString &, bool, const AsciiString &);
	protected: void doTeamUseCommandButtonOnNearestEnemy(const AsciiString &, const AsciiString &);
	protected: void Rva002FB4F0(const AsciiString &, const AsciiString &);
	protected: void Rva002FB8D0(const AsciiString &, const AsciiString &, int);
	protected: void Rva002FBC90(const AsciiString &, const AsciiString &);
	protected: void Rva002FC050(const AsciiString &, const AsciiString &, int);
	protected: void doAffectObjectPanelFlagsUnit(const AsciiString &, const AsciiString &, bool);
	protected: void doAffectObjectPanelFlagsTeam(const AsciiString &, const AsciiString &, bool);
	protected: void doRemoveCommandBarButton(const AsciiString &, const AsciiString &);
	protected: void deleteAllUnmanned();
	protected: void doTeamMoveToNearestObjectOfKindof(const AsciiString &, int);
	protected: void doTeamMoveToNearestObjectOfKindOfOwnedByPlayer(const AsciiString &, int, Parameter *);
	protected: void doTeamGuardNearestKindof(const AsciiString &, int);
	protected: void doSetPlayerKillsOfKindOfToCounter(Parameter *, Parameter *, Parameter *);
	protected: void doPlaySoundEffectAtTeam(const AsciiString &, const AsciiString &);
	protected: void doNamedSetRepulsor(const AsciiString &, bool);
	protected: void doTeamSetRepulsor(const AsciiString &, bool);
	protected: void doKillHordeMembers(ScriptActionParameter *, float);
	protected: void doMergeTeamIntoTeam(const AsciiString &, const AsciiString &);
	protected: void doTeamGarrisonSpecificBuilding(const AsciiString &, const AsciiString &);
	protected: void doNamedUseCommandButtonOnNearestObjectType(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doTeamStop(const AsciiString &, bool);
	protected: void doNamedSetModelCondition(const AsciiString &, int, bool);
	protected: void doTeamSetModelCondition(const AsciiString &, int, bool);
	protected: void doUnitReceiveUpgrade(const AsciiString &, const AsciiString &);
	protected: void doTeamUseCommandButtonOnNearestObjectType(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void doTeamGiveNearestTeamUpgrade002FE270(Parameter *);
	protected: void Rva002FE590(const AsciiString &, Parameter *, const AsciiString &, Parameter *, const AsciiString &);
	protected: void Rva002FE7D0(Parameter *, bool);
	protected: void doUnitStandGround(ScriptActionParameter *, ScriptActionParameter *);
	protected: void doTeamStandGround(ScriptActionParameter *, ScriptActionParameter *);
	protected: void doNamedSetStatus(const AsciiString &, int, bool);
	protected: void doTeamChangeObjectStatus(Parameter *, int, bool);
	protected: void Rva002FEE90(Parameter *, Parameter *, Parameter *);
	protected: void doDeploySiegeOnWaypoint(const Parameter &, const Parameter &, const Parameter &);
	protected: void doDeploySiegeOnTeam(const Parameter &, const Parameter &, const Parameter &);
	protected: void doSkirmishCommandButtonOnMostValuable(const AsciiString &, const AsciiString &, float, bool);
	protected: void doTeamPartialUseCommandButton(float, const AsciiString &, const AsciiString &);
	protected: void doUpgradeNearestWallRva002FFDB0(ScriptActionParameter *, ScriptActionParameter *, ScriptActionParameter *, ScriptActionParameter *, ScriptActionParameter *);
	protected: void doNamedMoveToWaypoint(const AsciiString &, const AsciiString &);
	protected: void doCreateReinforcements(const AsciiString &, const AsciiString &, bool);
	protected: void doNamedAttack(const AsciiString &, const AsciiString &);
	protected: void doNamedAttackArea(const AsciiString &, const AsciiString &);
	protected: void doNamedAttackAreaForSeconds(const AsciiString &, const AsciiString &, int);
	protected: void doNamedAttackTeam(const AsciiString &, const AsciiString &);
	protected: void doLoadAllTransports(const AsciiString &);
	protected: void doNamedEnterNamed(const AsciiString &, const AsciiString &);
	protected: void Rva00301A10(Parameter *);
	protected: void doNamedFollowWaypoints(const AsciiString &, const AsciiString &);
	protected: void doNamedFollowWaypointsExact(const AsciiString &, const AsciiString &);
	protected: void doNamedGuard(const AsciiString &);
	protected: void doTeamGuard(const AsciiString &);
	protected: void doUnitGuardPosition(const AsciiString &, const AsciiString &);
	protected: void Rva00301D70(Parameter *, Parameter *);
	protected: void doUnitGuardArea(const AsciiString &, const AsciiString &, const AsciiString &);
	protected: void Rva00301E90(Parameter *);
	protected: void doTeamWander(const AsciiString &, const AsciiString &);
	protected: void doTeamWanderInPlace(const AsciiString &);
	protected: void doTeamPanic(const AsciiString &, const AsciiString &);
	protected: void doExitSpecificBuilding(const AsciiString &);
	protected: void doTeamGarrisonNearestBuilding(const AsciiString &);
	protected: void doTeamExitAllBuildings(const AsciiString &);
	protected: void doUnitGarrisonSpecificBuilding(const AsciiString &, const AsciiString &);
	protected: void doUnitGarrisonNearestBuilding(const AsciiString &);
	protected: void Rva00302870(Parameter *);
	protected: void doTransferTeamToPlayer(const AsciiString &, const AsciiString &);
	protected: void Rva00302A30(Parameter *);
	protected: void doNamedFireWeaponFollowingWaypointPath(const AsciiString &, const AsciiString &);
	protected: void doUnitGuardForFramecount(const AsciiString &, int, bool);
	protected: void Rva00302BF0(Parameter *, int, int);
	protected: void doNamedFaceNamed(const AsciiString &, const AsciiString &);
	protected: void doNamedFaceWaypoint(const AsciiString &, const AsciiString &);
	protected: void doTeamFaceNamed(const AsciiString &, const AsciiString &);
	protected: void doTeamFaceWaypoint(const AsciiString &, const AsciiString &);
	protected: void doTeamGuardInTunnelNetwork(const AsciiString &);
	protected: void doUnitGuardNearestKindof(const AsciiString &, int);
	protected: void Rva00303670(const AsciiString &, float);
	protected: void rva00303910(const AsciiString &, const AsciiString &);
	protected: void doTeamRecruitUnitsFromTeam(const AsciiString &, int, const AsciiString &, const AsciiString &);
};
//-------------------------------------------------------------------------------------------------
/** Execute one script action: a switch over the action type that reads the parameters and calls the
	matching handler. The classes above declare only the members this function uses; handlers without a
	recorded name keep the address of their body (Rva002EE100). The case order is the order of the
	original code blocks. */
//-------------------------------------------------------------------------------------------------
void ScriptActions::executeAction( ScriptAction *pAction )
{
	RGBColor color;
	switch (pAction->getActionType())
	{
		case 386:
			doBuildBuildingOnFoundation(pAction->getParameter(0)->getString(), *(const AsciiString *)pAction->getParameter(1));
			return;
		case 0:
			TheScriptEngine->AppendDebugMessage(pAction->getParameter(0)->getString(), true);
			return;
		case 104:
			TheScriptEngine->AppendDebugMessage(pAction->getParameter(0)->getString(), false);
			return;
		case 12:
			doDamageTeamMembers(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal());
			return;
		case 13:
			doMoveToWaypoint(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 455:
			rva002F22A0(pAction->getParameter(0)->getString());
			return;
		case 38:
			doNamedMoveToWaypoint(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 37:
			doSetTeamState(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 490:
			Rva002F2440(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 36:
			doTeamFollowWaypoints(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt());
			return;
		case 285:
			doTeamFollowWaypointsExact(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 286:
			doNamedFollowWaypointsExact(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 249:
			doTeamFollowSkirmishApproachPath(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 253:
			doTeamMoveToSkirmishApproachPath(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 34:
			doCreateReinforcements(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), false);
			return;
		case 444:
			doCreateReinforcements(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), true);
			return;
		case 498:
			doNamedAssignTeam(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 290:
			Rva002EE100(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 419:
			Rva002EE160(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 180:
			doRecruitTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), "");
			return;
		case 181:
			doRecruitTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getString());
			return;
		case 7:
			Rva002ED960(pAction->getParameter(0)->getString());
			return;
		case 417:
			Rva002EDA50(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal(), pAction->getParameter(4)->getReal());
			return;
		case 441:
			Rva002EDA90(pAction->getParameter(0)->getString());
			return;
		case 442:
			Rva002EDAC0(pAction->getParameter(0)->getString());
			return;
		case 443:
			Rva002EDAF0();
			return;
		case 437:
			TheDisplay->slot42(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 438:
			TheDisplay->slot43(pAction->getParameter(0)->getReal());
			return;
		case 14:
			doMoveCameraTo(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal(), pAction->getParameter(4)->getReal());
			return;
		case 117:
			doSetupCamera(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getString());
			return;
		case 120:
			doZoomCamera(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 389:
			doPitchCamera(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 121:
			doRotateCamera(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 346:
			Rva002EDD40(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 122:
			doCameraTetherNamed(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1) && pAction->getParameter(1)->getInt() != 0, pAction->getParameter(2)->getReal());
			return;
		case 135:
			TheTacticalView->slot103();
			return;
		case 123:
			Rva002EDDB0(pAction->getParameter(0)->getInt());
			return;
		case 32:
			doModCameraLookToward(pAction->getParameter(0)->getString());
			return;
		case 31:
			doModCameraFinalLookToward(pAction->getParameter(0)->getString());
			return;
		case 17:
			doMoveCameraAlongSplinePath(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal(), pAction->getParameter(4)->getReal(), pAction->getParameter(5)->getReal(), false);
			return;
		case 390:
			doMoveCameraAlongSplinePath(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal(), pAction->getParameter(4)->getReal(), pAction->getParameter(5)->getReal(), true);
			return;
		case 18:
			Rva002EDF10(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 528:
			Rva002EDF70(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 340:
			Rva002EE000(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 185:
			Rva002EE060(pAction->getParameter(0), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal(), pAction->getParameter(4)->getReal(), pAction->getParameter(5)->getReal());
			return;
		case 210:
			doRotateCameraTowardWaypoint(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal(), pAction->getParameter(4)->getInt());
			return;
		case 19:
			doResetCamera(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 35:
			doModCameraMoveToSelection();
			return;
		case 21:
			TheTacticalView->slot34();
			return;
		case 28:
			TheTacticalView->slot35();
			return;
		case 26:
			TheTacticalView->slot30(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal());
			return;
		case 27:
			TheTacticalView->slot33(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal());
			return;
		case 29:
			TheTacticalView->slot32(pAction->getParameter(0)->getInt());
			return;
		case 30:
			TheTacticalView->slot31(pAction->getParameter(0)->getInt());
			return;
		case 22:
			TheTacticalView->slot55(pAction->getParameter(0)->getInt());
			return;
		case 24:
			TheAudio->slot11(2, 1, 1);
			return;
		case 25:
			TheAudio->slot12(2, 1, 1);
			return;
		case 11:
			doPlaySoundEffectAt(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 509:
			doPlaySoundEffectAtTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 334:
			TheWritableGlobalData->m_A28 = pAction->getParameter(0)->getReal();
			return;
		case 327:
			Rva002F1520();
			return;
		case 3:
			_bfme_doVictoryAndEndGame();
			return;
		case 510:
			doVictory();
			return;
		case 4:
			doDefeat();
			return;
		case 299:
			doLocalDefeat();
			return;
		case 23:
		{
			Coord3D position;
			pAction->getParameter(2)->Rva0034FEE0(&position);
			Rva002F8FD0(m_unnamedUnit, pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), &position, pAction->getParameter(3)->getReal());
			return;
		}
		case 33:
			doAttack(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 39:
			doNamedAttack(*(const AsciiString *)pAction->getParameter(0), *(const AsciiString *)pAction->getParameter(1));
			return;
		case 40:
			createUnitOnTeamAt(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString(), pAction->getParameter(3)->getString());
			return;
		case 41:
			createUnitOnTeamAt(AsciiString::TheEmptyString, pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 42:
			updateNamedAttackPrioritySet(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 43:
			updateTeamAttackPrioritySet(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 44:
			Rva002EE230(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 45:
			Rva002EE290(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 46:
			updateTeamSetAttitude(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 235:
			doNamedSetRepulsor(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 236:
			doTeamSetRepulsor(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 47:
			doNamedAttackArea(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 48:
			doNamedAttackAreaForSeconds(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 49:
			doNamedAttackTeam(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 50:
			doTeamAttackArea(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 51:
			doTeamAttackNamed(pAction->getParameter(0)->getString(), *(const AsciiString *)pAction->getParameter(1));
			return;
		case 52:
			doLoadAllTransports(pAction->getParameter(0)->getString());
			return;
		case 53:
			doNamedEnterNamed(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 54:
			doTeamEnterNamed(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 55:
			Rva00301A10(pAction->getParameter(0));
			return;
		case 56:
			doTeamExitAll(pAction->getParameter(0)->getString());
			return;
		case 57:
			doNamedFollowWaypoints(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 58:
			doNamedGuard(*(const AsciiString *)pAction->getParameter(0));
			return;
		case 59:
			doTeamGuard(pAction->getParameter(0)->getString());
			return;
		case 206:
			doTeamGuardPosition(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 207:
			doTeamGuardObject(pAction->getParameter(0)->getString(), *(const AsciiString *)pAction->getParameter(1));
			return;
		case 208:
		{
			AsciiString text("");
			doTeamGuardArea(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), text);
			return;
		}
		case 487:
			doTeamGuardArea(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 452:
			doUnitGuardPosition(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 453:
			Rva00301D70(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 454:
		{
			AsciiString text("");
			doUnitGuardArea(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), text);
			return;
		}
		case 486:
			doUnitGuardArea(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 60:
			Rva00301E90(pAction->getParameter(0));
			return;
		case 61:
			doTeamHunt(pAction->getParameter(0)->getString());
			return;
		case 282:
			doTeamHuntWithCommandButton(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 99:
			Rva002EE2D0(pAction->getParameter(0)->getString());
			return;
		case 468:
			doTeamHarvest(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 62:
			Rva002EE330(pAction->getParameter(0)->getString());
			return;
		case 63:
			Rva002EE390(pAction->getParameter(0)->getString());
			return;
		case 64:
			Rva002EE3F0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 65:
			Rva002EE450(pAction->getParameter(0)->getString());
			return;
		case 66:
			Rva002EE4B0(pAction->getParameter(0)->getString());
			return;
		case 67:
			Rva002EE510(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 257:
			doPlayerRepairStructure(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 68:
			Rva002EE570(pAction->getParameter(0)->getString());
			return;
		case 70:
			doBuildTeam(pAction->getParameter(0)->getString());
			return;
		case 71:
			doNamedDamage(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 436:
			doKillHordeMembers((ScriptActionParameter *)pAction->getParameter(0), pAction->getParameter(1)->getReal());
			return;
		case 72:
			Rva002EE5E0(pAction->getParameter(0));
			return;
		case 73:
			doTeamDelete(pAction->getParameter(0)->getString(), false);
			return;
		case 330:
			doTeamDelete(pAction->getParameter(0)->getString(), true);
			return;
		case 115:
			doTeamWander(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 237:
			doTeamWanderInPlace(pAction->getParameter(0)->getString());
			return;
		case 238:
			doTeamIncreasePriority(pAction->getParameter(0)->getString());
			return;
		case 239:
			doTeamDecreasePriority(pAction->getParameter(0)->getString());
			return;
		case 116:
			doTeamPanic(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 74:
			Rva002EE610(pAction->getParameter(0), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal(), pAction->getParameter(4)->getString());
			return;
		case 75:
			Rva002EE650(pAction->getParameter(0));
			return;
		case 76:
			doTeamKill(pAction->getParameter(0)->getString());
			return;
		case 77:
			doPlayerKill(pAction->getParameter(0)->getString());
			return;
		case 78:
			doDisplayText(pAction->getParameter(0)->getString());
			return;
		case 219:
			doDisplayCinematicText(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 227:
			doInGamePopupMessage(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(4)->getInt());
			return;
		case 79:
			Rva002EE720(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 80:
			doNamedFlash(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt(), 0);
			return;
		case 81:
			doTeamFlash(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), 0);
			return;
		case 246:
		{
			int numParms = pAction->m_numParms; // read before the color is set
			color.red = color.green = color.blue = 1.0f;
			doNamedFlash(*(const AsciiString *)pAction->getParameter(0, numParms), pAction->getParameter(1, numParms)->getInt(), &color);
			return;
		}
		case 252:
			doNamedCustomColor(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 247:
		{
			int numParms = pAction->m_numParms; // read before the color is set
			color.red = color.green = color.blue = 1.0f;
			doTeamFlash(pAction->getParameter(0, numParms)->getString(), pAction->getParameter(1, numParms)->getInt(), &color);
			return;
		}
		case 82:
			doMoviePlayFullScreen(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 83:
			Rva002EE860(pAction->getParameter(0)->getString());
			return;
		case 84:
			doSoundPlayFromNamed(pAction->getParameter(0)->getString(), *(const AsciiString *)pAction->getParameter(1));
			return;
		case 85:
			doSpeechPlay(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 86:
			Rva002EEA70(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 87:
			Rva002EEAF0(pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 315:
			Rva002EEB60(pAction->getParameter(0)->getString());
			return;
		case 317:
			TheGameLogic->m_90 = true;
			return;
		case 318:
			TheGameLogic->m_90 = false;
			return;
		case 88:
			Rva002EEBE0(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(1)->getString());
			return;
		case 89:
			((Gen00596B60 *)TheAptPalantir)->handle(pAction->getParameter(0)->getInt());
			return;
		case 90:
		{
			Coord3D position;
			pAction->getParameter(0)->Rva0034FEE0(&position);
			doRadarCreateEvent(&position, pAction->getParameter(1)->getInt());
			return;
		}
		case 217:
			doObjectRadarCreateEvent(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 218:
			doTeamRadarCreateEvent(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 91:
			Rva002EECE0();
			return;
		case 92:
			Rva002EED00();
			return;
		case 529:
			Rva002EF350(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 295:
			Rva002EF3A0(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 296:
			doTeamEnableStealth(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 432:
			Rva002EF3E0(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 433:
			doTeamSetStrictControlEnabled(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 93:
			doRevealMapAtWaypoint(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getString());
			return;
		case 105:
			Rva002EEDA0(pAction->getParameter(0)->getString());
			return;
		case 233:
			doRevealMapEntirePermanently(true, pAction->getParameter(0)->getString());
			return;
		case 234:
			doRevealMapEntirePermanently(false, pAction->getParameter(0)->getString());
			return;
		case 149:
			doShroudMapEntire(pAction->getParameter(0)->getString());
			return;
		case 94:
			Rva002F4310(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 96:
			doMergeTeamIntoTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 250:
			Rva002EF110(AsciiString::TheEmptyString);
			return;
		case 251:
			doResumeSupplyTruckingForIdleUnits(AsciiString::TheEmptyString);
			return;
		case 97:
			doDisableInput();
			return;
		case 98:
			doEnableInput();
			return;
		case 321:
			doSetBorderShroud(false);
			return;
		case 322:
			doSetBorderShroud(true);
			return;
		case 100:
			TheAudio->slot11(16, 1, 1);
			return;
		case 101:
			TheAudio->slot12(16, 1, 1);
			return;
		case 102:
			doMusicTrackChange(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt(), -1, AsciiString::TheEmptyString, 1);
			break;
		case 450:
			Rva002F44E0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt(), -1, AsciiString::TheEmptyString, 1);
			break;
		case 451:
			Rva002EF2A0(pAction->getParameter(0)->getInt(), pAction->getParameter(1)->getInt(), 1);
			return;
		case 471:
			doMusicTrackChange(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(1)->getInt(), AsciiString::TheEmptyString, 1);
			break;
		case 472:
			doMusicTrackChange(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(1)->getInt(), pAction->getParameter(4)->getString(), 1);
			break;
		case 473:
			Rva002F44E0(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(1)->getInt(), AsciiString::TheEmptyString, 1);
			break;
		case 474:
			Rva002F44E0(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(1)->getInt(), pAction->getParameter(4)->getString(), 1);
			break;
		case 456:
			doMusicTrackChange(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt(), -1, AsciiString::TheEmptyString, 0);
			break;
		case 457:
			Rva002F44E0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt(), -1, AsciiString::TheEmptyString, 0);
			break;
		case 458:
			Rva002EF2A0(pAction->getParameter(0)->getInt(), pAction->getParameter(1)->getInt(), 0);
			return;
		case 475:
			doMusicTrackChange(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(1)->getInt(), AsciiString::TheEmptyString, 0);
			break;
		case 476:
			doMusicTrackChange(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(1)->getInt(), pAction->getParameter(4)->getString(), 0);
			break;
		case 477:
			Rva002F44E0(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(1)->getInt(), AsciiString::TheEmptyString, 0);
			break;
		case 478:
			Rva002F44E0(pAction->getParameter(0)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getInt(), pAction->getParameter(1)->getInt(), pAction->getParameter(4)->getString(), 0);
			break;
		case 459:
			doAmbientSoundsPause(pAction->getParameter(0)->getInt());
			return;
		case 460:
			Rva002EF310(pAction->getParameter(0)->getInt(), pAction->getParameter(1)->getInt());
			return;
		case 461:
			doResetMusicScripting(pAction->getParameter(0)->getInt());
			return;
		case 106:
			doTeamGarrisonSpecificBuilding(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 107:
			doExitSpecificBuilding(pAction->getParameter(0)->getString());
			return;
		case 108:
			doTeamGarrisonNearestBuilding(pAction->getParameter(0)->getString());
			return;
		case 109:
			doTeamExitAllBuildings(pAction->getParameter(0)->getString());
			return;
		case 110:
			doUnitGarrisonSpecificBuilding(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 111:
			doUnitGarrisonNearestBuilding(*(const AsciiString *)pAction->getParameter(0));
			return;
		case 112:
			Rva00302870(pAction->getParameter(0));
			return;
		case 113:
			Rva002EF410(pAction->getParameter(0)->getString());
			return;
		case 114:
			Rva002EF470(pAction->getParameter(0)->getString());
			return;
		case 118:
			doLetterBoxMode(true);
			return;
		case 119:
			doLetterBoxMode(false);
			return;
		case 347:
			HideControlBar(true);
			return;
		case 348:
			ShowControlBar(false);
			return;
		case 349:
			Rva002EF5D0(1, pAction->getParameter(0)->getInt());
			return;
		case 350:
			Rva002EF5D0(0, pAction->getParameter(0)->getInt());
			return;
		case 128:
			Rva002EF550(true, pAction->getParameter(0) ? pAction->getParameter(0)->getInt() : 0);
			return;
		case 129:
			Rva002EF550(false, pAction->getParameter(0) ? pAction->getParameter(0)->getInt() : 0);
			return;
		case 130:
			doSkyBoxSet(true);
			return;
		case 131:
			doSkyBoxSet(false);
			return;
		case 136:
			Rva002EED20(pAction->getParameter(0)->getInt(), pAction->getParameter(1)->getInt());
			return;
		case 137:
			doCameraMotionBlurJump(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 138:
		{
			TheTacticalView->slot44(pAction->getParameter(0)->getInt() + 16);
			TheTacticalView->slot46(2);
			break;
		}
		case 139:
		{
			TheTacticalView->slot44(13);
			TheTacticalView->slot46(2);
			return;
		}
		case 484:
			TheGameClient->Rva004304A0(pAction->getParameter(0)->getString());
			return;
		case 485:
			TheGameClient->Rva004304A0(AsciiString(""));
			return;
		case 140:
			doFreezeTime();
			return;
		case 141:
			doUnfreezeTime();
			return;
		case 142:
			TheInGameUI->slot20(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 144:
			doSetStoppingDistance(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal());
			return;
		case 146:
		{
			if (pAction->getParameter(0)->getInt() == 0)
				TheGameEngine->slot11(TheWritableGlobalData->m_24);
			else
				TheGameEngine->slot11(pAction->getParameter(0)->getInt());
			TheWritableGlobalData->m_1E = true;
			return;
		}
		case 159:
			doDisableSpecialPowerDisplay();
			return;
		case 160:
			doEnableSpecialPowerDisplay();
			return;
		case 161:
			Rva002EF7B0(pAction->getParameter(0));
			return;
		case 162:
			Rva002EF7F0(pAction->getParameter(0));
			return;
		case 145:
			doNamedSetStoppingDistance(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getReal());
			return;
		case 229:
			Rva002EF6C0(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 147:
			doAudioSetVolume((AudioAffect)1, pAction->getParameter(0)->getReal());
			return;
		case 319:
			doAudioSetVolume((AudioAffect)22, pAction->getParameter(0)->getReal());
			return;
		case 320:
			doAudioSetVolume((AudioAffect)8, pAction->getParameter(0)->getReal());
			return;
		case 156:
			doTransferTeamToPlayer(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 157:
			doSetMoney(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 158:
			doGiveMoney(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 163:
			doDisplayCountdownTimer(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 164:
			doHideCountdownTimer(pAction->getParameter(0)->getString());
			return;
		case 240:
			doDisplayCounter(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 241:
			doHideCounter(pAction->getParameter(0)->getString());
			return;
		case 166:
			doDisableCountdownTimerDisplay();
			return;
		case 165:
			doEnableCountdownTimerDisplay();
			return;
		case 167:
			doNamedStopSpecialPowerCountdown(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), true);
			return;
		case 168:
			doNamedStopSpecialPowerCountdown(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), false);
			return;
		case 169:
			doNamedSetSpecialPowerCountdown(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 170:
			doNamedAddSpecialPowerCountdown(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 171:
			doNamedFireSpecialPowerAtWaypoint(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 255:
			doSkirmishFireSpecialPowerAtMostCost(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 445:
			rva002F9C60(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString(), pAction->getParameter(3)->getString());
			return;
		case 446:
			rva002F9A80(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString(), pAction->getParameter(3)->getString(), pAction->getParameter(4)->getString());
			return;
		case 447:
			doFireSpecialPowerOnTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 172:
			doNamedFireSpecialPowerAtNamed(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 173:
			doRadarRefresh();
			return;
		case 177:
			Rva00302A30(pAction->getParameter(0));
			return;
		case 178:
			doTeamStop(pAction->getParameter(0)->getString(), false);
			return;
		case 179:
			doTeamStop(pAction->getParameter(0)->getString(), true);
			return;
		case 174:
			Rva002EFA10(pAction->getParameter(0), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getReal());
			return;
		case 175:
			doStopCameraFollowUnit();
			return;
		case 176:
			Rva002EFAD0(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal());
			return;
		case 182:
			doTeamSetOverrideRelationToTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 183:
			doTeamRemoveOverrideRelationToTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 184:
			doTeamRemoveAllOverrideRelations(pAction->getParameter(0)->getString());
			return;
		case 187:
			doTeamSetOverrideRelationToPlayer(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 188:
			doTeamRemoveOverrideRelationToPlayer(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 189:
			doPlayerSetOverrideRelationToTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 190:
			doPlayerRemoveOverrideRelationToTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 186:
			doNamedFireWeaponFollowingWaypointPath(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 244:
			doNamedUseCommandButtonAbility(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 202:
			doNamedUseCommandButtonAbilityOnNamed(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 203:
			doNamedUseCommandButtonAbilityAtWaypoint(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 424:
			Rva002F9FF0(pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 425:
			doNamedUseCommandButtonOnNearestGarrisonedBuilding(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 426:
			doNamedUseCommandButtonOnNearestKindof(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 427:
			Rva002FA7C0(pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 428:
			doNamedUseCommandButtonOnNearestEnemyBuildingClass(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 429:
			doNamedUseCommandButtonOnNearestObjectType(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 430:
			Rva002ED8C0();
			return;
		case 245:
			doTeamUseCommandButtonAbility(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 242:
			doTeamUseCommandButtonAbilityOnNamed(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 243:
			doTeamUseCommandButtonAbilityAtWaypoint(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 266:
			doTeamUseCommandButtonOnNamed(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), *(const AsciiString *)pAction->getParameter(2));
			return;
		case 267:
			doTeamUseCommandButtonOnNearestEnemy(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 268:
			Rva002FB4F0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 269:
			Rva002FB8D0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 270:
			Rva002FBC90(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 271:
			Rva002FC050(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 272:
			doTeamUseCommandButtonOnNearestObjectType(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 273:
			doTeamPartialUseCommandButton(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 191:
			doUnitStartSequentialScript((ScriptActionParameter *)pAction->getParameter(0), pAction->getParameter(1)->getString(), 0);
			return;
		case 192:
			doUnitStartSequentialScript((ScriptActionParameter *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt() - 1);
			return;
		case 193:
			doUnitStopSequentialScript(*(const AsciiString *)pAction->getParameter(0));
			return;
		case 194:
			doTeamStartSequentialScript(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), 0);
			return;
		case 195:
			doTeamStartSequentialScript(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt() - 1);
			return;
		case 196:
			doTeamStopSequentialScript(pAction->getParameter(0)->getString());
			return;
		case 197:
			doUnitGuardForFramecount(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt(), false);
			return;
		case 198:
			Rva00302BF0(pAction->getParameter(0), pAction->getParameter(1)->getInt(), 0);
			return;
		case 328:
			doNamedSetModelCondition(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt());
			return;
		case 329:
			doTeamSetModelCondition(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt());
			return;
		case 434:
			doUnitSetModelConditionForDuration(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 435:
			doTeamSetModelConditionForDuration(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 344:
			Rva002EFBE0(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 345:
			Rva002F5100(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 199:
			doTeamIdleForFramecount(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), false);
			break;
		case 200:
			doTeamIdleForFramecount(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), false);
			return;
		case 201:
			doWaterChangeHeight(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal());
			return;
		case 204:
			Rva002F51D0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 205:
			doBorderSwitch(pAction->getParameter(0)->getInt());
			return;
		case 371:
			doSetInfantryLightingOverride(pAction->getParameter(0)->getReal());
			return;
		case 372:
			Rva002EFC30(pAction->getParameter(0)->getInt());
			return;
		case 209:
			doForceObjectSelection(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt(), pAction->getParameter(3)->getString());
			return;
		case 211:
			Rva002EFCF0(pAction->getParameter(0), 0);
			return;
		case 212:
			TheRadar->m_0D = true;
			return;
		case 213:
			TheRadar->m_0D = false;
			return;
		case 214:
			Rva002EFD70(pAction->getParameter(0)->getInt());
			return;
		case 215:
			doModifyBuildableStatus(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 228:
			Rva002F5230(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 216:
			doSetWarehouseValue(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 221:
			Rva002EFE40(pAction->getParameter(0)->getString());
			return;
		case 222:
			Rva002EFE20(pAction->getParameter(0)->getString());
			return;
		case 223:
			doSoundRemoveAllDisabled();
			return;
		case 325:
			doSoundRemoveType(pAction->getParameter(0)->getString());
			return;
		case 224:
			doSoundOverrideVolume(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal());
			return;
		case 225:
			Rva002EFEE0(pAction->getParameter(0)->getString());
			return;
		case 226:
			Rva002EFF00();
			return;
		case 230:
		{
			Coord3D position;
			pAction->getParameter(1)->Rva0034FEE0(&position);
			TheScriptEngine->setToppleDirection(pAction->getParameter(0)->getString(), &position);
			return;
		}
		case 231:
			doMoveUnitTowardsNearest(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 232:
			doMoveTeamTowardsNearest(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 256:
			doUnitReceiveUpgrade(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 261:
			doSkirmishAttackNearestGroupWithValue(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt());
			return;
		case 262:
			doSkirmishCommandButtonOnMostValuable(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getInt());
			return;
		case 265:
			doTeamSpinForFramecount(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 274:
			doTeamCaptureNearestUnownedFactionUnit(pAction->getParameter(0)->getString());
			return;
		case 275:
			doCreateTeamFromCapturedUnits(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 276:
			doPlayerAddSkillPoints(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 537:
			doEvaEnabledDisabled(pAction->getParameter(0)->getInt());
			return;
		case 277:
			Rva002EFFA0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 278:
			Rva002F0020(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 279:
			doMapSetRankLevelLimit(pAction->getParameter(0)->getInt());
			return;
		case 280:
			doPlayerGrantScience(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 281:
			doPlayerPurchaseScience(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 302:
			doPlayerSetScienceAvailability(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 287:
			doTeamEmoticon(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getReal());
			return;
		case 288:
			doNamedEmoticon(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getReal());
			return;
		case 291:
			TheScriptEngine->slot21(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), 1);
			return;
		case 292:
			TheScriptEngine->slot21(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), 0);
			return;
		case 293:
			doRevealMapAtWaypointPermanent(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getString(), pAction->getParameter(3)->getString());
			return;
		case 294:
			doUndoRevealMapAtWaypointPermanent(pAction->getParameter(0)->getString());
			return;
		case 297:
			Rva002F05D0(pAction->getParameter(0)->getInt());
			return;
		case 298:
			doSetOcclusionMode(pAction->getParameter(0)->getInt());
			return;
		case 300:
			doSetDrawIconUIMode(pAction->getParameter(0)->getInt());
			return;
		case 335:
			doC3CameraEnableSlaveMode(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 336:
			Rva002F06C0();
			return;
		case 337:
			doC3CameraShake(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal(), pAction->getParameter(2)->getReal(), pAction->getParameter(3)->getReal());
			return;
		case 301:
			doSetDynamicLODMode(pAction->getParameter(0)->getInt());
			return;
		case 306:
			doOverrideHulkLifetime(pAction->getParameter(0)->getReal());
			return;
		case 307:
			doNamedFaceNamed(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 308:
			doNamedFaceWaypoint(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 309:
			doTeamFaceNamed(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 310:
			doTeamFaceWaypoint(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 303:
			doAffectObjectPanelFlagsUnit(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 304:
			doAffectObjectPanelFlagsTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 305:
			Rva002F06E0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 311:
			doRemoveCommandBarButton(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 312:
			doAddCommandBarButton(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 313:
		{
			Coord3D position;
			pAction->getParameter(3)->Rva0034FEE0(&position);
			Rva002F8FD0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString(), &position, pAction->getParameter(4)->getReal());
			return;
		}
		case 314:
			Rva002F07A0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal());
			return;
		case 316:
			doGuardSupplyCenter(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 323:
			setWindow(pAction->getParameter(0)->getInt() != 0);
			return;
		case 326:
			doTeamGuardInTunnelNetwork(pAction->getParameter(0)->getString());
			return;
		case 331:
			doResizeViewGuardband(pAction->getParameter(0)->getReal(), pAction->getParameter(1)->getReal());
			return;
		case 332:
			deleteAllUnmanned();
			return;
		case 333:
			doChooseVictimAlwaysUsesNormal(pAction->getParameter(0)->getInt());
			return;
		case 338:
			Rva002EDA10(pAction->getParameter(0), 1);
			return;
		case 339:
			Rva002EDA10(pAction->getParameter(0), 0);
			return;
		case 341:
			Rva002F08C0(1);
			return;
		case 342:
			Rva002F08C0(0);
			return;
		case 351:
			Rva002F0260(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 352:
			Rva002F02C0(pAction->getParameter(0)->getString());
			return;
		case 353:
			Rva002F0320(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 354:
			Rva002F0380(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 355:
			doTeamGiveExperienceLevel(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 356:
			doTeamGiveExperiencePoints(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 357:
			doTeamSetExperiencePoints(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 358:
			Rva002F0400(pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 359:
			doNamedGiveExperiencePoints(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 360:
			Rva002F04B0(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 361:
		{
			Coord3D position;
			pAction->getParameter(2)->Rva0034FEE0(&position);
			return;
		}
		case 363:
		{
			Coord3D position;
			pAction->getParameter(2)->Rva0034FEE0(&position);
			return;
		}
		case 366:
			Rva002F0930();
			return;
		case 367:
			Rva002F0950();
			return;
		case 368:
			doPlayMovieInGame(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 369:
			Rva002F0970(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 370:
			Rva002F09E0(pAction->getParameter(0));
			return;
		case 376:
			doSetUnitReference(pAction->getParameter(0)->getString(), (ScriptActionParameter *)pAction->getParameter(1), false);
			return;
		case 377:
			doSetTeamReference(pAction->getParameter(0)->getString(), (ScriptActionParameter *)pAction->getParameter(1), false);
			return;
		case 378:
			doSetUnitReference(pAction->getParameter(0)->getString(), (ScriptActionParameter *)pAction->getParameter(1), true);
			return;
		case 379:
			doSetTeamReference(pAction->getParameter(0)->getString(), (ScriptActionParameter *)pAction->getParameter(1), true);
			return;
		case 462:
			doTeamSetPlayersNearestUnitOfTypeToReference(pAction->getParameter(0)->getString(), pAction->getParameter(1), pAction->getParameter(2)->getString());
			return;
		case 488:
			doSetUnitReferenceToHomeBaseOfPlayer(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 463:
			doGateOpen(*(const AsciiString *)pAction->getParameter(0));
			return;
		case 464:
			doGateClose(*(const AsciiString *)pAction->getParameter(0));
			return;
		case 497:
			doTeamNeedsOpenGate((ScriptActionParameter *)pAction->getParameter(0), (ScriptActionParameter *)pAction->getParameter(1), pAction->getParameter(2)->getInt());
			return;
		case 380:
			doTeamGiveNearestTeamUpgrade002FE270(pAction->getParameter(0));
			return;
		case 402:
			doTeamGiveTeamUpgrade(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 403:
			doTeamUpgrade(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 381:
			doNamedBaseUnpack(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), false);
			return;
		case 492:
			doNamedBaseUnpack(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString(), true);
			return;
		case 383:
			doBuildBaseBuilding(pAction->getParameter(0)->getString(), *(const AsciiString *)pAction->getParameter(1), pAction->getParameter(2)->getString());
			return;
		case 384:
			doBuildBaseBuildingInSlot(pAction->getParameter(0)->getString(), (ScriptActionParameter *)pAction->getParameter(1), *(const AsciiString *)pAction->getParameter(2), pAction->getParameter(3)->getString());
			return;
		case 385:
			Rva002FE590(pAction->getParameter(0)->getString(), pAction->getParameter(1), pAction->getParameter(2)->getString(), pAction->getParameter(3), pAction->getParameter(4)->getString());
			return;
		case 391:
			doTeamMoveToNearestObjectOfKindof(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 392:
			doTeamMoveToNearestObjectOfKindOfOwnedByPlayer(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2));
			return;
		case 393:
			doTeamMoveToNearestObjectOfType(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 394:
			doTeamMoveToNearestObjectOfTypeOwnedByPlayer(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2));
			return;
		case 395:
			doCounterMathCounter(pAction->getParameter(0), pAction->getParameter(1), pAction->getParameter(2));
			return;
		case 396:
			doCounterMathValue(pAction->getParameter(0), pAction->getParameter(1), pAction->getParameter(2));
			return;
		case 397:
			doTeamRecruitUnits(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getString());
			return;
		case 398:
			Rva002F5CA0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getString(), pAction->getParameter(3)->getString());
			return;
		case 534:
			doTeamRecruitUnitsFromTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getString(), pAction->getParameter(3)->getString());
			return;
		case 399:
			doTeamGuardTeam(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 400:
			doTeamGuardNearestKindof(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 401:
			doUnitGuardNearestKindof(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 404:
			doSetPlayerMoneyToCounter(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 405:
			doSetPlayerLightPointsToCounter(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 406:
			doSetUnitExperienceToCounter(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 407:
			doSetPlayerCommandPointsUsedToCounter(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 408:
			doSetPlayerCommandPointsAvailableToCounter(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 409:
			doSetPlayerCommandPointsTotalToCounter(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 410:
			doSetCommandPointsToBuildTeamToCounter(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 411:
			doUnitGuardForFramecount(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt(), true);
			return;
		case 412:
			Rva00302BF0(pAction->getParameter(0), pAction->getParameter(1)->getInt(), 1);
			return;
		case 413:
			doTeamIdleForFramecount(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), true);
			break;
		case 414:
			doTeamIdleForFramecount(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), true);
			return;
		case 387:
			Rva002F0E50(pAction->getParameter(0), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 388:
			Rva002FE7D0(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 418:
			Rva002F0EF0(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 420:
			doSetPlayerKillsOfTypeToCounter(pAction->getParameter(0), pAction->getParameter(1), pAction->getParameter(2));
			return;
		case 421:
			doSetPlayerKillsOfKindOfToCounter(pAction->getParameter(0), pAction->getParameter(1), pAction->getParameter(2));
			return;
		case 422:
			doSetPlayerOwnershipOfTypeCounter(pAction, pAction->getParameter(0), pAction->getParameter(1), pAction->getParameter(2), true);
			return;
		case 521:
			doSetPlayerOwnershipOfTypeCounter(pAction, pAction->getParameter(0), pAction->getParameter(1), pAction->getParameter(2), false);
			return;
		case 508:
			doSetCounterToNumberObjectsPlayerOwnesWithModelCondition(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getString());
			return;
		case 423:
			doTeamSetHealth(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 431:
			Rva002F0E10(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 448:
			Rva002EEA10(pAction->getParameter(0)->getString());
			return;
		case 449:
			Rva002EEA30();
			return;
		case 524:
			Rva002F4080(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal());
			return;
		case 525:
			Rva002F40E0(pAction->getParameter(0)->getString());
			return;
		case 526:
			Rva002EEA50();
			return;
		case 465:
			Rva002FEE90(pAction->getParameter(0), pAction->getParameter(1), pAction->getParameter(2));
			return;
		case 466:
			doDeploySiegeOnWaypoint(*pAction->getParameter(0), *pAction->getParameter(1), *pAction->getParameter(2));
			return;
		case 467:
			doDeploySiegeOnTeam(*pAction->getParameter(0), *pAction->getParameter(1), *pAction->getParameter(2));
			return;
		case 469:
			doTeamToggleCloseRangeWeapon(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 470:
			doNamedToggleCloseRangeWeapon(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 479:
			Rva00303670(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getReal());
			return;
		case 480:
			rva00303910(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString());
			return;
		case 482:
			doTeamSetAutoAbility(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 481:
			doNamedSetAutoAbility(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getString(), pAction->getParameter(2)->getInt());
			return;
		case 483:
			Rva002F0DC0(pAction->getParameter(0)->getInt());
			return;
		case 512:
			Rva002F0DD0(pAction->getParameter(0)->getInt());
			return;
		case 527:
			Rva002F0DF0(pAction->getParameter(0)->getInt());
			return;
		case 489:
			doUpgradeNearestWallRva002FFDB0((ScriptActionParameter *)pAction->getParameter(0), (ScriptActionParameter *)pAction->getParameter(1), (ScriptActionParameter *)pAction->getParameter(2), (ScriptActionParameter *)pAction->getParameter(3), (ScriptActionParameter *)pAction->getParameter(4));
			return;
		case 491:
			doSetRefToNearestTeamOfTypeOwnedByPlayer((ScriptActionParameter *)pAction->getParameter(0), (ScriptActionParameter *)pAction->getParameter(1), (ScriptActionParameter *)pAction->getParameter(2), (ScriptActionParameter *)pAction->getParameter(3));
			return;
		case 493:
			Rva002F0CB0(pAction->getParameter(0));
			return;
		case 495:
			Rva002F0F50();
			return;
		case 499:
			doUnitStandGround((ScriptActionParameter *)pAction->getParameter(0), (ScriptActionParameter *)pAction->getParameter(1));
			return;
		case 500:
			doTeamStandGround((ScriptActionParameter *)pAction->getParameter(0), (ScriptActionParameter *)pAction->getParameter(1));
			return;
		case 501:
			doUnitTeleportToWaypoint(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 502:
			Rva002F7280(pAction->getParameter(0), pAction->getParameter(1)->getString());
			return;
		case 503:
			Rva002F0F60(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 504:
			doSelectObject(pAction->getParameter(0), pAction->getParameter(1));
			return;
		case 505:
			Rva002F10F0();
			return;
		case 506:
			Rva002F7340(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt(), 0);
			return;
		case 511:
			Rva002F1120(pAction->getParameter(0)->getString(), pAction->getParameter(1)->getInt());
			return;
		case 513:
			doTeamAssimilateWithFirstWalkOnArmy(pAction->getParameter(0));
			return;
		case 514:
			doUnitAssimilateWithFirstWalkOnArmy(pAction->getParameter(0));
			return;
		case 515:
			doUnitEnableHouseColor(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 516:
			doTeamEnableHouseColor(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 517:
			Rva002F1150(pAction->getParameter(0)->getInt());
			return;
		case 518:
			doNamedForceEmotion(*(const AsciiString *)pAction->getParameter(0), (EmotionType)pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getReal());
			return;
		case 519:
			doTeamForceEmotion(pAction->getParameter(0), (EmotionType)pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getReal());
			return;
		case 520:
			doPlayerForceEmotion(pAction->getParameter(0), (EmotionType)pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getReal());
			return;
		case 522:
			doUnitGainLevel((ScriptActionParameter *)pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 523:
			doTeamGainLevel(pAction->getParameter(0), pAction->getParameter(1)->getInt());
			return;
		case 530:
			Rva002F1210(pAction->getParameter(0)->getInt());
			return;
		case 531:
			Rva002F1230(pAction->getParameter(0)->getInt());
			return;
		case 532:
			Rva002F1250(pAction->getParameter(0)->getInt());
			return;
		case 533:
			Rva002F1270(pAction->getParameter(0)->getInt());
			return;
		case 535:
			doNamedSetStatus(*(const AsciiString *)pAction->getParameter(0), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt());
			return;
		case 536:
			doTeamChangeObjectStatus(pAction->getParameter(0), pAction->getParameter(1)->getInt(), pAction->getParameter(2)->getInt());
			return;
		case 538:
			Rva002F1290(pAction->getParameter(0)->getString());
			return;
		case 539:
		case 540:
		case 541:
			rva002F7820(pAction->getParameter(0), pAction->getParameter(1), pAction->getActionType());
			return;
		case 542:
			Rva002F12B0(pAction->getParameter(0));
			return;
		default:
			return;
	}
}

// These callees are matched under address-derived names in their own files. Bind the names this
// file calls them by to those bodies.
#pragma comment(linker, "/alternatename:?Rva002ED8C0@ScriptActions@@IAEXXZ=?Gen_002ed8c0@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002ED960@ScriptActions@@IAEXABVAsciiString@@@Z=?playSpeech@Rva002ED960Owner@@QAEXABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?Rva002EDA10@ScriptActions@@IAEXPAVParameter@@H@Z=?bfmeGoGI@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EDA50@ScriptActions@@IAEXMMMMM@Z=?bfmeGoFFA@@YGXPAX0000@Z")
#pragma comment(linker, "/alternatename:?Rva002EDA90@ScriptActions@@IAEXABVAsciiString@@@Z=?bfmeDispatch_002EDA90@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EDAC0@ScriptActions@@IAEXABVAsciiString@@@Z=?bfmeDispatch_002EDAC0@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EDAF0@ScriptActions@@IAEXXZ=?bfmeGoBHD@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002EDD40@ScriptActions@@IAEXMMMM@Z=?rva002EDD40@@YGXMMMM@Z")
#pragma comment(linker, "/alternatename:?Rva002EDDB0@ScriptActions@@IAEXH@Z=?bfmeGo1100A@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EDF10@ScriptActions@@IAEXMMMM@Z=?rva002EDF10@@YGXMMMM@Z")
#pragma comment(linker, "/alternatename:?Rva002EDF70@ScriptActions@@IAEXMMMM@Z=?rva002EDF70@@YGXMMMM@Z")
#pragma comment(linker, "/alternatename:?Rva002EE000@ScriptActions@@IAEXMMMM@Z=?rva002EE000@@YGXMMMM@Z")
#pragma comment(linker, "/alternatename:?Rva002EE060@ScriptActions@@IAEXPAVParameter@@MMMMM@Z=?rva002EE060@ScriptActions@@IAEXABVAsciiString@@MMMMH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE100@ScriptActions@@IAEXABVAsciiString@@0@Z=?bfmeGoEUAa@@YGXHPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EE160@ScriptActions@@IAEXABVAsciiString@@0@Z=?bfmeGo1095A@@YGXHH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE230@ScriptActions@@IAEXABVAsciiString@@H@Z=?bfmeGoEUAb@@YGXHPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EE290@ScriptActions@@IAEXPAVParameter@@H@Z=?bfmeSendRP@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EE2D0@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EE2D0Call11@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE330@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EE330Call@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE390@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EE390Clear295@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE3F0@ScriptActions@@IAEXABVAsciiString@@0@Z=?bfmeIterateAndNotify3F0@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EE450@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EE450Clear294@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE4B0@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EE4B0Set295@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE510@ScriptActions@@IAEXABVAsciiString@@0@Z=?bfmeIterateAndNotify510@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EE570@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EE570Set294@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE5E0@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeLookupAndForward5E0@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EE610@ScriptActions@@IAEXPAVParameter@@MMMABVAsciiString@@@Z=?bfmeLookupAndAction610@@YGXPAX0000@Z")
#pragma comment(linker, "/alternatename:?Rva002EE650@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeLookupAndSend650@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EE720@ScriptActions@@IAEXABVAsciiString@@H@Z=?bfmeCalculateAndStore720@@YGXPAXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EE860@ScriptActions@@IAEXABVAsciiString@@@Z=?Rva002EE860VCall@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002EEA10@ScriptActions@@IAEXABVAsciiString@@@Z=?forward@Rva002EEA10GuardedVCall@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EEA30@ScriptActions@@IAEXXZ=?Rva002EEA30@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002EEA50@ScriptActions@@IAEXXZ=?Rva002EEA50@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002EEA70@ScriptActions@@IAEXABVAsciiString@@0@Z=?bfmeLinkObjectsA70@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EEAF0@ScriptActions@@IAEXPAVParameter@@ABVAsciiString@@@Z=?bfmeAttachSubAF0@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EEB60@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EEB60Call0@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EEBE0@ScriptActions@@IAEXABVAsciiString@@H0@Z=?bfmeNotifyLinkedBE0@@YGXPAX00@Z")
#pragma comment(linker, "/alternatename:?Rva002EECE0@ScriptActions@@IAEXXZ=?rva002eece0@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002EED00@ScriptActions@@IAEXXZ=?rva002eed00@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002EED20@ScriptActions@@IAEX_N0@Z=?bfmeCheckBoolsD20@@YGX_N0@Z")
#pragma comment(linker, "/alternatename:?Rva002EEDA0@ScriptActions@@IAEXABVAsciiString@@@Z=?rva002EEDA0@@YGXABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?Rva002EF110@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EF110AllOrMask@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EF2A0@ScriptActions@@IAEX_N0H@Z=?func002EF2A0@@YGXEEH@Z")
#pragma comment(linker, "/alternatename:?Rva002EF310@ScriptActions@@IAEX_N0@Z=?func002EF310@@YGXDD@Z")
#pragma comment(linker, "/alternatename:?Rva002EF350@ScriptActions@@IAEXPAVParameter@@_N@Z=?bfmeLookupDrawF350@@YGXABVAsciiString@@PAVBfmeArg1158@@@Z")
#pragma comment(linker, "/alternatename:?Rva002EF3A0@ScriptActions@@IAEXPAVParameter@@_N@Z=?bfmeGo1026B@@YGXHD@Z")
#pragma comment(linker, "/alternatename:?Rva002EF3E0@ScriptActions@@IAEXPAVParameter@@_N@Z=?bfmeLookupAndSend3E0@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EF410@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EF410Call1@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EF470@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002EF470Call1@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EF550@ScriptActions@@IAEX_NH@Z=?bfmeGo1146@@YGXDH@Z")
#pragma comment(linker, "/alternatename:?Rva002EF5D0@ScriptActions@@IAEXHH@Z=?bfmeGo1146B@@YGXDH@Z")
#pragma comment(linker, "/alternatename:?Rva002EF6C0@ScriptActions@@IAEXPAVParameter@@_N@Z=?bfmeSetVOJ@@YGXPAXD@Z")
#pragma comment(linker, "/alternatename:?Rva002EF7B0@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeLookupAndSend7B0@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EF7F0@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeLookupAndSend7F0@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EFA10@ScriptActions@@IAEXPAVParameter@@_NM@Z=?doCameraTether@Rva002EFA10Owner@@IAEXABVAsciiString@@_NM@Z")
#pragma comment(linker, "/alternatename:?Rva002EFAD0@ScriptActions@@IAEXMMM@Z=?Rva002EFAD0VCall@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002EFBE0@ScriptActions@@IAEXPAVParameter@@_N@Z=?bfmeLookupAndExecFBE@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EFC30@ScriptActions@@IAEX_N@Z=?bfmeSet_002EFC30@@YGX_N@Z")
#pragma comment(linker, "/alternatename:?Rva002EFCF0@ScriptActions@@IAEXPAVParameter@@H@Z=?bfmeGoAKC@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva002EFD70@ScriptActions@@IAEXH@Z=?bfmeUpdatePosD70@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002EFE20@ScriptActions@@IAEXABVAsciiString@@@Z=?Rva002EFE20Call@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EFE40@ScriptActions@@IAEXABVAsciiString@@@Z=?Rva002EFE40Call@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EFEE0@ScriptActions@@IAEXABVAsciiString@@@Z=?Rva002EFEE0Call@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002EFF00@ScriptActions@@IAEXXZ=?Rva002EFF00@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002EFFA0@ScriptActions@@IAEXABVAsciiString@@H@Z=?bfmeGo1096C@@YGXHH@Z")
#pragma comment(linker, "/alternatename:?Rva002F0020@ScriptActions@@IAEXABVAsciiString@@H@Z=?scriptPlayers002F0020Set@@YGXHH@Z")
#pragma comment(linker, "/alternatename:?Rva002F0260@ScriptActions@@IAEXABVAsciiString@@H@Z=?bfmeGoEUAc@@YGXHPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002F02C0@ScriptActions@@IAEXABVAsciiString@@@Z=?scriptPlayers002F02C0Call@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F0320@ScriptActions@@IAEXABVAsciiString@@0@Z=?bfmeGoEUAd@@YGXHPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002F0380@ScriptActions@@IAEXABVAsciiString@@0@Z=?bfmeGoEUAe@@YGXHPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002F0400@ScriptActions@@IAEXPAVParameter@@ABVAsciiString@@@Z=?bfmeGo1081A@@YGXHH@Z")
#pragma comment(linker, "/alternatename:?Rva002F04B0@ScriptActions@@IAEXPAVParameter@@H@Z=?bfmeApplyIntAsFloat4B0@@YGXPAXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F05D0@ScriptActions@@IAEX_N@Z=?Gen_002f05d0@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002F06C0@ScriptActions@@IAEXXZ=?Rva002F06C0VCall@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002F06E0@ScriptActions@@IAEXABVAsciiString@@H@Z=?bfmeGo1096B@@YGXHH@Z")
#pragma comment(linker, "/alternatename:?Rva002F07A0@ScriptActions@@IAEXABVAsciiString@@M@Z=?scriptPlayers002F07A0Set298@@YGXHH@Z")
#pragma comment(linker, "/alternatename:?Rva002F08C0@ScriptActions@@IAEXH@Z=?set@Rva002F08C0@@QAEXE@Z")
#pragma comment(linker, "/alternatename:?Rva002F0930@ScriptActions@@IAEXXZ=?Rva002F0930@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002F0950@ScriptActions@@IAEXXZ=?invoke@Rva002F0950Caller@@QAEXXZ")
#pragma comment(linker, "/alternatename:?Rva002F0970@ScriptActions@@IAEXPAVParameter@@0@Z=?d_002f0970@@YGXABVAsciiString@@0@Z")
#pragma comment(linker, "/alternatename:?Rva002F09E0@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeLookupAndRun9E0@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002F0CB0@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeGo982B@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F0DC0@ScriptActions@@IAEX_N@Z=?Gen_002f0dc0@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002F0DD0@ScriptActions@@IAEX_N@Z=?bfmeSetFlag@@YGXE@Z")
#pragma comment(linker, "/alternatename:?Rva002F0DF0@ScriptActions@@IAEX_N@Z=?Rva002F0DF0Store@@YGXE@Z")
#pragma comment(linker, "/alternatename:?Rva002F0E10@ScriptActions@@IAEXPAVParameter@@0@Z=?bfmeLookupAndActionE10@@YGXPAXPAUBfmeInfoE10@@@Z")
#pragma comment(linker, "/alternatename:?Rva002F0E50@ScriptActions@@IAEXPAVParameter@@ABVAsciiString@@_N@Z=?bfmeGo1096D@@YGXHHD@Z")
#pragma comment(linker, "/alternatename:?Rva002F0EF0@ScriptActions@@IAEXABVAsciiString@@_N@Z=?bfmeGo1096A@@YGXHD@Z")
#pragma comment(linker, "/alternatename:?Rva002F0F50@ScriptActions@@IAEXXZ=?Gen_002f0f50@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002F0F60@ScriptActions@@IAEXPAVParameter@@0@Z=?scriptPlayers002F0F60Apply@@YGXPAURva002F0F60Script@@H@Z")
#pragma comment(linker, "/alternatename:?Rva002F10F0@ScriptActions@@IAEXXZ=?bfmeGoEGEa@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002F1120@ScriptActions@@IAEXABVAsciiString@@H@Z=?bfmeSend112@@YGXPAXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F1150@ScriptActions@@IAEX_N@Z=?func002F1150@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F1210@ScriptActions@@IAEXH@Z=?bfmeGoDFD@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F1230@ScriptActions@@IAEXH@Z=?bfmeGoDFE@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F1250@ScriptActions@@IAEXH@Z=?bfmeGoBMF@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F1270@ScriptActions@@IAEXH@Z=?bfmeGoDFF@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva002F1290@ScriptActions@@IAEXABVAsciiString@@@Z=?bfmeForward_002F1290@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva002F12B0@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeLookupAndForward2B0@@YGXPAUBfmeArg2B0@@@Z")
#pragma comment(linker, "/alternatename:?Rva002F1520@ScriptActions@@IAEXXZ=?resetAll@BfmeThing152@@QAEXXZ")
#pragma comment(linker, "/alternatename:?Rva002F2440@ScriptActions@@IAEXABVAsciiString@@0_N@Z=?doTeamCall2440@ScriptActions@@IAEXABVAsciiString@@PAX1@Z")
#pragma comment(linker, "/alternatename:?Rva002F4080@ScriptActions@@IAEXABVAsciiString@@M@Z=?d_002f4080@@YGXABVAsciiString@@PAX@Z")
#pragma comment(linker, "/alternatename:?Rva002F40E0@ScriptActions@@IAEXABVAsciiString@@@Z=?d_002f40e0@@YGXABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?Rva002F4310@ScriptActions@@IAEXABVAsciiString@@_N@Z=?doTeamSetFlagPair@ScriptActions@@IAEXABVAsciiString@@D@Z")
#pragma comment(linker, "/alternatename:?Rva002F44E0@ScriptActions@@IAEXABVAsciiString@@_N1H0H@Z=?execute@Rva002F44E0AudioPushMusicAction@@QAEXABVAsciiString@@_N1H0H@Z")
#pragma comment(linker, "/alternatename:?Rva002F5100@ScriptActions@@IAEXABVAsciiString@@_N@Z=?d_002f5100@ScriptActions@@IAEXABVAsciiString@@_N@Z")
#pragma comment(linker, "/alternatename:?Rva002F51D0@ScriptActions@@IAEXABVAsciiString@@MMM@Z=?d_002f51d0@@YGXABVAsciiString@@PAX11@Z")
#pragma comment(linker, "/alternatename:?Rva002F5230@ScriptActions@@IAEXABVAsciiString@@H@Z=?d_002f5230@@YGXABVAsciiString@@PAX@Z")
#pragma comment(linker, "/alternatename:?Rva002F5CA0@ScriptActions@@IAEXABVAsciiString@@H00@Z=?d_002f5ca0@@YGXABVAsciiString@@H00@Z")
#pragma comment(linker, "/alternatename:?Rva002F7340@ScriptActions@@IAEXABVAsciiString@@_NH@Z=?applyAreaState@Rva002F73B0Owner@@QAEXABVAsciiString@@_N1@Z")
#pragma comment(linker, "/alternatename:?_bfme_doVictoryAndEndGame@ScriptActions@@IAEXXZ=?bfmeGo1019F@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva002F8FD0@ScriptActions@@QAEXABVAsciiString@@00PAUCoord3D@@M@Z=?createObject@Rva002F8FD0ScriptActions@@QAEXABVAsciiString@@00PAUCoord3D@@M@Z")
#pragma comment(linker, "/alternatename:?Rva002F9FF0@ScriptActions@@IAEXPAVParameter@@ABVAsciiString@@@Z=?method@Rva002F9FF0@@IAEXABVAsciiString@@0@Z")
#pragma comment(linker, "/alternatename:?Rva002FA7C0@ScriptActions@@IAEXPAVParameter@@ABVAsciiString@@@Z=?apply@Rva002FA7C0ScriptActionOwner@@IAEXABVAsciiString@@0@Z")
#pragma comment(linker, "/alternatename:?Rva002FB4F0@ScriptActions@@IAEXABVAsciiString@@0@Z=?apply@TeamCommandQuery002FB4F0@@QAEXABVAsciiString@@0@Z")
#pragma comment(linker, "/alternatename:?Rva002FB8D0@ScriptActions@@IAEXABVAsciiString@@0H@Z=?apply@TeamCommandQuery002FB8D0@@QAEXABVAsciiString@@0H@Z")
#pragma comment(linker, "/alternatename:?Rva002FBC90@ScriptActions@@IAEXABVAsciiString@@0@Z=?apply@TeamCommandQuery002FBC90@@QAEXABVAsciiString@@0@Z")
#pragma comment(linker, "/alternatename:?Rva002FC050@ScriptActions@@IAEXABVAsciiString@@0H@Z=?apply@TeamCommandQuery002FC050@@QAEXABVAsciiString@@0H@Z")
#pragma comment(linker, "/alternatename:?Rva002FE590@ScriptActions@@IAEXABVAsciiString@@PAVParameter@@010@Z=?apply@Rva002FE590ScriptActions@@QAEXABVAsciiString@@PAURva002FE590Parameter@@000@Z")
#pragma comment(linker, "/alternatename:?Rva002FE7D0@ScriptActions@@IAEXPAVParameter@@_N@Z=?bfmeGo1097A@@YGXHD@Z")
#pragma comment(linker, "/alternatename:?Rva002FEE90@ScriptActions@@IAEXPAVParameter@@00@Z=?apply@Rva002FEE90ScriptActions@@QAEXABVAsciiString@@PAURva002FEE90Parameter@@1@Z")
#pragma comment(linker, "/alternatename:?Rva00301A10@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeGo1027A@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva00301D70@ScriptActions@@IAEXPAVParameter@@0@Z=?bfmeGoAKD@@YGXPAX0@Z")
#pragma comment(linker, "/alternatename:?Rva00301E90@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeGoFFC@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva00302870@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeResetRQ@@YGXPAX@Z")
#pragma comment(linker, "/alternatename:?Rva00302A30@ScriptActions@@IAEXPAVParameter@@@Z=?bfmeGo1027B@@YGXH@Z")
#pragma comment(linker, "/alternatename:?Rva00302BF0@ScriptActions@@IAEXPAVParameter@@HH@Z=?bfmeGo1085B@@YGXHHD@Z")
#pragma comment(linker, "/alternatename:?Rva0034FEE0@Parameter@@QBEXPAUCoord3D@@@Z=?bfmeReadYG@BfmeThingYG@@QBEXPAUBfmeVecYG@@@Z")
#pragma comment(linker, "/alternatename:?Rva004304A0@GameClient@@QAEXVAsciiString@@@Z=?bfmeSetLabelDF@BfmeHostDF@@QAEXVUnicodeString@@@Z")
