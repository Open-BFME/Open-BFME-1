// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// RVA 0x003CA480: vtable 0x010EE010 matches the constructor at 0x003C8880.
#include <vector>

void j_00018a2f();

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?name@Rva003C88D0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?rva003CA0E0@LivingWorldRegionManager@@QAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?rva003CB640@LivingWorldRegionManager@@QAEXXZ")() throw(...);

class Gen_dtor_003c9b30
{
public:
    virtual ~Gen_dtor_003c9b30();
};

class BfmeBaseVUQ
{
public:
    virtual ~BfmeBaseVUQ() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class LivingWorldRegionManager : public BfmeBaseVUQ
{
public:
    virtual ~LivingWorldRegionManager();
private:
    char m_pad04[0x10];
    std::vector<void *> m_pending14;
    int m_20;
    int m_24;
    std::vector<Gen_dtor_003c9b30 *> m_campaigns28;
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?rva003CB640@LivingWorldRegionManager@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?name@Rva003C88D0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?rva003CA0E0@LivingWorldRegionManager@@QAEXPAVXfer@@@Z" )
};

LivingWorldRegionManager::~LivingWorldRegionManager()
{
	typedef void (Gen_dtor_003c9b30::*DestructorCall)();
	union { void (*raw)(void); DestructorCall member; } destructorCall;
	destructorCall.raw = j_00018a2f;

    for (unsigned int i = 0; i < m_campaigns28.size(); ++i) {
        Gen_dtor_003c9b30 *campaign = m_campaigns28[i];
        if (campaign) {
            (campaign->*destructorCall.member)();
            ::operator delete(campaign);
        }
    }
    m_campaigns28.clear();
}
