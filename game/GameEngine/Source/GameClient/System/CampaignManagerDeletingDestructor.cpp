// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: CampaignManager scalar-deleting destructor at retail RVA
// 0x005BC970 (30 bytes). The matched constructor at 0x005BC400 installs
// vtable 0x0110F660, whose remaining slots include the literal name getter
// returning "CampaignManager". Its slot zero routes here, and this wrapper
// calls the matched complete destructor at 0x005BC4E0 through the ILT.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?rva005BC4C0@CampaignManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva005BC4D0@CampaignManager@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@CampaignManager@@UAEXPAVXfer@@@Z")() throw(...);

class CampaignManager
{
public:
	virtual ~CampaignManager();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, CampaignManager, "?rva005BC4C0@CampaignManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, CampaignManager, "?rva005BC4D0@CampaignManager@@UAEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, CampaignManager, "?xfer@CampaignManager@@UAEXPAVXfer@@@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceCampaignManagerDeletingDestructor(const CampaignManager &that)
{
	CampaignManager value(that);
}
