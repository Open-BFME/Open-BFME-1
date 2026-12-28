// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: SpawnUnitBehaviorModuleData dtor.
// Retail 80B SEH: destroy AsciiString @+0xc then @+0x8, base vtbl store. AsciiString pin 0x887940 (ICF with Oathbreakers).

// Retail destroys AsciiString members at +0x0c and +0x08 through
// releaseBuffer 0x00887940. Use the canonical four-byte string definition.
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../../../Include/Common/bfme_table_slot.h"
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

// The restored base vptr is retail 0x01073744, ??_7BfmeBaseVUQ@@6B@ (symbols.csv).
class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class __declspec(novtable) SpawnUnitBehaviorModuleData
	: public BfmeBaseVUQ
{
public:
	virtual ~SpawnUnitBehaviorModuleData();

private:
	unsigned char m_pad[0x4];
	// Named factory 0x00125D70 passes callback ILT 0x0000A727 ->
	// 0x0020D260. Its FieldParse table at RVA 0x00CA6FE8 binds
	// UnitName/+8 and UnitCommand/+0x0c to INI::parseAsciiString
	// (0x00851EE0). These are table witnesses, not inferred layout names.
	AsciiString m_unitName;
	AsciiString m_unitCommand;
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseVUQ, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseVUQ, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseVUQ, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseVUQ, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseVUQ, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseVUQ, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseVUQ, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseVUQ, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseVUQ, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseVUQ, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseVUQ, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseVUQ, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, BfmeBaseVUQ, "?Rva00113AA0@@YA_NXZ" )
};

// ??1SpawnUnitBehaviorModuleData@@UAE@XZ
SpawnUnitBehaviorModuleData::~SpawnUnitBehaviorModuleData()
{
}
