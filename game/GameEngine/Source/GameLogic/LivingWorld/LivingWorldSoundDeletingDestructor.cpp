// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: LivingWorldSound scalar-deleting destructor at retail RVA
// 0x0061BFC0 (30 bytes). Both exact constructors at 0x0061BF00 and 0x0061CA70
// install vtable 0x011173D4, whose slot zero routes through ILT 0x0001619E to
// this wrapper. The literal snapshot name corroborates identity; the complete
// destructor is called through ILT 0x0001F145.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeSaveBI@BfmeHostBI@@QAEXPAVBfmeAgentBI@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0061ba40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva0061BA30Named@@QBEPBDXZ")() throw(...);

class LivingWorldSound
{
public:
	virtual ~LivingWorldSound();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, LivingWorldSound, "?m@Gen_0061ba40@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, LivingWorldSound, "?name@Rva0061BA30Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, LivingWorldSound, "?bfmeSaveBI@BfmeHostBI@@QAEXPAVBfmeAgentBI@@@Z" )
};

void forceLivingWorldSoundDeletingDestructor()
{
	LivingWorldSound value;
}
