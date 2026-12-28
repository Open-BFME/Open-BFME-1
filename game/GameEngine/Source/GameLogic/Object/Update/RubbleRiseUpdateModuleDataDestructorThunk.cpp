// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: RubbleRiseUpdateModuleData dtor.
// Dual 4-element arrays of 0x0c elems at +0x54 and +0x84.

class RubbleRiseElement
{
public:
	// Retail emits no out-of-line ??1RubbleRiseElement: the 0x0c-byte element is
	// trivially destructible, so its array cleanup is inline.
	~RubbleRiseElement() {}
private:
	unsigned char m_pad[0x0c];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class RubbleRiseUpdateModuleDataBase
{
public:
	virtual ~RubbleRiseUpdateModuleDataBase() {}
private:
	unsigned char m_pad[0x50];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( RubbleRiseUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( RubbleRiseUpdateModuleDataBase )
};

class __declspec(novtable) RubbleRiseUpdateModuleData
	: public RubbleRiseUpdateModuleDataBase
{
public:
	virtual ~RubbleRiseUpdateModuleData();
private:
	RubbleRiseElement m_a[4];
	RubbleRiseElement m_b[4];
};

// ??1RubbleRiseUpdateModuleData@@UAE@XZ
RubbleRiseUpdateModuleData::~RubbleRiseUpdateModuleData()
{
}
