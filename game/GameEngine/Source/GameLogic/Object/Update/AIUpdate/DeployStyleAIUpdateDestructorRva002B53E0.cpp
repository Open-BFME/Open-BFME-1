// ??1DeployStyleAIUpdate@@MAE@XZ
#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

// This unit used to carry an address-derived private view, whose base table
// it emitted as ??_7DeployStyleAIUpdateRva002B53E0@@6BAIUpdateInterface@@@ at
// retail 0x010C64B0. That spelling is retired below with the class name;
// the address is the recorded DeployStyleAIUpdate table.
// Open-BFME5: clean C++ recovery of the 113-byte destructor at 0x002B53E0.
// cl: /DNDEBUG /MD /EHsc
//
// Retail's dtor stores five vftable addresses into `this` at +0x00, +0x0C,
// +0x10, +0x20 and +0x24 and makes two direct calls:
//   0x00008B61  a scalar member destructor (the 0x340 subobject)
//   0x0001C774  the base-class destructor, whose ILT routes to
//               ??1AIUpdateInterface@@UAE@XZ (0x0027EF60, the ledger row in
//               game/GameEngine/Source/GameLogic/Object/Update/
//               AIUpdateInterfaceDestructors.cpp).
//
// The class is DeployStyleAIUpdate, not the address-derived placeholder this
// unit used to carry: the five tables the dtor installs are the ones
// dir32_addresses.csv records for that class (0x010C64B0 primary,
// 0x010C63E8/0x010C63DC/0x010C63D8/0x010C63BC for Iface1..4), and the rest of
// the class is already matched (??0DeployStyleAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
// at 0x002B5510, ?update, ?aiDoCommand, ?setMyState).
//
// The empty DeployStyleAIUpdateBase level reproduces retail's primary-table
// name: `??_7X@@6B<Y>@@@` names the base subobject that owns the vptr, and
// retail spells it with the intermediate level, so DeployStyleAIUpdate must
// reach AIUpdateInterface through it. The level adds no member and no virtual,
// so every offset below is unchanged, and its implicit destructor forwards to
// AIUpdateInterface's, which is the call retail makes.
//
// The four interface bases carry a single pure virtual each. They exist only
// to give the derived class one vtable slot per base, so the derived class
// emits one secondary vftable per base, exactly as retail does. Pure virtual
// slots fill with the CRT's _purecall entry instead, so no symbol is
// referenced.
//
// The destructor is protected: ilt_oracle confirms
// ??1DeployStyleAIUpdate@@MAE@XZ and contradicts the public QAE/UAE and the
// scalar-deleting spellings.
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

