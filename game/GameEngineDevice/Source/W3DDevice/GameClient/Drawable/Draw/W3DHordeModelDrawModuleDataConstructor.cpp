// ??0W3DHordeModelDrawModuleData@@QAE@XZ
// partial score=0.82 date=2026-08-31
// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Include /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: W3DHordeModelDraw::friend_newModuleData factory, retail 0x006BFC60,
// converted out of a machine byte dump.
//
// Every module's data factory is this same body -- allocate the module data,
// hand it and the class's field-parse table to INI::initFromINI when there is
// an INI to parse from, return it -- so only the registration block names it,
// by pushing this address beside the AsciiString "W3DHordeModelDraw".
//
// Retail allocates 0x198 bytes, which is sizeof(W3DHordeModelDrawModuleData) with its
// vptr, and calls the constructor through 0x00037187.

// BFME's own Common/INI/INI.h already declares initFromINI with the retail
// signature (void *, const FieldParse *); the stand-in spelled the second
// parameter `const void *` and so mangled to PAXPBX, which nothing defines.
#include "Common/INI/INI.h"



void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

#include "../../../../../../GameEngine/Include/Common/bfme_module_data_slots.h"

class W3DScriptedModelDrawModuleData
{
public:
	W3DScriptedModelDrawModuleData();
	virtual ~W3DScriptedModelDrawModuleData();

private:
	unsigned char m_basePad[0x158];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( W3DScriptedModelDrawModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( W3DScriptedModelDrawModuleData )
};

class __declspec(novtable) W3DHordeModelDrawModuleData : public W3DScriptedModelDrawModuleData
{
public:
	W3DHordeModelDrawModuleData();
	virtual ~W3DHordeModelDrawModuleData();

private:
	unsigned char m_15C;
	unsigned char m_pad15D[3];
	int m_160;
	int m_164;
	float m_168;
	int m_16C;
	unsigned char m_170;
	unsigned char m_pad171[3];
	int m_174;
	int m_178;
	float m_17C;
	int m_180;
	unsigned char m_184;
	unsigned char m_pad185[3];
	int m_188;
	int m_18C;
	float m_190;
	int m_194;
};

extern "C" void * const W3DHordeModelDrawModuleData_vtbl[17];

W3DHordeModelDrawModuleData::W3DHordeModelDrawModuleData()
{
	m_15C = 0;
	m_160 = 1;
	m_164 = 1;
	*reinterpret_cast<char **>(this) = (char *)W3DHordeModelDrawModuleData_vtbl;
	m_168 = 15.0f;
	m_16C = 0;
	m_170 = 1;
	m_174 = 2;
	m_178 = 2;
	m_17C = 8.0f;
	m_180 = 50;
	m_184 = 1;
	m_188 = 999;
	m_18C = 999;
	m_190 = 0.5f;
	m_194 = 100;
}

// The module-data factory ?friend_newModuleData@W3DHordeModelDraw@@SAPAVModuleData@@PAVINI@@@Z
// (retail 0x006BFC60) used to be duplicated here as well.  Its ledger owner is
// game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/
// W3DHordeModelDrawFriendNewModuleDataThunk.cpp, and two exclusive definitions
// of that name cannot link, so this copy is gone; only this file's own ctor
// body remains.

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x01122348, read from the retail image.
extern "C" void __identifier("??_GW3DHordeModelDrawModuleData@@UAEPAXI@Z")();
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")();
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")();
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")();
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")();
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")();
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")();
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")();
extern "C" void __identifier("?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z")();
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")();
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")();
extern "C" void __identifier("?get@Rva006BFE80Self@@QBEPAXXZ")();
extern "C" void __identifier("?Rva00113A60@@YAHXZ")();
extern "C" void __identifier("?Rva00113A70@@YAHXZ")();
extern "C" void __identifier("?get@Rva006BFEA0Dword@@QBEIXZ")();
extern "C" void __identifier("?Rva00113A90@@YAHXZ")();
extern "C" void __identifier("?get@Rva006BFE90@@QBEEXZ")();
extern "C" void * const W3DHordeModelDrawModuleData_vtbl[17] =
{
	(void *)&__identifier("??_GW3DHordeModelDrawModuleData@@UAEPAXI@Z"),
	(void *)&__identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ"),
	(void *)&__identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ"),
	(void *)&__identifier("?Rva00113AD0@@YGXH@Z"),
	(void *)&__identifier("?Rva001139F0@@YA_NXZ"),
	(void *)&__identifier("?Rva00113A00@@YA_NXZ"),
	(void *)&__identifier("?Rva00113A10@@YA_NXZ"),
	(void *)&__identifier("?m@Gen_00113a20@@QAE_NXZ"),
	(void *)&__identifier("?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z"),
	(void *)&__identifier("?m@Gen_00113a30@@QAEHXZ"),
	(void *)&__identifier("?m@Gen_00113a40@@QAEHXZ"),
	(void *)&__identifier("?get@Rva006BFE80Self@@QBEPAXXZ"),
	(void *)&__identifier("?Rva00113A60@@YAHXZ"),
	(void *)&__identifier("?Rva00113A70@@YAHXZ"),
	(void *)&__identifier("?get@Rva006BFEA0Dword@@QBEIXZ"),
	(void *)&__identifier("?Rva00113A90@@YAHXZ"),
	(void *)&__identifier("?get@Rva006BFE90@@QBEEXZ"),
};
