// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
// stlport
// TransportContainModuleData, retail 0x0021FC80, 216 bytes.
// BFME stores an interned object-filter handle at +0x114, rather than
// the Generals source's inline allow/deny masks. The setter takes two
// six-word masks by value and releases/replaces that handle.
#include <bitset>
#include "StringInline.h"

struct Rva0021FC80Mask
{
    std::bitset<192> bits;
    Rva0021FC80Mask() {}
    explicit Rva0021FC80Mask(unsigned int bit) { bits.set(bit); }
};

// The empty mask is retail's global at 0x012ED8B8, which KindOf.cpp owns as
// `const BitFlags<192> KINDOFMASK_NONE`. Rva0021FC80Mask is only a six-word view
// of that object, so the canonical extern is forward declared here (a class
// template's forward declaration mangles as
// ?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B) and the view is cast at the use.
template <int NUMBITS> class BitFlags;
extern const BitFlags<192> KINDOFMASK_NONE;

struct Rva0039FF30Filter
{
    void setMasks(Rva0021FC80Mask, Rva0021FC80Mask);
    unsigned int handle;
};

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

class OpenContainModuleData
{
public:
    OpenContainModuleData();
    virtual ~OpenContainModuleData();
protected:
    unsigned char m_beforeFilter[0x110];
    Rva0039FF30Filter m_filter;
    unsigned char m_beforeFlag168[0x50];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( OpenContainModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, OpenContainModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, OpenContainModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, OpenContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, OpenContainModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, OpenContainModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, OpenContainModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, OpenContainModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, OpenContainModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, OpenContainModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, OpenContainModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, OpenContainModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, OpenContainModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, OpenContainModuleData, "?Rva00113AA0@@YA_NXZ" )
};

class TransportContainModuleData : public OpenContainModuleData
{
public:
    TransportContainModuleData();
    virtual ~TransportContainModuleData();
private:
    bool m_flag168;
    unsigned char m_padding169[3];
    float m_scalar16c;
    bool m_flag170;
    bool m_flag171;
    unsigned char m_padding172[2];
    AsciiString m_initialPayloadName;
    int m_initialPayloadCount;

public:
	BFME_TABLE_SLOT( moduleDataSlot06, OpenContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
};

// ??0TransportContainModuleData@@QAE@XZ
TransportContainModuleData::TransportContainModuleData()
{
    m_filter.setMasks(Rva0021FC80Mask(8),
                      *(const Rva0021FC80Mask *)&KINDOFMASK_NONE);
    m_flag170 = false;
    m_flag168 = false;
    m_flag171 = false;
    m_initialPayloadCount = 0;
    m_scalar16c = 1.0f;
}
