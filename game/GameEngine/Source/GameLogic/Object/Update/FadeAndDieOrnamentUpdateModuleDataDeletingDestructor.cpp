// cl: /DNDEBUG /MD /EHsc
//
// Retail's FadeAndDieOrnamentUpdateModuleData vtable at 0x0108E838 names
// this scalar deleting destructor in slot zero. Its call target is the
// separately matched destructor body at 0x00126E70.

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../../../Include/Common/bfme_module_data_slots.h"

class FadeAndDieOrnamentUpdateModuleDataBase
{
public:
	virtual ~FadeAndDieOrnamentUpdateModuleDataBase() {}

private:
	unsigned char m_pad[0x4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( FadeAndDieOrnamentUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( FadeAndDieOrnamentUpdateModuleDataBase )
};

class FadeAndDieOrnamentUpdateModuleData
	: public FadeAndDieOrnamentUpdateModuleDataBase
{
public:
	virtual ~FadeAndDieOrnamentUpdateModuleData();

private:
	AsciiString m_buffer;
};

// ~FadeAndDieOrnamentUpdateModuleData is matched out of line (FadeAndDieOrnamentUpdateModuleDataDestructorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceFadeAndDieOrnamentUpdateModuleDataDeletingDestructorCopy(const FadeAndDieOrnamentUpdateModuleData &that)
{
	FadeAndDieOrnamentUpdateModuleData value(that);
}
