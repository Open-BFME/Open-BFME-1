// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift the dynamic-shroud update constructor to clean C++.

class Thing;
class ModuleData;
class Player;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00119EC0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva001B2AC0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119ed0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119EE0@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119EF0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f00@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f10@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f20@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F40ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F50ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F60ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F70ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F80ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F90ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119fa0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119fb0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FC0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FD0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FE0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FF0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A000ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A010ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A020ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A030ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A040ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A050ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A060ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A070ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a080@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a090@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0A0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0B0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0C0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a0d0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0E0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0F0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A100ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva001B2AE0Noop@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0011A110NoOp@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001B3010Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0028E590Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0028EAD0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@DynamicShroudClearingRangeUpdate@@CAPAVMemoryPool@@XZ" )() throw( ... );
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );
extern "C" void __identifier( "?update@DynamicShroudClearingRangeUpdate@@UAE?AW4UpdateSleepTime@@XZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	Player *getControllingPlayer() const;
	float getShroudClearingRange() const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	unsigned char m_unreconstructed_00[0x3C];
	unsigned int m_frame;
	unsigned int getFrame() const { return m_frame; }
};

extern GameLogic *TheGameLogic;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *, const ModuleData *);
	virtual ~ObjectModule();

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
	Object *getObject() const { return m_object; }
public:
	BFME_TABLE_BASE
	virtual void objectModuleSlot01() = 0;
	virtual void objectModuleSlot02() = 0;
	virtual void objectModuleSlot03() = 0;
	virtual void objectModuleSlot04() = 0;
	virtual void objectModuleSlot05() = 0;
	virtual void objectModuleSlot06() = 0;
	virtual void objectModuleSlot07() = 0;
	virtual void objectModuleSlot08() = 0;
	virtual void objectModuleSlot09() = 0;
	virtual void objectModuleSlot10() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void updateModuleInterfaceSlot01() = 0;
	virtual void updateModuleInterfaceSlot02() = 0;
	virtual void updateModuleInterfaceSlot03() = 0;
	virtual void updateModuleInterfaceSlot04() = 0;
	virtual void updateModuleInterfaceSlot05() = 0;
	virtual void updateModuleInterfaceSlot06() = 0;
	virtual void updateModuleInterfaceSlot07() = 0;
	virtual void updateModuleInterfaceSlot08() = 0;
	virtual void updateModuleInterfaceSlot09() = 0;
	virtual void updateModuleInterfaceSlot10() = 0;
	virtual void updateModuleInterfaceSlot11() = 0;
	virtual void updateModuleInterfaceSlot12() = 0;
	virtual void updateModuleInterfaceSlot13() = 0;
	virtual void updateModuleInterfaceSlot14() = 0;
	virtual void updateModuleInterfaceSlot15() = 0;
	virtual void updateModuleInterfaceSlot16() = 0;
	virtual void updateModuleInterfaceSlot17() = 0;
	virtual void updateModuleInterfaceSlot18() = 0;
	virtual void updateModuleInterfaceSlot19() = 0;
	virtual void updateModuleInterfaceSlot20() = 0;
	virtual void updateModuleInterfaceSlot21() = 0;
	virtual void updateModuleInterfaceSlot22() = 0;
	virtual void updateModuleInterfaceSlot23() = 0;
	virtual void updateModuleInterfaceSlot24() = 0;
	virtual void updateModuleInterfaceSlot25() = 0;
	virtual void updateModuleInterfaceSlot26() = 0;
	virtual void updateModuleInterfaceSlot27() = 0;
	virtual void updateModuleInterfaceSlot28() = 0;
	virtual void updateModuleInterfaceSlot29() = 0;
	virtual void updateModuleInterfaceSlot30() = 0;
	virtual void updateModuleInterfaceSlot31() = 0;
	virtual void updateModuleInterfaceSlot32() = 0;
	virtual void updateModuleInterfaceSlot33() = 0;
	virtual void updateModuleInterfaceSlot34() = 0;
	virtual void updateModuleInterfaceSlot35() = 0;
	virtual void updateModuleInterfaceSlot36() = 0;
	virtual void updateModuleInterfaceSlot37() = 0;
	virtual void updateModuleInterfaceSlot38() = 0;
	virtual void updateModuleInterfaceSlot39() = 0;
	virtual void updateModuleInterfaceSlot40() = 0;
};

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void moduleInterfaceSlot01() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public ObjectModule, public UpdateModuleInterface, public ModuleInterface
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}
	virtual ~UpdateModule() {}

private:
	unsigned int m_f14;
	int m_f18;
	int m_f1c;
