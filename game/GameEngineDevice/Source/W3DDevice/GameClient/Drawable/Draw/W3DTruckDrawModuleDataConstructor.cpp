// cl: /DNDEBUG /MD /EHsc
// W3DTruckDrawModuleData constructor at retail 0x0077F830.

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

struct BfmeAsciiString0077F830
{
	unsigned int m_data;
	BfmeAsciiString0077F830() : m_data(0) {}
};

class W3DScriptedModelDrawModuleData
{
	char m_bfmeBase[0x158];

public:
	W3DScriptedModelDrawModuleData();
	virtual ~W3DScriptedModelDrawModuleData();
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
	BfmeAsciiString0077F830 m_dustEffectName;
	BfmeAsciiString0077F830 m_dirtEffectName;
	BfmeAsciiString0077F830 m_powerslideEffectName;
	BfmeAsciiString0077F830 m_frontLeftTireBoneName;
	BfmeAsciiString0077F830 m_frontRightTireBoneName;
	BfmeAsciiString0077F830 m_rearLeftTireBoneName;
	BfmeAsciiString0077F830 m_rearRightTireBoneName;
	BfmeAsciiString0077F830 m_midFrontLeftTireBoneName;
	BfmeAsciiString0077F830 m_midFrontRightTireBoneName;
	BfmeAsciiString0077F830 m_midRearLeftTireBoneName;
	BfmeAsciiString0077F830 m_midRearRightTireBoneName;
	BfmeAsciiString0077F830 m_midMidLeftTireBoneName;
	BfmeAsciiString0077F830 m_midMidRightTireBoneName;
	BfmeAsciiString0077F830 m_unkString00;
	BfmeAsciiString0077F830 m_unkString01;
	BfmeAsciiString0077F830 m_unkString02;
	BfmeAsciiString0077F830 m_unkString03;
	BfmeAsciiString0077F830 m_unkString04;
	BfmeAsciiString0077F830 m_unkString05;
	BfmeAsciiString0077F830 m_cabBoneName;
	BfmeAsciiString0077F830 m_trailerBoneName;
	float m_cabRotationFactor;
	float m_trailerRotationFactor;
	float m_rotationDampingFactor;
	float m_rotationSpeedMultiplier;
	float m_powerslideRotationAddition;

public:
	W3DTruckDrawModuleData();
	virtual ~W3DTruckDrawModuleData();
};

// ??0W3DTruckDrawModuleData@@QAE@XZ
W3DTruckDrawModuleData::W3DTruckDrawModuleData()
{
	m_cabRotationFactor = 1.0f;
	m_trailerRotationFactor = 1.0f;
	m_rotationDampingFactor = 1.0f;
	m_rotationSpeedMultiplier = 1.0f;
	m_powerslideRotationAddition = 0.0f;
}