// Retail's 0x0027EF60 body; declared, never defined here, so the link picks
// up AIUpdateInterfaceDestructors.cpp's matched row.
class AIUpdateInterface
{
public:
	virtual ~AIUpdateInterface();
	unsigned int m_04;
	Object *m_object;
public:
	BFME_TABLE_BASE
	virtual void aIUpdateInterfaceSlot01() = 0;
	virtual void aIUpdateInterfaceSlot02() = 0;
	virtual void aIUpdateInterfaceSlot03() = 0;
	virtual void aIUpdateInterfaceSlot04() = 0;
	virtual void aIUpdateInterfaceSlot05() = 0;
	virtual void aIUpdateInterfaceSlot06() = 0;
	virtual void aIUpdateInterfaceSlot07() = 0;
	virtual void aIUpdateInterfaceSlot08() = 0;
	virtual void aIUpdateInterfaceSlot09() = 0;
	virtual void aIUpdateInterfaceSlot10() = 0;
	virtual void aIUpdateInterfaceSlot11() = 0;
	virtual void aIUpdateInterfaceSlot12() = 0;
	virtual void aIUpdateInterfaceSlot13() = 0;
	virtual void aIUpdateInterfaceSlot14() = 0;
	virtual void aIUpdateInterfaceSlot15() = 0;
	virtual void aIUpdateInterfaceSlot16() = 0;
	virtual void aIUpdateInterfaceSlot17() = 0;
	virtual void aIUpdateInterfaceSlot18() = 0;
	virtual void aIUpdateInterfaceSlot19() = 0;
	virtual void aIUpdateInterfaceSlot20() = 0;
	virtual void aIUpdateInterfaceSlot21() = 0;
	virtual void aIUpdateInterfaceSlot22() = 0;
	virtual void aIUpdateInterfaceSlot23() = 0;
	virtual void aIUpdateInterfaceSlot24() = 0;
	virtual void aIUpdateInterfaceSlot25() = 0;
	virtual void aIUpdateInterfaceSlot26() = 0;
	virtual void aIUpdateInterfaceSlot27() = 0;
	virtual void aIUpdateInterfaceSlot28() = 0;
	virtual void aIUpdateInterfaceSlot29() = 0;
	virtual void aIUpdateInterfaceSlot30() = 0;
	virtual void aIUpdateInterfaceSlot31() = 0;
	virtual void aIUpdateInterfaceSlot32() = 0;
	virtual void aIUpdateInterfaceSlot33() = 0;
	virtual void aIUpdateInterfaceSlot34() = 0;
	virtual void aIUpdateInterfaceSlot35() = 0;
	virtual void aIUpdateInterfaceSlot36() = 0;
	virtual void aIUpdateInterfaceSlot37() = 0;
	virtual void aIUpdateInterfaceSlot38() = 0;
	virtual void aIUpdateInterfaceSlot39() = 0;
	virtual void aIUpdateInterfaceSlot40() = 0;
	virtual void aIUpdateInterfaceSlot41() = 0;
	virtual void aIUpdateInterfaceSlot42() = 0;
	virtual void aIUpdateInterfaceSlot43() = 0;
	virtual void aIUpdateInterfaceSlot44() = 0;
	virtual void aIUpdateInterfaceSlot45() = 0;
	virtual void aIUpdateInterfaceSlot46() = 0;
	virtual void aIUpdateInterfaceSlot47() = 0;
	virtual void aIUpdateInterfaceSlot48() = 0;
	virtual void aIUpdateInterfaceSlot49() = 0;
	virtual void aIUpdateInterfaceSlot50() = 0;
	virtual void aIUpdateInterfaceSlot51() = 0;
	virtual void aIUpdateInterfaceSlot52() = 0;
	virtual void aIUpdateInterfaceSlot53() = 0;
	virtual void aIUpdateInterfaceSlot54() = 0;
	virtual void aIUpdateInterfaceSlot55() = 0;
	virtual void aIUpdateInterfaceSlot56() = 0;
	virtual void aIUpdateInterfaceSlot57() = 0;
	virtual void aIUpdateInterfaceSlot58() = 0;
	virtual void aIUpdateInterfaceSlot59() = 0;
	virtual void aIUpdateInterfaceSlot60() = 0;
	virtual void aIUpdateInterfaceSlot61() = 0;
	virtual void aIUpdateInterfaceSlot62() = 0;
	virtual void aIUpdateInterfaceSlot63() = 0;
	virtual void aIUpdateInterfaceSlot64() = 0;
	virtual void aIUpdateInterfaceSlot65() = 0;
	virtual void aIUpdateInterfaceSlot66() = 0;
	virtual void aIUpdateInterfaceSlot67() = 0;
	virtual void aIUpdateInterfaceSlot68() = 0;
	virtual void aIUpdateInterfaceSlot69() = 0;
	virtual void aIUpdateInterfaceSlot70() = 0;
	virtual void aIUpdateInterfaceSlot71() = 0;
	virtual void aIUpdateInterfaceSlot72() = 0;
	virtual void aIUpdateInterfaceSlot73() = 0;
	virtual void aIUpdateInterfaceSlot74() = 0;
	virtual void aIUpdateInterfaceSlot75() = 0;
	virtual void aIUpdateInterfaceSlot76() = 0;
	virtual void aIUpdateInterfaceSlot77() = 0;
	virtual void aIUpdateInterfaceSlot78() = 0;
	virtual void aIUpdateInterfaceSlot79() = 0;
	virtual void aIUpdateInterfaceSlot80() = 0;
	virtual void aIUpdateInterfaceSlot81() = 0;
	virtual void aIUpdateInterfaceSlot82() = 0;
	virtual void aIUpdateInterfaceSlot83() = 0;
	virtual void aIUpdateInterfaceSlot84() = 0;
	virtual void aIUpdateInterfaceSlot85() = 0;
	virtual void aIUpdateInterfaceSlot86() = 0;
	virtual void aIUpdateInterfaceSlot87() = 0;
	virtual void aIUpdateInterfaceSlot88() = 0;
	virtual void aIUpdateInterfaceSlot89() = 0;
	virtual void aIUpdateInterfaceSlot90() = 0;
	virtual void aIUpdateInterfaceSlot91() = 0;
	virtual void aIUpdateInterfaceSlot92() = 0;
	virtual void aIUpdateInterfaceSlot93() = 0;
	virtual void aIUpdateInterfaceSlot94() = 0;
	virtual void aIUpdateInterfaceSlot95() = 0;
	virtual void aIUpdateInterfaceSlot96() = 0;
	virtual void aIUpdateInterfaceSlot97() = 0;
	virtual void aIUpdateInterfaceSlot98() = 0;
	virtual void aIUpdateInterfaceSlot99() = 0;
	virtual void aIUpdateInterfaceSlot100() = 0;
	virtual void aIUpdateInterfaceSlot101() = 0;
	virtual void aIUpdateInterfaceSlot102() = 0;
	virtual void aIUpdateInterfaceSlot103() = 0;
	virtual void aIUpdateInterfaceSlot104() = 0;
	virtual void aIUpdateInterfaceSlot105() = 0;
	virtual void aIUpdateInterfaceSlot106() = 0;
	virtual void aIUpdateInterfaceSlot107() = 0;
	virtual void aIUpdateInterfaceSlot108() = 0;
	virtual void aIUpdateInterfaceSlot109() = 0;
	virtual void aIUpdateInterfaceSlot110() = 0;
	virtual void aIUpdateInterfaceSlot111() = 0;
	virtual void aIUpdateInterfaceSlot112() = 0;
	virtual void aIUpdateInterfaceSlot113() = 0;
	virtual void aIUpdateInterfaceSlot114() = 0;
	virtual void aIUpdateInterfaceSlot115() = 0;
	virtual void aIUpdateInterfaceSlot116() = 0;
	virtual void aIUpdateInterfaceSlot117() = 0;
	virtual void aIUpdateInterfaceSlot118() = 0;
	virtual void aIUpdateInterfaceSlot119() = 0;
	virtual void aIUpdateInterfaceSlot120() = 0;
	virtual void aIUpdateInterfaceSlot121() = 0;
	virtual void aIUpdateInterfaceSlot122() = 0;
	virtual void aIUpdateInterfaceSlot123() = 0;
	virtual void aIUpdateInterfaceSlot124() = 0;
	virtual void aIUpdateInterfaceSlot125() = 0;
	virtual void aIUpdateInterfaceSlot126() = 0;
	virtual void aIUpdateInterfaceSlot127() = 0;
	virtual void aIUpdateInterfaceSlot128() = 0;
	virtual void aIUpdateInterfaceSlot129() = 0;
	virtual void aIUpdateInterfaceSlot130() = 0;
	virtual void aIUpdateInterfaceSlot131() = 0;
	virtual void aIUpdateInterfaceSlot132() = 0;
	virtual void aIUpdateInterfaceSlot133() = 0;
	virtual void aIUpdateInterfaceSlot134() = 0;
	virtual void aIUpdateInterfaceSlot135() = 0;
	virtual void aIUpdateInterfaceSlot136() = 0;
	virtual void aIUpdateInterfaceSlot137() = 0;
};

