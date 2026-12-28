// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Open-BFME7: BfmeOwnVVB scalar-deleting destructor at retail RVA
// 0x00191380 (30 bytes). The matched constructors at 0x00190340 and
// 0x001903F0 establish the owner layout, and the complete destructor at
// 0x00190490 installs vtable 0x0109BFAC while releasing the owned array,
// node list, inline BfmeElemBX array and strings.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_001906d0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?guard@Rva00190700Guard@@QAE_NPAX0@Z")() throw(...);

class BfmeOwnVVB
{
public:
	virtual ~BfmeOwnVVB();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeOwnVVB, "??_GGen_dtor_001906d0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot02, BfmeOwnVVB, "?guard@Rva00190700Guard@@QAE_NPAX0@Z" )
};

void forceBfmeOwnVVBDeletingDestructor()
{
	BfmeOwnVVB value;
}
