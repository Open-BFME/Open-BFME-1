// cl: /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// W3DStreakDrawModuleData's matched constructor places its AsciiString texture
// name at +0x20.  Destruction restores the module-data base vptr after tearing
// down that string, exactly as the retail EH-protected body does.

#include "ascii_string.h"

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A50@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A80@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AA0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

class W3DStreakDrawModuleDataBase
{
public:
	virtual ~W3DStreakDrawModuleDataBase() {}

private:
	unsigned int m_word;
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class W3DStreakDrawModuleData : public W3DStreakDrawModuleDataBase
{
public:
	virtual ~W3DStreakDrawModuleData();

private:
	unsigned char m_fields08[ 0x18 ];
	AsciiString m_textureName;
public:
	BFME_TABLE_SLOT( tableSlot01, W3DStreakDrawModuleDataBase, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DStreakDrawModuleDataBase, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DStreakDrawModuleDataBase, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DStreakDrawModuleDataBase, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DStreakDrawModuleDataBase, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DStreakDrawModuleDataBase, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DStreakDrawModuleDataBase, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DStreakDrawModuleDataBase, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DStreakDrawModuleDataBase, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DStreakDrawModuleDataBase, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, W3DStreakDrawModuleDataBase, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DStreakDrawModuleDataBase, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DStreakDrawModuleDataBase, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DStreakDrawModuleDataBase, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, W3DStreakDrawModuleDataBase, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DStreakDrawModuleDataBase, "?Rva00113AA0@@YA_NXZ" )
};

W3DStreakDrawModuleData::~W3DStreakDrawModuleData()
{
}
