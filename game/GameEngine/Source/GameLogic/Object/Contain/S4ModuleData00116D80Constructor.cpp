// cl: /DNDEBUG /MD /EHsc
// Open-BFME: S4ModuleData00116D80::S4ModuleData00116D80, retail 0x0024F390,
// 28 bytes.
//
// The same shape as S4ModuleData00116640 three kilobytes earlier: run
// ContestableContainModuleData, put this class's own vftable down, and set the
// word at +0x1A8. Here it is a float, 0.5.

#include "../../../../Include/Common/ScalarTypes.h"

// Retail's base ctor is the 5-byte ILT thunk at 0x00031142
// (?j_00031142@@YAXXZ), defined only as j_00031142 in
// game/gen_small/thunks_023.cpp, so the mem-init below is a direct call to
// that thunk with ecx == this.
void j_00031142();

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
	// Retail installs this class's own vftable right after the thunk call, so
	// this local view of the base deliberately carries no virtual function: a
	// base vptr store of its own would be wrong bytes.  Virtualness, and with
	// it the vftable this ctor installs, lives on the derived class below.
	ContestableContainModuleData()
	{
		j_00031142();
	}

private:
	unsigned char m_unmodelled_004[0x1A8 - 0x04];
};

class S4ModuleData00116D80 : public ContestableContainModuleData
{
public:
	S4ModuleData00116D80();

	virtual ~S4ModuleData00116D80();

	Real m_fraction;					// +0x1A8
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot01, S4ModuleData00116D80, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot02, S4ModuleData00116D80, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot03, S4ModuleData00116D80, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot04, S4ModuleData00116D80, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot05, S4ModuleData00116D80, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot06, S4ModuleData00116D80, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot07, S4ModuleData00116D80, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot08, S4ModuleData00116D80, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot09, S4ModuleData00116D80, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot10, S4ModuleData00116D80, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot11, S4ModuleData00116D80, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot12, S4ModuleData00116D80, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot13, S4ModuleData00116D80, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot14, S4ModuleData00116D80, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot15, S4ModuleData00116D80, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( s4ModuleData00116D80Slot16, S4ModuleData00116D80, "?Rva00113AA0@@YA_NXZ" )
};

S4ModuleData00116D80::S4ModuleData00116D80()
{
	m_fraction = 0.5f;
}