class DeployStyleAIUpdateBase : public AIUpdateInterface
{
};

class __declspec(novtable) DeployStyleAIUpdateIface1
{
public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef DeployStyleAIUpdateIface1 BehaviorModuleInterface;

class __declspec(novtable) DeployStyleAIUpdateIface2
{
public: virtual void anchor2() = 0;
	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
public:
	BFME_TABLE_BASE
	virtual void deployStyleAIUpdateIface2Slot01() = 0;
};

class __declspec(novtable) DeployStyleAIUpdateIface3
{
public: virtual void anchor3() = 0;
};

class __declspec(novtable) DeployStyleAIUpdateIface4
{
public: virtual void anchor4() = 0;
	unsigned char m_body[0x318];
public:
	BFME_TABLE_BASE
	virtual void deployStyleAIUpdateIface4Slot01() = 0;
	virtual void deployStyleAIUpdateIface4Slot02() = 0;
	virtual void deployStyleAIUpdateIface4Slot03() = 0;
	virtual void deployStyleAIUpdateIface4Slot04() = 0;
	virtual void deployStyleAIUpdateIface4Slot05() = 0;
};

class GiantBirdMemberA
{
public:
	~GiantBirdMemberA();
	unsigned char m_body[0xa0];
};

class DeployStyleAIUpdate : public DeployStyleAIUpdateBase,
	public DeployStyleAIUpdateIface1,
	public DeployStyleAIUpdateIface2,
	public DeployStyleAIUpdateIface3,
	public DeployStyleAIUpdateIface4
{
protected:
	virtual ~DeployStyleAIUpdate();

private:
	GiantBirdMemberA m_member;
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
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot01, AIUpdateInterface, "?loadPostProcess@AIUpdateInterface@@MAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot02, AIUpdateInterface, "?name@Rva002B5500Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot03, AIUpdateInterface, "?bfmeSeed@Gen_002B5250@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot04, AIUpdateInterface, "?getClassMemoryPool@DeployStyleAIUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot05, AIUpdateInterface, "?bfmeGoBQ@BfmeThingBQ@@QAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot06, AIUpdateInterface, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot07, AIUpdateInterface, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot08, AIUpdateInterface, "?m@Gen_0026e920@@QAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot09, AIUpdateInterface, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot10, AIUpdateInterface, "?Rva0027F490Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot11, AIUpdateInterface, "?privateMoveToPosition@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot12, AIUpdateInterface, "?bfmePrivateCommand01@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot13, AIUpdateInterface, "?bfmePrivateCommand3F@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot14, AIUpdateInterface, "?bfmeStartESR@BfmeHostESR@@QAEXPAVBfmeAESR@@H@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot15, AIUpdateInterface, "?bfmePrivateCommand1C@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot16, AIUpdateInterface, "?bfmePrivateCommand1D@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot17, AIUpdateInterface, "?bfmePrivateCommand1E@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot18, AIUpdateInterface, "?bfmePrivateCommand37@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot19, AIUpdateInterface, "?bfmePrivateCommand38@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot20, AIUpdateInterface, "?privateIdle@AIUpdateInterface@@MAEXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot21, AIUpdateInterface, "?bfmePrivateCommand1B@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot22, AIUpdateInterface, "?privateFollowWaypointPath@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot23, AIUpdateInterface, "?privateFollowWaypointPathAsTeam@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot24, AIUpdateInterface, "?privateFollowWaypointPathExact@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot25, AIUpdateInterface, "?privateFollowWaypointPathAsTeamExact@AIUpdateInterface@@MAEXPBVWaypoint@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot26, AIUpdateInterface, "?privateFollowPath@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@W4CommandSourceType@@_N@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot27, AIUpdateInterface, "?bfmeFollowPath36@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@HH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot28, AIUpdateInterface, "?bfmeFollowPath3D@AIUpdateInterface@@MAEXPBV?$vector@UCoord3D@@V?$allocator@UCoord3D@@@_STL@@@_STL@@PAVObject@@HH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot29, AIUpdateInterface, "?privateFollowPathAppend@AIUpdateInterface@@MAEXPBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot30, AIUpdateInterface, "?slot30@Rva00278D50@@QAEXPAVObject@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot31, AIUpdateInterface, "?bfmePrivateCommand39@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot32, AIUpdateInterface, "?noop@Rva0026F790@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot33, AIUpdateInterface, "?noop@Rva0026F7A0@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot34, AIUpdateInterface, "?slot34@Rva00278F20@@QAEXPAVObject@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot35, AIUpdateInterface, "?privateAttackObject@AIUpdateInterface@@MAEXPAVObject@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot36, AIUpdateInterface, "?privateAttackPosition@AIUpdateInterface@@MAEXPBVCoord3D@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot37, AIUpdateInterface, "?privateAttackMoveToPosition@AIUpdateInterface@@MAEXPBUCoord3D@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot38, AIUpdateInterface, "?privateAttackFollowWaypointPath@AIUpdateInterface@@MAEXPBVWaypoint@@H_NW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot39, AIUpdateInterface, "?privateHunt@AIUpdateInterface@@MAEXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot40, AIUpdateInterface, "?noop@Rva0026F7B0@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot41, AIUpdateInterface, "?noop@Rva0026F7C0@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot42, AIUpdateInterface, "?privateGetHealed@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot43, AIUpdateInterface, "?bfmeGo1026A@BfmeA1026@@QAEXHH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot44, AIUpdateInterface, "?privateEnter@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot45, AIUpdateInterface, "?bfmeGoII@BfmeThingII@@QAEXPAXH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot46, AIUpdateInterface, "?privateMoveToObject@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot47, AIUpdateInterface, "?privateDock@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot48, AIUpdateInterface, "?bfmeGoCTA@BfmeThingCTA@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot49, AIUpdateInterface, "?privateExitInstantly@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot50, AIUpdateInterface, "?bfmeGoFH@BfmeThingFH@@QAEXHH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot51, AIUpdateInterface, "?bfmeNotify@Gen_0027DE90@@QAEXPAXH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot52, AIUpdateInterface, "?privateGoProne@AIUpdateInterface@@MAEXPBVDamageInfo@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot53, AIUpdateInterface, "?privateGetRepaired@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot54, AIUpdateInterface, "?rva00279230@AIUpdateInterface@@QAEXPBUCoord3D@@W4GuardMode@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot55, AIUpdateInterface, "?privateGuardObject@AIUpdateInterface@@MAEXPAVObject@@W4GuardMode@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot56, AIUpdateInterface, "?privateGuardPosition@AIUpdateInterface@@MAEXPBUCoord3D@@W4GuardMode@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot57, AIUpdateInterface, "?privateGuardRetaliate@AIUpdateInterface@@MAEXPAVObject@@PBUCoord3D@@HW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot58, AIUpdateInterface, "?privateGuardAreaFromPosition@AIUpdateInterface@@MAEXPBVPolygonTrigger@@W4GuardMode@@W4CommandSourceType@@PBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot59, AIUpdateInterface, "?privateFaceObject@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot60, AIUpdateInterface, "?bfmeGoCTC@BfmeThingCTC@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot61, AIUpdateInterface, "?bfmePrivateCommand25@AIUpdateInterface@@MAEXPAXW4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot62, AIUpdateInterface, "?privateCombatDrop@AIUpdateInterface@@MAEXPAVObject@@ABUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot63, AIUpdateInterface, "?privateCommandButton@AIUpdateInterface@@MAEXPBVCommandButton@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot64, AIUpdateInterface, "?privateCommandButtonPosition@AIUpdateInterface@@MAEXPBVCommandButton@@PBUCoord3D@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot65, AIUpdateInterface, "?privateCommandButtonObject@AIUpdateInterface@@MAEXPBVCommandButton@@PAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot66, AIUpdateInterface, "?bfmeGoCSG@BfmeThingCSG@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot67, AIUpdateInterface, "?bfmeGoCSA@BfmeThingCSA@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot68, AIUpdateInterface, "?bfmeGoCSH@BfmeThingCSH@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot69, AIUpdateInterface, "?bfmeGoCSD@BfmeThingCSD@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot70, AIUpdateInterface, "?doAction@BfmeThing1A6@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot71, AIUpdateInterface, "?privateMoveAwayFromUnit@AIUpdateInterface@@MAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot72, AIUpdateInterface, "?bfmePrivateCommand31@AIUpdateInterface@@IAEXPAVObject@@W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot73, AIUpdateInterface, "?bfmeGoCSE@BfmeThingCSE@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot74, AIUpdateInterface, "?bfmeGoCA@BfmeThingCA@@QAEXH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot75, AIUpdateInterface, "?bfmeGoCSF@BfmeThingCSF@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot76, AIUpdateInterface, "?Rva0027F1D0False@@YA_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot77, AIUpdateInterface, "?bfmeAskBC@BfmeThingBC@@QAEEXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot78, AIUpdateInterface, "?Rva0027F280Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot79, AIUpdateInterface, "?Rva0027F260Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot80, AIUpdateInterface, "?m@Gen_0027f2c0@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot81, AIUpdateInterface, "?Rva0027F270Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot82, AIUpdateInterface, "?m@Gen_0027f290@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot83, AIUpdateInterface, "?Rva0027F2B0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot84, AIUpdateInterface, "?b_0027f2a0@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot85, AIUpdateInterface, "?m@Gen_0027f2e0@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot86, AIUpdateInterface, "?Rva0027F2D0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot87, AIUpdateInterface, "?Rva0027F300Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot88, AIUpdateInterface, "?Rva0027F2F0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot89, AIUpdateInterface, "?joinTeam@AIUpdateInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot90, AIUpdateInterface, "?call@Rva0027F310@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot91, AIUpdateInterface, "?call@Rva0027F330@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot92, AIUpdateInterface, "?m@Gen_0027f350@@QAEHH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot93, AIUpdateInterface, "?m@Gen_0027f360@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot94, AIUpdateInterface, "?Rva0027F370True@@YA_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot95, AIUpdateInterface, "?Rva0027F380Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot96, AIUpdateInterface, "?bfmeGoBEE@BfmeThingBEE@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot97, AIUpdateInterface, "?bfmeGoDTB@BfmeThingDTA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot98, AIUpdateInterface, "?bfmeCurrentWeaponTemplateFlag4@AIUpdateInterface@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot99, AIUpdateInterface, "?forward@Rva0026F5E0VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot100, AIUpdateInterface, "?bfmeGoDTC@BfmeThingDTA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot101, AIUpdateInterface, "?bfmeGoDTD@BfmeThingDTA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot102, AIUpdateInterface, "?bfmeGoDTA@BfmeThingDTA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot103, AIUpdateInterface, "?doUpdate@BfmeThing7F0@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot104, AIUpdateInterface, "?get@Rva0027F390Owner@@QAEPAXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot105, AIUpdateInterface, "?m@Gen_0027f3a0@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot106, AIUpdateInterface, "?get@Rva0027F3B0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot107, AIUpdateInterface, "?m@Gen_0027f3c0@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot108, AIUpdateInterface, "?setFieldOfView@W3DView@@UAEXM@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot109, AIUpdateInterface, "?get@Rva0027F3E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot110, AIUpdateInterface, "?run@Rva0027F3F0@@QAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot111, AIUpdateInterface, "?get@Rva0027F410Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot112, AIUpdateInterface, "?updateBlock@FlatHeightMapRenderObjClass@@UAEHHHHHPAVWorldHeightMap@@PAV?$RefMultiListIterator@VRenderObjClass@@@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot113, AIUpdateInterface, "?getEnterTarget@AIUpdateInterface@@UAEPAVObject@@XZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot114, AIUpdateInterface, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot115, AIUpdateInterface, "?run@Rva0027F440Ret8@@QAEXHH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot116, AIUpdateInterface, "?m@Gen_0027f450@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot117, AIUpdateInterface, "?reset@Rva0026F390@@QAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot118, AIUpdateInterface, "?bfmeSetTriple@Gen_0026F3C0@@QAEXPBVBfmeVecXA@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot119, AIUpdateInterface, "?setLocomotorGoalPositionExplicit@AIUpdateInterface@@UAEXABUCoord3D@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot120, AIUpdateInterface, "?method@Rva0026F460@@QAEXPBUCoord3D@@H@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot121, AIUpdateInterface, "?set@Rva0026F570@@QAEXH@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot122, AIUpdateInterface, "?set@Rva0026F590@@QAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot123, AIUpdateInterface, "?isDoingGroundMovement@AIUpdateInterface@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot124, AIUpdateInterface, "?bfmeGoEGFc@BfmeThingEGF@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot125, AIUpdateInterface, "?Rva002712D0@AIUpdateInterface@@UAEXPBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot126, AIUpdateInterface, "?doPathfind@AIUpdateInterface@@QAEXPAVPathfindServicesInterface@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot127, AIUpdateInterface, "?chooseLocomotorSet@AIUpdateInterface@@UAE_NW4LocomotorSetType@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot128, AIUpdateInterface, "?getLastCommandSource@AIUpdateInterface@@UBE?AW4CommandSourceType@@XZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot129, AIUpdateInterface, "?notifyVictimIsDead@AIUpdateInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot130, AIUpdateInterface, "?bfmeClearModelConditions@AIUpdateInterface@@QAEXXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot131, AIUpdateInterface, "?Rva0027F480True@@YAEXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot132, AIUpdateInterface, "?isAllowedToRespondToAiCommands@AIUpdateInterface@@MBE_NPBUAICommandParms@@@Z" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot133, AIUpdateInterface, "?doLocomotor@AIUpdateInterface@@MAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot134, AIUpdateInterface, "?makeStateMachine@AIUpdateInterface@@MAEPAVAIStateMachine@@XZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot135, AIUpdateInterface, "?getTreatAsAircraftForLocoDistToGoal@AIUpdateInterface@@MBE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot136, AIUpdateInterface, "?rva0027ACF0MoodTargetCheck@AIUpdateInterface@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIUpdateInterfaceSlot137, AIUpdateInterface, "?friend_notifyStateMachineChanged@AIUpdateInterface@@UAEXXZ" )
public:
	BFME_TABLE_SLOT( anchor2, DeployStyleAIUpdateIface2, "?update@DeployStyleAIUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface2Slot01, DeployStyleAIUpdateIface2, "?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
public:
	BFME_TABLE_SLOT( anchor4, DeployStyleAIUpdateIface4, "?attackTarget@AIUpdateTargetDispatch@@QAEXPAVThing@@HH@Z" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot01, DeployStyleAIUpdateIface4, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot02, DeployStyleAIUpdateIface4, "?Rva0027F220False@@YA_NXZ" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot03, DeployStyleAIUpdateIface4, "?Rva0027F230False@@YA_NXZ" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot04, DeployStyleAIUpdateIface4, "?Rva0027F240False@@YA_NXZ" )
	BFME_TABLE_SLOT( deployStyleAIUpdateIface4Slot05, DeployStyleAIUpdateIface4, "?Rva0027F250False@@YA_NXZ" )
};

// @??1DeployStyleAIUpdate@@MAE@XZ 0x002B53E0
DeployStyleAIUpdate::~DeployStyleAIUpdate()
{
}
