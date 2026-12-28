// ??1LivingWorldEyeTower@@UAE@XZ
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
#include <vector>

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@LivingWorldEyeTower@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?Rva0060CD60Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva0060CD70Named@@QBEPBDXZ")() throw(...);

struct TowerPair
{
    float first;
    float second;
};

class ParticleSystemHandle
{
public:
    void *m_system;
    ParticleSystemHandle *m_previous;
    ParticleSystemHandle *m_next;
};

class BfmeBaseVUQ
{
public:
    virtual ~BfmeBaseVUQ() { }
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class LivingWorldEyeTower : public BfmeBaseVUQ
{
public:
    virtual ~LivingWorldEyeTower();

private:
    AsciiString m_name;
    AsciiString m_type;
    AsciiString m_source;
    AsciiString m_effect;
    ParticleSystemHandle m_particleSystem;
    unsigned char m_unmodelled20[0x1c];
    _STL::vector<TowerPair> m_points;
    unsigned char m_unmodelled48[0x2c];
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?Rva0060CD60Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?name@Rva0060CD70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?DoXfer@LivingWorldEyeTower@@UAEXAAVXfer@@@Z" )
};

// ??1LivingWorldEyeTower@@UAE@XZ
LivingWorldEyeTower::~LivingWorldEyeTower()
{
    m_name.StringBase<char>::clear();
    m_type.StringBase<char>::clear();
    m_source.StringBase<char>::clear();
    m_effect.StringBase<char>::clear();
    m_points.clear();
}
