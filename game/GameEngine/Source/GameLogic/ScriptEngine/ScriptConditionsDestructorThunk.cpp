// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift MASM dump to standalone C++ thunk.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?UPDATE@SubsystemInterface@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Shutdown@ShdRendererClass@@SAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva003220F0NoOp@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?evaluate@Rva0032D720@@QAE_NPAVCondition@@@Z" )() throw( ... );
extern "C" void __identifier( "?evaluateSkirmishCommandButtonIsReady@ScriptConditions@@MAE_NPAVParameter@@00_N@Z" )() throw( ... );
extern "C" void __identifier( "?evaluateTeamIsContained@ScriptConditions@@MAE_NPAVParameter@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckERM@@YGDPAX@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
public:
	BFME_TABLE_BASE
	virtual void subsystemInterfaceSlot01() = 0;
	virtual void subsystemInterfaceSlot02() = 0;
	virtual void subsystemInterfaceSlot03() = 0;
	virtual void subsystemInterfaceSlot04() = 0;
	virtual void subsystemInterfaceSlot05() = 0;
	virtual void subsystemInterfaceSlot06() = 0;
	virtual void subsystemInterfaceSlot07() = 0;
	virtual void subsystemInterfaceSlot08() = 0;
	virtual void subsystemInterfaceSlot09() = 0;
	virtual void subsystemInterfaceSlot10() = 0;
	virtual void subsystemInterfaceSlot11() = 0;
	virtual void subsystemInterfaceSlot12() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptConditions.h
class ScriptConditionsInterface : public SubsystemInterface
{
public:
	virtual ~ScriptConditionsInterface() {}
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class TransportStatus
{
public:
	virtual ~TransportStatus();
};

static TransportStatus *s_transportStatuses;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptConditions.h
class ScriptConditions : public ScriptConditionsInterface
{
public:
	virtual ~ScriptConditions();
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?UPDATE@SubsystemInterface@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?Shutdown@ShdRendererClass@@SAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?Rva003220F0NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot09, SubsystemInterface, "?evaluate@Rva0032D720@@QAE_NPAVCondition@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot10, SubsystemInterface, "?evaluateSkirmishCommandButtonIsReady@ScriptConditions@@MAE_NPAVParameter@@00_N@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot11, SubsystemInterface, "?evaluateTeamIsContained@ScriptConditions@@MAE_NPAVParameter@@_N@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot12, SubsystemInterface, "?bfmeCheckERM@@YGDPAX@Z" )
};

ScriptConditions::~ScriptConditions()
{
	delete s_transportStatuses;
	s_transportStatuses = 0;
}