public:
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
public:
	BFME_TABLE_SLOT( objectModuleSlot01, ObjectModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot02, ObjectModule, "?name@Rva001B3010Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( objectModuleSlot03, ObjectModule, "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( objectModuleSlot05, ObjectModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot06, ObjectModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot07, ObjectModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot08, ObjectModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot09, ObjectModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( objectModuleSlot10, ObjectModule, "?m@Gen_0011a120@@QAEIXZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/RadiusDecal.h
class RadiusDecal
{
public:
	RadiusDecal();
	~RadiusDecal();
	void clear();

private:
	const void *m_template;
	void *m_decal;
	unsigned char m_empty;
	unsigned char m_pad[4];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DynamicShroudClearingRangeUpdate.h
class DynamicShroudClearingRangeUpdateModuleData
{
public:
	unsigned char m_unreconstructed_00[0x08];
	unsigned int m_shrinkDelay;
	unsigned int m_shrinkTime;
	unsigned int m_growDelay;
	unsigned int m_growTime;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DynamicShroudClearingRangeUpdate.h
class DynamicShroudClearingRangeUpdate : public UpdateModule
{
public:
	DynamicShroudClearingRangeUpdate(Thing *, const ModuleData *);
protected:
	virtual ~DynamicShroudClearingRangeUpdate();

private:
	int m_state;
	int m_stateCountDown;
	int m_totalFrames;
	unsigned int m_growStartDeadline;
	unsigned int m_sustainDeadline;
	unsigned int m_shrinkStartDeadline;
	unsigned int m_doneForeverFrame;
	unsigned int m_changeIntervalCountdown;
	unsigned char m_decalsCreated;
	unsigned char m_pad_41[3];
	float m_visionChangePerInterval;
	float m_nativeClearingRange;
	float m_currentClearingRange;
	RadiusDecal m_gridDecal[30];
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?update@DynamicShroudClearingRangeUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
public:
	BFME_TABLE_SLOT( objectModuleSlot02, ObjectModule, "?name@Rva0028E590Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( objectModuleSlot03, ObjectModule, "?bfmeSeed@Gen_0028EAD0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( objectModuleSlot04, ObjectModule, "?getClassMemoryPool@DynamicShroudClearingRangeUpdate@@CAPAVMemoryPool@@XZ" )
public:
	BFME_TABLE_SLOT( updateModuleInterfaceAnchor, UpdateModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot01, UpdateModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot02, UpdateModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot03, UpdateModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot04, UpdateModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot05, UpdateModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot06, UpdateModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot07, UpdateModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot08, UpdateModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot09, UpdateModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot10, UpdateModuleInterface, "?Rva00119F40ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot11, UpdateModuleInterface, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot12, UpdateModuleInterface, "?Rva00119F60ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot13, UpdateModuleInterface, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot14, UpdateModuleInterface, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot15, UpdateModuleInterface, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot16, UpdateModuleInterface, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot17, UpdateModuleInterface, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot18, UpdateModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot19, UpdateModuleInterface, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot20, UpdateModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot21, UpdateModuleInterface, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot22, UpdateModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot23, UpdateModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot24, UpdateModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot25, UpdateModuleInterface, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot26, UpdateModuleInterface, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot27, UpdateModuleInterface, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot28, UpdateModuleInterface, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot29, UpdateModuleInterface, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot30, UpdateModuleInterface, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot31, UpdateModuleInterface, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot32, UpdateModuleInterface, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot33, UpdateModuleInterface, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot34, UpdateModuleInterface, "?Rva0011A0C0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot35, UpdateModuleInterface, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot36, UpdateModuleInterface, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot37, UpdateModuleInterface, "?Rva0011A0F0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot38, UpdateModuleInterface, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot39, UpdateModuleInterface, "?Rva001B2AE0Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( updateModuleInterfaceSlot40, UpdateModuleInterface, "?Rva0011A110NoOp@@YGXH@Z" )
};

template <class T>
static const T &bfmeMax(const T &left, const T &right)
{
	return right < left ? left : right;
}

// ??0DynamicShroudClearingRangeUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
DynamicShroudClearingRangeUpdate::DynamicShroudClearingRangeUpdate(
	Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	const DynamicShroudClearingRangeUpdateModuleData *md =
		(const DynamicShroudClearingRangeUpdateModuleData *)moduleData;
	m_changeIntervalCountdown = 0;
	m_visionChangePerInterval = 0.0f;
	m_stateCountDown = md->m_shrinkDelay + md->m_shrinkTime;
	m_totalFrames = bfmeMax(1, m_stateCountDown);
	m_shrinkStartDeadline = m_stateCountDown - md->m_shrinkDelay;
	m_growStartDeadline = m_stateCountDown - md->m_growDelay;
	m_sustainDeadline = m_growStartDeadline - md->m_growTime;
	m_doneForeverFrame = TheGameLogic->getFrame() + m_stateCountDown;
	m_decalsCreated = 0;
	m_nativeClearingRange = 200.0f;
	m_currentClearingRange = 0.0f;
	m_state = 0;

	Object *object = getObject();
	if (!object)
		return;
	Player *controller = object->getControllingPlayer();
	if (!controller)
		return;
	m_nativeClearingRange = object->getShroudClearingRange();

	for (int decal = 0; decal < 30; ++decal)
		m_gridDecal[decal].clear();
}
