// cl: /DNDEBUG /MD /EHsc
// Scalar wrapper 0x002C2400 calls GiantBirdNested::~GiantBirdNested through ILT 0x000357A6.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?append@Rva003A3B50Owner@@QAEXPBURva003A3B50Input@@@Z")() throw(...);
extern "C" void __identifier("?forward@Rva003A3580@@QAEXXZ")() throw(...);
extern "C" void __identifier("?insert@Rva003A3A90Owner@@QAEXABURva003A3A90Input@@@Z")() throw(...);
extern "C" void __identifier("?insertAfterIndex@Rva003A39C0Owner@@QAEXABURva003A39C0Words@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva003A3770Obj@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?setup@Rva003A1080Owner@@QAEXHHMMH_N@Z")() throw(...);

class GiantBirdNested
{
public:
	virtual ~GiantBirdNested();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, GiantBirdNested, "?method@Rva003A3770Obj@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot02, GiantBirdNested, "?setup@Rva003A1080Owner@@QAEXHHMMH_N@Z" )
	BFME_TABLE_SLOT( tableSlot03, GiantBirdNested, "?forward@Rva003A3580@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, GiantBirdNested, "?insertAfterIndex@Rva003A39C0Owner@@QAEXABURva003A39C0Words@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, GiantBirdNested, "?insert@Rva003A3A90Owner@@QAEXABURva003A3A90Input@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, GiantBirdNested, "?append@Rva003A3B50Owner@@QAEXPBURva003A3B50Input@@@Z" )
};

void Force_GiantBirdNested_Deleting_Destructor()
{
	GiantBirdNested value;
}
