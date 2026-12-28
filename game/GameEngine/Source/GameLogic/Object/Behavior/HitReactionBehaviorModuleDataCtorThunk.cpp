// cl: /DNDEBUG /MD /EHsc
// The constructor also emits the public scalar-deleting wrapper at
// 0x00291E80 (30 bytes), which calls the complete destructor at 0x00291EB0
// through ILT 0x000295AF. Keeping that wrapper here preserves the proven
// layout and avoids a separate forcing TU defining a vptr-only constructor.
// The byte-verified ModuleFactory friend allocator fixes this class at 0x30
// bytes. Its clean destructor proves the two member subobjects at +0x18/+0x1C.

class AttributeHandleStandIn
{
public:
    AttributeHandleStandIn();
    ~AttributeHandleStandIn();

private:
    unsigned int m_value;
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class HRBMD_Base
{
public:
    virtual ~HRBMD_Base() {}

protected:
    unsigned int m_field04;
    unsigned int m_field08;
    unsigned int m_field0c;
    unsigned int m_field10;
    float m_field14;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HRBMD_Base )
	BFME_MODULE_DATA_OWN_SLOTS( HRBMD_Base )
};

class HitReactionBehaviorModuleData : public HRBMD_Base
{
public:
    HitReactionBehaviorModuleData();
    virtual ~HitReactionBehaviorModuleData();

private:
    AttributeHandleStandIn m_bufferA;
    AttributeHandleStandIn m_bufferB;
    unsigned int m_field20;
    unsigned int m_field24;
    unsigned int m_field28;
    unsigned int m_field2c;
};

// ??0HitReactionBehaviorModuleData@@QAE@XZ
HitReactionBehaviorModuleData::HitReactionBehaviorModuleData()
{
    m_field0c = 0;
    m_field10 = 0;
    m_field20 = 0;
    m_field24 = 0;
    m_field28 = 0;
    m_field2c = 0;
    m_field08 = 5;
    m_field14 = 300.0f;
}
