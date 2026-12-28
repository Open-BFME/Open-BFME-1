// cl: /DNDEBUG /MD /EHsc
// Open-BFME: S4ModuleData00116640::S4ModuleData00116640, retail 0x0021D6E0,
// 25 bytes.
//
// A module data constructor of the plainest kind: run
// ContestableContainModuleData, put this class's own vftable down, and set the
// byte at +0x1A8 to 4.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AD0@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva001139F0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A00@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a20@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a40@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A50@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A60@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A70@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A80@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A90@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AA0@@YA_NXZ" )() throw( ... );

class ContestableContainModuleData
{
public:
	ContestableContainModuleData();				// ILT 0x00031142

	virtual ~ContestableContainModuleData();

private:
	unsigned char m_unmodelled_004[0x1A8 - 0x04];
public:
	BFME_TABLE_BASE
	virtual void contestableContainModuleDataSlot01() = 0;
	virtual void contestableContainModuleDataSlot02() = 0;
	virtual void contestableContainModuleDataSlot03() = 0;
	virtual void contestableContainModuleDataSlot04() = 0;
	virtual void contestableContainModuleDataSlot05() = 0;
	virtual void contestableContainModuleDataSlot06() = 0;
	virtual void contestableContainModuleDataSlot07() = 0;
	virtual void contestableContainModuleDataSlot08() = 0;
	virtual void contestableContainModuleDataSlot09() = 0;
	virtual void contestableContainModuleDataSlot10() = 0;
	virtual void contestableContainModuleDataSlot11() = 0;
	virtual void contestableContainModuleDataSlot12() = 0;
	virtual void contestableContainModuleDataSlot13() = 0;
	virtual void contestableContainModuleDataSlot14() = 0;
	virtual void contestableContainModuleDataSlot15() = 0;
	virtual void contestableContainModuleDataSlot16() = 0;
};

class S4ModuleData00116640 : public ContestableContainModuleData
{
public:
	S4ModuleData00116640();

	unsigned char m_kind;					// +0x1A8
public:
	BFME_TABLE_SLOT( contestableContainModuleDataSlot01, ContestableContainModuleData, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot02, ContestableContainModuleData, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot03, ContestableContainModuleData, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot04, ContestableContainModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot05, ContestableContainModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot06, ContestableContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot07, ContestableContainModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot08, ContestableContainModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot09, ContestableContainModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot10, ContestableContainModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot11, ContestableContainModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot12, ContestableContainModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot13, ContestableContainModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot14, ContestableContainModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot15, ContestableContainModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( contestableContainModuleDataSlot16, ContestableContainModuleData, "?Rva00113AA0@@YA_NXZ" )
};

S4ModuleData00116640::S4ModuleData00116640()
{
	m_kind = 4;
}
