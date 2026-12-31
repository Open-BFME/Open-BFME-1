// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: DynamicShroudClearingRangeUpdateModuleData dtor.
// Nested dual-AsciiString @+0x28.

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class NestedBuffers
{
public:
	// Defined in-class: retail has no out-of-line body for it, and an
	// out-of-line definition here is a function the ledger does not declare.
	~NestedBuffers() {}

private:
	AsciiString m_a;
	AsciiString m_b;
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class DynamicShroudClearingRangeUpdateModuleDataBase
{
public:
	virtual ~DynamicShroudClearingRangeUpdateModuleDataBase() {}
private:
	unsigned char m_pad[0x24];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DynamicShroudClearingRangeUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( DynamicShroudClearingRangeUpdateModuleDataBase )
};

class __declspec(novtable) DynamicShroudClearingRangeUpdateModuleData
	: public DynamicShroudClearingRangeUpdateModuleDataBase
{
public:
	virtual ~DynamicShroudClearingRangeUpdateModuleData();
private:
	NestedBuffers m_nested;
};

// ??1DynamicShroudClearingRangeUpdateModuleData@@UAE@XZ
DynamicShroudClearingRangeUpdateModuleData::~DynamicShroudClearingRangeUpdateModuleData()
{
}
