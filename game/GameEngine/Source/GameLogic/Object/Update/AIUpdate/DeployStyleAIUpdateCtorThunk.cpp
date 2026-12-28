// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DeployStyleAIUpdate module ctor.
//
// AnimalAIUpdate's base (ILT 0x000292A3) and five novtable interface bases. The
// object at +0x340 is a member rather than a base: retail loads its address
// before the vtbl writes but calls its constructor after them, which is where
// member initialisation runs.
//
// The thirteen zero stores that follow are in retail's order, which is neither
// declaration nor address order. They sit behind a call, so they do not float
// above the vtbl group.

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?attackTarget@AIUpdateTargetDispatch@@QAEXPAVThing@@HH@Z" )() throw( ... );
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0027F220False@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F230False@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F240False@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F250False@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?update@DeployStyleAIUpdate@@UAE?AW4UpdateSleepTime@@XZ" )() throw( ... );
extern "C" void __identifier( "?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );
extern "C" void __identifier( "??_GGen_dtor_002b55d0@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?loadPostProcess@AIUpdateInterface@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002B5500Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002B5250@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@DeployStyleAIUpdate@@CAPAVMemoryPool@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBQ@BfmeThingBQ@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0026e920@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0027F490Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?privateMoveToPosition@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand01@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand3F@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeStartESR@BfmeHostESR@@QAEXPAVBfmeAESR@@H@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand1C@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand1D@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand1E@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand37@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand38@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateIdle@AIUpdateInterface@@MAEXW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand1B@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateFollowWaypointPath@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateFollowWaypointPathAsTeam@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateFollowWaypointPathExact@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateFollowWaypointPathAsTeamExact@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateFollowPath@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@W4CommandSourceType@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeFollowPath36@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@HH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeFollowPath3D@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@HH@Z" )() throw( ... );
extern "C" void __identifier( "?privateFollowPathAppend@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?slot30@Rva00278D50@@QAEXPAVObject@@HW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand39@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva0026F790@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva0026F7A0@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?slot34@Rva00278F20@@QAEXPAVObject@@HW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateAttackObject@AIUpdateInterface@@MAEXPAVObject@@HW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateAttackPosition@AIUpdateInterface@@MAEXPBVCoord3D@@HW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateAttackMoveToPosition@AIUpdateInterface@@MAEXPBUCoord3D@@HW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateAttackFollowWaypointPath@AIUpdateInterface@@MAEXPBVWaypoint@@H_NW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateHunt@AIUpdateInterface@@MAEXW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva0026F7B0@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva0026F7C0@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?privateGetHealed@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1026A@BfmeA1026@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?privateEnter@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoII@BfmeThingII@@QAEXPAXH@Z" )() throw( ... );
extern "C" void __identifier( "?privateMoveToObject@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateDock@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCTA@BfmeThingCTA@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?privateExitInstantly@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoFH@BfmeThingFH@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeNotify@Gen_0027DE90@@QAEXPAXH@Z" )() throw( ... );
extern "C" void __identifier( "?privateGoProne@AIUpdateInterface@@MAEXPBVDamageInfo@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateGetRepaired@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva00279230@AIUpdateInterface@@QAEXPBUCoord3D@@W4GuardMode@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateGuardObject@AIUpdateInterface@@MAEXPAVObject@@W4GuardMode@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateGuardPosition@AIUpdateInterface@@MAEXPBUCoord3D@@W4GuardMode@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateGuardRetaliate@AIUpdateInterface@@MAEXPAVObject@@PBUCoord3D@@HW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateGuardAreaFromPosition@AIUpdateInterface@@MAEXPBVPolygonTrigger@@W4GuardMode@@W4CommandSourceType@@PBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateFaceObject@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCTC@BfmeThingCTC@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand25@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateCombatDrop@AIUpdateInterface@@MAEXPAVObject@@ABUCoord3D@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateCommandButton@AIUpdateInterface@@MAEXPBVCommandButton@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateCommandButtonPosition@AIUpdateInterface@@MAEXPBVCommandButton@@PBUCoord3D@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?privateCommandButtonObject@AIUpdateInterface@@MAEXPBVCommandButton@@PAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCSG@BfmeThingCSG@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCSA@BfmeThingCSA@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCSH@BfmeThingCSH@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCSD@BfmeThingCSD@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?doAction@BfmeThing1A6@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?privateMoveAwayFromUnit@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePrivateCommand31@AIUpdateInterface@@IAEXPAVObject@@W4CommandSourceType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCSE@BfmeThingCSE@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCA@BfmeThingCA@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCSF@BfmeThingCSF@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0027F1D0False@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAskBC@BfmeThingBC@@QAEEXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F280Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F260Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0027f2c0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F270Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0027f290@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F2B0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?b_0027f2a0@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0027f2e0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F2D0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F300Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F2F0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?joinTeam@AIUpdateInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?call@Rva0027F310@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?call@Rva0027F330@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0027f350@@QAEHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0027f360@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F370True@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F380Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBEE@BfmeThingBEE@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDTB@BfmeThingDTA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeCurrentWeaponTemplateFlag4@AIUpdateInterface@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?forward@Rva0026F5E0VCall@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDTC@BfmeThingDTA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDTD@BfmeThingDTA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDTA@BfmeThingDTA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?doUpdate@BfmeThing7F0@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0027F390Owner@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0027f3a0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0027F3B0Owner@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0027f3c0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setFieldOfView@W3DView@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0027F3E0Owner@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva0027F3F0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0027F410Owner@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?updateBlock@FlatHeightMapRenderObjClass@@UAEHHHHHPAVWorldHeightMap@@PAV?$RefMultiListIterator@VRenderObjClass@@@@@Z" )() throw( ... );
extern "C" void __identifier( "?getEnterTarget@AIUpdateInterface@@UAEPAVObject@@XZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva0027F440Ret8@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0027f450@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?reset@Rva0026F390@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSetTriple@Gen_0026F3C0@@QAEXPBVBfmeVecXA@@@Z" )() throw( ... );
extern "C" void __identifier( "?setLocomotorGoalPositionExplicit@AIUpdateInterface@@UAEXABUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva0026F460@@QAEXPBUCoord3D@@H@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0026F570@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0026F590@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?isDoingGroundMovement@AIUpdateInterface@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoEGFc@BfmeThingEGF@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002712D0@AIUpdateInterface@@UAEXPBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?doPathfind@AIUpdateInterface@@QAEXPAVPathfindServicesInterface@@@Z" )() throw( ... );
extern "C" void __identifier( "?chooseLocomotorSet@AIUpdateInterface@@UAE_NW4LocomotorSetType@@@Z" )() throw( ... );
extern "C" void __identifier( "?getLastCommandSource@AIUpdateInterface@@UBE?AW4CommandSourceType@@XZ" )() throw( ... );
extern "C" void __identifier( "?notifyVictimIsDead@AIUpdateInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeClearModelConditions@AIUpdateInterface@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0027F480True@@YAEXZ" )() throw( ... );
extern "C" void __identifier( "?isAllowedToRespondToAiCommands@AIUpdateInterface@@MBE_NPBUAICommandParms@@@Z" )() throw( ... );
extern "C" void __identifier( "?doLocomotor@AIUpdateInterface@@MAE?AW4UpdateSleepTime@@XZ" )() throw( ... );
extern "C" void __identifier( "?makeStateMachine@AIUpdateInterface@@MAEPAVAIStateMachine@@XZ" )() throw( ... );
extern "C" void __identifier( "?getTreatAsAircraftForLocoDistToGoal@AIUpdateInterface@@MBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva0027ACF0MoodTargetCheck@AIUpdateInterface@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?friend_notifyStateMachineChanged@AIUpdateInterface@@UAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor() = 0;

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
public:
	BFME_TABLE_BASE
	virtual void behaviorModuleSlot01() = 0;
	virtual void behaviorModuleSlot02() = 0;
	virtual void behaviorModuleSlot03() = 0;
	virtual void behaviorModuleSlot04() = 0;
	virtual void behaviorModuleSlot05() = 0;
	virtual void behaviorModuleSlot06() = 0;
	virtual void behaviorModuleSlot07() = 0;
	virtual void behaviorModuleSlot08() = 0;
	virtual void behaviorModuleSlot09() = 0;
	virtual void behaviorModuleSlot10() = 0;
	virtual void behaviorModuleSlot11() = 0;
	virtual void behaviorModuleSlot12() = 0;
	virtual void behaviorModuleSlot13() = 0;
	virtual void behaviorModuleSlot14() = 0;
	virtual void behaviorModuleSlot15() = 0;
	virtual void behaviorModuleSlot16() = 0;
	virtual void behaviorModuleSlot17() = 0;
	virtual void behaviorModuleSlot18() = 0;
	virtual void behaviorModuleSlot19() = 0;
	virtual void behaviorModuleSlot20() = 0;
	virtual void behaviorModuleSlot21() = 0;
	virtual void behaviorModuleSlot22() = 0;
	virtual void behaviorModuleSlot23() = 0;
	virtual void behaviorModuleSlot24() = 0;
	virtual void behaviorModuleSlot25() = 0;
	virtual void behaviorModuleSlot26() = 0;
	virtual void behaviorModuleSlot27() = 0;
	virtual void behaviorModuleSlot28() = 0;
	virtual void behaviorModuleSlot29() = 0;
	virtual void behaviorModuleSlot30() = 0;
	virtual void behaviorModuleSlot31() = 0;
	virtual void behaviorModuleSlot32() = 0;
	virtual void behaviorModuleSlot33() = 0;
	virtual void behaviorModuleSlot34() = 0;
	virtual void behaviorModuleSlot35() = 0;
	virtual void behaviorModuleSlot36() = 0;
	virtual void behaviorModuleSlot37() = 0;
	virtual void behaviorModuleSlot38() = 0;
	virtual void behaviorModuleSlot39() = 0;
	virtual void behaviorModuleSlot40() = 0;
	virtual void behaviorModuleSlot41() = 0;
	virtual void behaviorModuleSlot42() = 0;
	virtual void behaviorModuleSlot43() = 0;
	virtual void behaviorModuleSlot44() = 0;
	virtual void behaviorModuleSlot45() = 0;
	virtual void behaviorModuleSlot46() = 0;
	virtual void behaviorModuleSlot47() = 0;
	virtual void behaviorModuleSlot48() = 0;
	virtual void behaviorModuleSlot49() = 0;
	virtual void behaviorModuleSlot50() = 0;
	virtual void behaviorModuleSlot51() = 0;
	virtual void behaviorModuleSlot52() = 0;
	virtual void behaviorModuleSlot53() = 0;
	virtual void behaviorModuleSlot54() = 0;
	virtual void behaviorModuleSlot55() = 0;
	virtual void behaviorModuleSlot56() = 0;
	virtual void behaviorModuleSlot57() = 0;
	virtual void behaviorModuleSlot58() = 0;
	virtual void behaviorModuleSlot59() = 0;
	virtual void behaviorModuleSlot60() = 0;
	virtual void behaviorModuleSlot61() = 0;
	virtual void behaviorModuleSlot62() = 0;
	virtual void behaviorModuleSlot63() = 0;
	virtual void behaviorModuleSlot64() = 0;
	virtual void behaviorModuleSlot65() = 0;
	virtual void behaviorModuleSlot66() = 0;
	virtual void behaviorModuleSlot67() = 0;
	virtual void behaviorModuleSlot68() = 0;
	virtual void behaviorModuleSlot69() = 0;
	virtual void behaviorModuleSlot70() = 0;
	virtual void behaviorModuleSlot71() = 0;
	virtual void behaviorModuleSlot72() = 0;
	virtual void behaviorModuleSlot73() = 0;
	virtual void behaviorModuleSlot74() = 0;
	virtual void behaviorModuleSlot75() = 0;
	virtual void behaviorModuleSlot76() = 0;
	virtual void behaviorModuleSlot77() = 0;
	virtual void behaviorModuleSlot78() = 0;
	virtual void behaviorModuleSlot79() = 0;
	virtual void behaviorModuleSlot80() = 0;
	virtual void behaviorModuleSlot81() = 0;
	virtual void behaviorModuleSlot82() = 0;
	virtual void behaviorModuleSlot83() = 0;
	virtual void behaviorModuleSlot84() = 0;
	virtual void behaviorModuleSlot85() = 0;
	virtual void behaviorModuleSlot86() = 0;
	virtual void behaviorModuleSlot87() = 0;
	virtual void behaviorModuleSlot88() = 0;
	virtual void behaviorModuleSlot89() = 0;
	virtual void behaviorModuleSlot90() = 0;
	virtual void behaviorModuleSlot91() = 0;
	virtual void behaviorModuleSlot92() = 0;
	virtual void behaviorModuleSlot93() = 0;
	virtual void behaviorModuleSlot94() = 0;
	virtual void behaviorModuleSlot95() = 0;
	virtual void behaviorModuleSlot96() = 0;
	virtual void behaviorModuleSlot97() = 0;
	virtual void behaviorModuleSlot98() = 0;
	virtual void behaviorModuleSlot99() = 0;
	virtual void behaviorModuleSlot100() = 0;
	virtual void behaviorModuleSlot101() = 0;
	virtual void behaviorModuleSlot102() = 0;
	virtual void behaviorModuleSlot103() = 0;
	virtual void behaviorModuleSlot104() = 0;
	virtual void behaviorModuleSlot105() = 0;
	virtual void behaviorModuleSlot106() = 0;
	virtual void behaviorModuleSlot107() = 0;
	virtual void behaviorModuleSlot108() = 0;
	virtual void behaviorModuleSlot109() = 0;
	virtual void behaviorModuleSlot110() = 0;
	virtual void behaviorModuleSlot111() = 0;
	virtual void behaviorModuleSlot112() = 0;
	virtual void behaviorModuleSlot113() = 0;
	virtual void behaviorModuleSlot114() = 0;
	virtual void behaviorModuleSlot115() = 0;
	virtual void behaviorModuleSlot116() = 0;
	virtual void behaviorModuleSlot117() = 0;
	virtual void behaviorModuleSlot118() = 0;
	virtual void behaviorModuleSlot119() = 0;
	virtual void behaviorModuleSlot120() = 0;
	virtual void behaviorModuleSlot121() = 0;
	virtual void behaviorModuleSlot122() = 0;
	virtual void behaviorModuleSlot123() = 0;
	virtual void behaviorModuleSlot124() = 0;
	virtual void behaviorModuleSlot125() = 0;
	virtual void behaviorModuleSlot126() = 0;
	virtual void behaviorModuleSlot127() = 0;
	virtual void behaviorModuleSlot128() = 0;
	virtual void behaviorModuleSlot129() = 0;
	virtual void behaviorModuleSlot130() = 0;
	virtual void behaviorModuleSlot131() = 0;
	virtual void behaviorModuleSlot132() = 0;
	virtual void behaviorModuleSlot133() = 0;
	virtual void behaviorModuleSlot134() = 0;
	virtual void behaviorModuleSlot135() = 0;
	virtual void behaviorModuleSlot136() = 0;
	virtual void behaviorModuleSlot137() = 0;
};

class __declspec(novtable) DeployStyleAIUpdateIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef DeployStyleAIUpdateIface1 BehaviorModuleInterface;

class __declspec(novtable) DeployStyleAIUpdateIface2
{
public:
	virtual void deployStyleIface2Anchor() = 0;

	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
public:
	BFME_TABLE_BASE
	virtual void deployStyleAIUpdateIface2Slot01() = 0;
};

class __declspec(novtable) DeployStyleAIUpdateIface3
{
public:
	virtual void deployStyleIface3Anchor();
};

class __declspec(novtable) DeployStyleAIUpdateIface4
{
public:
	virtual void deployStyleIface4Anchor() = 0;

	unsigned char m_unreconstructed_28[0x318];	///< retail this+0x28 .. +0x340
public:
	BFME_TABLE_BASE
	virtual void deployStyleAIUpdateIface4Slot01() = 0;
	virtual void deployStyleAIUpdateIface4Slot02() = 0;
	virtual void deployStyleAIUpdateIface4Slot03() = 0;
	virtual void deployStyleAIUpdateIface4Slot04() = 0;
	virtual void deployStyleAIUpdateIface4Slot05() = 0;
};

class DeployStyleAIUpdateMember
{
public:
	DeployStyleAIUpdateMember();				///< ILT 0x0001A9B0

	unsigned char m_unreconstructed_00[0xA0];	///< retail this+0x340 .. +0x3E0
};

class DeployStyleAIUpdateBase : public BehaviorModule
{
public:
	DeployStyleAIUpdateBase(Thing *thing, const ModuleData *moduleData);
};

class DeployStyleAIUpdate : public DeployStyleAIUpdateBase,
	public DeployStyleAIUpdateIface1,
	public DeployStyleAIUpdateIface2,
	public DeployStyleAIUpdateIface3,
	public DeployStyleAIUpdateIface4
{
public:
	DeployStyleAIUpdate(Thing *thing, const ModuleData *moduleData);

protected:
	DeployStyleAIUpdateMember m_340;			///< retail this+0x340

	bool m_hasOutsideCommand;
	unsigned int m_state;
	unsigned int m_frameToWakeForDeploy;
	unsigned int m_designatedTargetID;
	unsigned int m_attackObjectID;
	unsigned int m_3f4;
	unsigned int m_3f8;
	unsigned int m_3fc;
	bool m_isAttackMultiple;
	bool m_isAttackObject;
	bool m_isAttackPosition;
	bool m_isGuardingPosition;
	bool m_overriddenAttack;
public:
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_0027f1f0@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?get@Rva0027F1E0Owner@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GGen_dtor_002b55d0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot01, BehaviorModule, "?loadPostProcess@AIUpdateInterface@@MAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva002B5500Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?bfmeSeed@Gen_002B5250@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot04, BehaviorModule, "?getClassMemoryPool@DeployStyleAIUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot05, BehaviorModule, "?bfmeGoBQ@BfmeThingBQ@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot08, BehaviorModule, "?m@Gen_0026e920@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot10, BehaviorModule, "?Rva0027F490Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot11, BehaviorModule, "?privateMoveToPosition@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot12, BehaviorModule, "?bfmePrivateCommand01@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot13, BehaviorModule, "?bfmePrivateCommand3F@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot14, BehaviorModule, "?bfmeStartESR@BfmeHostESR@@QAEXPAVBfmeAESR@@H@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot15, BehaviorModule, "?bfmePrivateCommand1C@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot16, BehaviorModule, "?bfmePrivateCommand1D@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot17, BehaviorModule, "?bfmePrivateCommand1E@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot18, BehaviorModule, "?bfmePrivateCommand37@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot19, BehaviorModule, "?bfmePrivateCommand38@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot20, BehaviorModule, "?privateIdle@AIUpdateInterface@@MAEXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot21, BehaviorModule, "?bfmePrivateCommand1B@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot22, BehaviorModule, "?privateFollowWaypointPath@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot23, BehaviorModule, "?privateFollowWaypointPathAsTeam@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot24, BehaviorModule, "?privateFollowWaypointPathExact@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot25, BehaviorModule, "?privateFollowWaypointPathAsTeamExact@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot26, BehaviorModule, "?privateFollowPath@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@W4CommandSourceType@@_N@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot27, BehaviorModule, "?bfmeFollowPath36@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@HH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot28, BehaviorModule, "?bfmeFollowPath3D@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@HH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot29, BehaviorModule, "?privateFollowPathAppend@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot30, BehaviorModule, "?slot30@Rva00278D50@@QAEXPAVObject@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot31, BehaviorModule, "?bfmePrivateCommand39@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot32, BehaviorModule, "?noop@Rva0026F790@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot33, BehaviorModule, "?noop@Rva0026F7A0@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot34, BehaviorModule, "?slot34@Rva00278F20@@QAEXPAVObject@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot35, BehaviorModule, "?privateAttackObject@AIUpdateInterface@@MAEXPAVObject@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot36, BehaviorModule, "?privateAttackPosition@AIUpdateInterface@@MAEXPBVCoord3D@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot37, BehaviorModule, "?privateAttackMoveToPosition@AIUpdateInterface@@MAEXPBUCoord3D@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot38, BehaviorModule, "?privateAttackFollowWaypointPath@AIUpdateInterface@@MAEXPBVWaypoint@@H_NW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot39, BehaviorModule, "?privateHunt@AIUpdateInterface@@MAEXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot40, BehaviorModule, "?noop@Rva0026F7B0@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot41, BehaviorModule, "?noop@Rva0026F7C0@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot42, BehaviorModule, "?privateGetHealed@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot43, BehaviorModule, "?bfmeGo1026A@BfmeA1026@@QAEXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot44, BehaviorModule, "?privateEnter@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot45, BehaviorModule, "?bfmeGoII@BfmeThingII@@QAEXPAXH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot46, BehaviorModule, "?privateMoveToObject@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot47, BehaviorModule, "?privateDock@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot48, BehaviorModule, "?bfmeGoCTA@BfmeThingCTA@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot49, BehaviorModule, "?privateExitInstantly@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot50, BehaviorModule, "?bfmeGoFH@BfmeThingFH@@QAEXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot51, BehaviorModule, "?bfmeNotify@Gen_0027DE90@@QAEXPAXH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot52, BehaviorModule, "?privateGoProne@AIUpdateInterface@@MAEXPBVDamageInfo@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot53, BehaviorModule, "?privateGetRepaired@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot54, BehaviorModule, "?rva00279230@AIUpdateInterface@@QAEXPBUCoord3D@@W4GuardMode@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot55, BehaviorModule, "?privateGuardObject@AIUpdateInterface@@MAEXPAVObject@@W4GuardMode@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot56, BehaviorModule, "?privateGuardPosition@AIUpdateInterface@@MAEXPBUCoord3D@@W4GuardMode@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot57, BehaviorModule, "?privateGuardRetaliate@AIUpdateInterface@@MAEXPAVObject@@PBUCoord3D@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot58, BehaviorModule, "?privateGuardAreaFromPosition@AIUpdateInterface@@MAEXPBVPolygonTrigger@@W4GuardMode@@W4CommandSourceType@@PBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot59, BehaviorModule, "?privateFaceObject@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot60, BehaviorModule, "?bfmeGoCTC@BfmeThingCTC@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot61, BehaviorModule, "?bfmePrivateCommand25@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot62, BehaviorModule, "?privateCombatDrop@AIUpdateInterface@@MAEXPAVObject@@ABUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot63, BehaviorModule, "?privateCommandButton@AIUpdateInterface@@MAEXPBVCommandButton@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot64, BehaviorModule, "?privateCommandButtonPosition@AIUpdateInterface@@MAEXPBVCommandButton@@PBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot65, BehaviorModule, "?privateCommandButtonObject@AIUpdateInterface@@MAEXPBVCommandButton@@PAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot66, BehaviorModule, "?bfmeGoCSG@BfmeThingCSG@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot67, BehaviorModule, "?bfmeGoCSA@BfmeThingCSA@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot68, BehaviorModule, "?bfmeGoCSH@BfmeThingCSH@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot69, BehaviorModule, "?bfmeGoCSD@BfmeThingCSD@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot70, BehaviorModule, "?doAction@BfmeThing1A6@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot71, BehaviorModule, "?privateMoveAwayFromUnit@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot72, BehaviorModule, "?bfmePrivateCommand31@AIUpdateInterface@@IAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot73, BehaviorModule, "?bfmeGoCSE@BfmeThingCSE@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot74, BehaviorModule, "?bfmeGoCA@BfmeThingCA@@QAEXH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot75, BehaviorModule, "?bfmeGoCSF@BfmeThingCSF@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot76, BehaviorModule, "?Rva0027F1D0False@@YA_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot77, BehaviorModule, "?bfmeAskBC@BfmeThingBC@@QAEEXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot78, BehaviorModule, "?Rva0027F280Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot79, BehaviorModule, "?Rva0027F260Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot80, BehaviorModule, "?m@Gen_0027f2c0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot81, BehaviorModule, "?Rva0027F270Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot82, BehaviorModule, "?m@Gen_0027f290@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot83, BehaviorModule, "?Rva0027F2B0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot84, BehaviorModule, "?b_0027f2a0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot85, BehaviorModule, "?m@Gen_0027f2e0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot86, BehaviorModule, "?Rva0027F2D0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot87, BehaviorModule, "?Rva0027F300Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot88, BehaviorModule, "?Rva0027F2F0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot89, BehaviorModule, "?joinTeam@AIUpdateInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot90, BehaviorModule, "?call@Rva0027F310@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot91, BehaviorModule, "?call@Rva0027F330@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot92, BehaviorModule, "?m@Gen_0027f350@@QAEHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot93, BehaviorModule, "?m@Gen_0027f360@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot94, BehaviorModule, "?Rva0027F370True@@YA_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot95, BehaviorModule, "?Rva0027F380Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot96, BehaviorModule, "?bfmeGoBEE@BfmeThingBEE@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot97, BehaviorModule, "?bfmeGoDTB@BfmeThingDTA@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot98, BehaviorModule, "?bfmeCurrentWeaponTemplateFlag4@AIUpdateInterface@@UBE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot99, BehaviorModule, "?forward@Rva0026F5E0VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot100, BehaviorModule, "?bfmeGoDTC@BfmeThingDTA@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot101, BehaviorModule, "?bfmeGoDTD@BfmeThingDTA@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot102, BehaviorModule, "?bfmeGoDTA@BfmeThingDTA@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot103, BehaviorModule, "?doUpdate@BfmeThing7F0@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot104, BehaviorModule, "?get@Rva0027F390Owner@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot105, BehaviorModule, "?m@Gen_0027f3a0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot106, BehaviorModule, "?get@Rva0027F3B0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot107, BehaviorModule, "?m@Gen_0027f3c0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot108, BehaviorModule, "?setFieldOfView@W3DView@@UAEXM@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot109, BehaviorModule, "?get@Rva0027F3E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot110, BehaviorModule, "?run@Rva0027F3F0@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot111, BehaviorModule, "?get@Rva0027F410Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot112, BehaviorModule, "?updateBlock@FlatHeightMapRenderObjClass@@UAEHHHHHPAVWorldHeightMap@@PAV?$RefMultiListIterator@VRenderObjClass@@@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot113, BehaviorModule, "?getEnterTarget@AIUpdateInterface@@UAEPAVObject@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot114, BehaviorModule, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot115, BehaviorModule, "?run@Rva0027F440Ret8@@QAEXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot116, BehaviorModule, "?m@Gen_0027f450@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot117, BehaviorModule, "?reset@Rva0026F390@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot118, BehaviorModule, "?bfmeSetTriple@Gen_0026F3C0@@QAEXPBVBfmeVecXA@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot119, BehaviorModule, "?setLocomotorGoalPositionExplicit@AIUpdateInterface@@UAEXABUCoord3D@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot120, BehaviorModule, "?method@Rva0026F460@@QAEXPBUCoord3D@@H@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot121, BehaviorModule, "?set@Rva0026F570@@QAEXH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot122, BehaviorModule, "?set@Rva0026F590@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot123, BehaviorModule, "?isDoingGroundMovement@AIUpdateInterface@@UBE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot124, BehaviorModule, "?bfmeGoEGFc@BfmeThingEGF@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot125, BehaviorModule, "?Rva002712D0@AIUpdateInterface@@UAEXPBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot126, BehaviorModule, "?doPathfind@AIUpdateInterface@@QAEXPAVPathfindServicesInterface@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot127, BehaviorModule, "?chooseLocomotorSet@AIUpdateInterface@@UAE_NW4LocomotorSetType@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot128, BehaviorModule, "?getLastCommandSource@AIUpdateInterface@@UBE?AW4CommandSourceType@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot129, BehaviorModule, "?notifyVictimIsDead@AIUpdateInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot130, BehaviorModule, "?bfmeClearModelConditions@AIUpdateInterface@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot131, BehaviorModule, "?Rva0027F480True@@YAEXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot132, BehaviorModule, "?isAllowedToRespondToAiCommands@AIUpdateInterface@@MBE_NPBUAICommandParms@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot133, BehaviorModule, "?doLocomotor@AIUpdateInterface@@MAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot134, BehaviorModule, "?makeStateMachine@AIUpdateInterface@@MAEPAVAIStateMachine@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot135, BehaviorModule, "?getTreatAsAircraftForLocoDistToGoal@AIUpdateInterface@@MBE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot136, BehaviorModule, "?rva0027ACF0MoodTargetCheck@AIUpdateInterface@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot137, BehaviorModule, "?friend_notifyStateMachineChanged@AIUpdateInterface@@UAEXXZ" )
public:
	BFME_TABLE_SLOT( deployStyleIface2Anchor, DeployStyleAIUpdateIface2, "?update@DeployStyleAIUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface2Slot01, DeployStyleAIUpdateIface2, "?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
public:
	BFME_TABLE_SLOT( deployStyleIface4Anchor, DeployStyleAIUpdateIface4, "?attackTarget@AIUpdateTargetDispatch@@QAEXPAVThing@@HH@Z" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot01, DeployStyleAIUpdateIface4, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot02, DeployStyleAIUpdateIface4, "?Rva0027F220False@@YA_NXZ" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot03, DeployStyleAIUpdateIface4, "?Rva0027F230False@@YA_NXZ" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot04, DeployStyleAIUpdateIface4, "?Rva0027F240False@@YA_NXZ" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot05, DeployStyleAIUpdateIface4, "?Rva0027F250False@@YA_NXZ" )
};

// ??0DeployStyleAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
DeployStyleAIUpdate::DeployStyleAIUpdate(Thing *thing, const ModuleData *moduleData)
	: DeployStyleAIUpdateBase(thing, moduleData)
{
	m_hasOutsideCommand = false;
	m_state = 0;
	m_frameToWakeForDeploy = 0;
	m_designatedTargetID = 0;
	m_isAttackMultiple = false;
	m_overriddenAttack = false;
	m_isGuardingPosition = false;
	m_isAttackObject = false;
	m_attackObjectID = 0;
	m_isAttackPosition = false;
	m_3f4 = 0;
	m_3f8 = 0;
	m_3fc = 0;
}
