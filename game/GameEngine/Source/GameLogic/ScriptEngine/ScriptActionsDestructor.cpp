// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"
#include "../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?UPDATE@SubsystemInterface@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeClear@Gen_002ED870@@QAEXXZ")() throw(...);
extern "C" void __identifier("?update@ScriptActions@@UAEXXZ")() throw(...);
extern "C" void __identifier("?executeAction@ScriptActions@@UAEXPAVScriptAction@@@Z")() throw(...);
extern "C" void __identifier("?setByte08@Rva002ED8A0@@QAEX_N@Z")() throw(...);
extern "C" void __identifier("?doEnableOrDisableObjectDifficultyBonuses@ScriptActions@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?applyAreaState@Rva002F73B0Owner@@UAEXABVAsciiString@@_N@Z")() throw(...);

class TerrainLogic
{
public:
	char m_pad[0x18F4];
	unsigned char m_flag;
};

extern TerrainLogic *TheTerrainLogic;

class SubsystemInterface
{
public:
	BFME_TABLE_BASE
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void subsystem1() = 0;
	virtual void subsystem2() = 0;
	virtual void subsystem3() = 0;
	virtual void subsystem4() = 0;
	virtual void subsystem5() = 0;
	virtual void subsystem6() = 0;
	virtual void subsystem7() = 0;
	virtual void subsystem8() = 0;


private:
	AsciiString m_name;
};

class ScriptActionsInterface : public SubsystemInterface
{
public:
	ScriptActionsInterface();
	virtual ~ScriptActionsInterface() {}
	BFME_TABLE_SLOT( subsystem2, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystem3, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem6, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystem7, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem8, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	virtual void action9() = 0;
	virtual void action10() = 0;
	virtual void action11() = 0;
	virtual void action12() = 0;
};

class ScriptActions : public ScriptActionsInterface
{
public:
	ScriptActions();
	virtual ~ScriptActions();
	BFME_TABLE_SLOT( subsystem1, SubsystemInterface, "?UPDATE@SubsystemInterface@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystem2, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystem3, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem4, SubsystemInterface, "?bfmeClear@Gen_002ED870@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystem5, SubsystemInterface, "?update@ScriptActions@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem6, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystem7, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem8, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( action9, SubsystemInterface, "?executeAction@ScriptActions@@UAEXPAVScriptAction@@@Z" )
	BFME_TABLE_SLOT( action10, SubsystemInterface, "?setByte08@Rva002ED8A0@@QAEX_N@Z" )
	BFME_TABLE_SLOT( action11, SubsystemInterface, "?doEnableOrDisableObjectDifficultyBonuses@ScriptActions@@UAEX_N@Z" )
	BFME_TABLE_SLOT( action12, SubsystemInterface, "?applyAreaState@Rva002F73B0Owner@@UAEXABVAsciiString@@_N@Z" )


private:
	bool m_suppressNewWindows;
	char m_bfmePad09[3];
	AsciiString m_unnamedUnit;
};

ScriptActions::~ScriptActions()
{
	bool f = false;
	m_suppressNewWindows = f;
	if (TheTerrainLogic)
		TheTerrainLogic->m_flag = f;
	m_suppressNewWindows = f;
}
