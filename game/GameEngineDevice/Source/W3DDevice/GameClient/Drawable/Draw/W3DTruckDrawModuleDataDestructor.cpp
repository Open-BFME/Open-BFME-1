// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// BFME W3DTruckDrawModuleData destructor.  The matched module-data factory at
// 0x006BF4F0 allocates 0x1C4 bytes and calls the constructor at 0x0077F830.
// Retail's destructor at 0x0077F920 tears down the 21 consecutive strings at
// +0x15C..+0x1AC in reverse declaration order, then destroys the +0 base.

#include "ascii_string.h"

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z")() throw(...);
extern "C" void __identifier("?get@Rva006BFE80Self@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFE90@@QBEEXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFEA0Dword@@QBEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

class W3DScriptedModelDrawModuleData
{
public:
	virtual ~W3DScriptedModelDrawModuleData();

private:
	char m_fields[ 0x158 ];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, W3DScriptedModelDrawModuleData, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DScriptedModelDrawModuleData, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DScriptedModelDrawModuleData, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DScriptedModelDrawModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DScriptedModelDrawModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DScriptedModelDrawModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DScriptedModelDrawModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DScriptedModelDrawModuleData, "?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DScriptedModelDrawModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DScriptedModelDrawModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, W3DScriptedModelDrawModuleData, "?get@Rva006BFE80Self@@QBEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DScriptedModelDrawModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DScriptedModelDrawModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DScriptedModelDrawModuleData, "?get@Rva006BFEA0Dword@@QBEIXZ" )
	BFME_TABLE_SLOT( tableSlot15, W3DScriptedModelDrawModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DScriptedModelDrawModuleData, "?get@Rva006BFE90@@QBEEXZ" )
};

class W3DTruckDrawModuleData : public W3DScriptedModelDrawModuleData
{
public:
	virtual ~W3DTruckDrawModuleData();

private:
	AsciiString m_dustEffectName;
	AsciiString m_dirtEffectName;
	AsciiString m_powerslideEffectName;
	AsciiString m_frontLeftTireBoneName;
	AsciiString m_frontRightTireBoneName;
	AsciiString m_rearLeftTireBoneName;
	AsciiString m_rearRightTireBoneName;
	AsciiString m_midFrontLeftTireBoneName;
	AsciiString m_midFrontRightTireBoneName;
	AsciiString m_midRearLeftTireBoneName;
	AsciiString m_midRearRightTireBoneName;
	AsciiString m_midMidLeftTireBoneName;
	AsciiString m_midMidRightTireBoneName;
	AsciiString m_string13;
	AsciiString m_string14;
	AsciiString m_string15;
	AsciiString m_string16;
	AsciiString m_string17;
	AsciiString m_string18;
	AsciiString m_cabBoneName;
	AsciiString m_trailerBoneName;
	char m_tail[ 0x14 ];
};

W3DTruckDrawModuleData::~W3DTruckDrawModuleData()
{
}
