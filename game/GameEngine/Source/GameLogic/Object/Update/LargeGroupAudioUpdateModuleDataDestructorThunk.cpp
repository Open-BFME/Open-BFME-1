// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift LargeGroupAudioUpdateModuleData dtor __emit thunk to clean
// C++. Body calls an out-param remove on a global manager (SEH state 1), the
// member at +0x08 has an out-of-line dtor (state 0), and the base dtor is the
// inline vtable-store-only kind.

class LGA_Global
{
public:
    void remove(void **handle);
};

extern "C" LGA_Global __identifier("?TheBfmeObject_00C6FE10@@3VGen_00C6FE10Target@@A");
#define g_lgaGlobal __identifier("?TheBfmeObject_00C6FE10@@3VGen_00C6FE10Target@@A")

class LGA_MemberObj
{
public:
    ~LGA_MemberObj();
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class LGA_Base
{
public:
    virtual ~LGA_Base() {}

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( LGA_Base )
	BFME_MODULE_DATA_OWN_SLOTS( LGA_Base )
};

class LargeGroupAudioUpdateModuleData : public LGA_Base
{
public:
    virtual ~LargeGroupAudioUpdateModuleData();

private:
    unsigned int m_f4;
    LGA_MemberObj m_obj;
};

// ??1LargeGroupAudioUpdateModuleData@@UAE@XZ
LargeGroupAudioUpdateModuleData::~LargeGroupAudioUpdateModuleData()
{
    void *handle = this;
    g_lgaGlobal.remove(&handle);
}
