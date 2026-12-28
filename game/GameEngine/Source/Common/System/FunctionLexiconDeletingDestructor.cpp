// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: FunctionLexicon scalar-deleting destructor at retail RVA
// 0x00105540 (30 bytes). The exact FunctionLexicon constructor at 0x00105300
// installs vtable 0x01087AC0, whose slot-zero ILT 0x000133E0 routes here.
// The wrapper calls the complete destructor through ILT 0x00028763, which
// reaches the matched 0x00105350 tail destructor before the SubsystemInterface
// base destructor.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?forwardSlot1@AddressThunk00105360@@QAEXXZ")() throw(...);
extern "C" void __identifier("?init@FunctionLexicon@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00105370@@QAEXXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class FunctionLexicon
{
public:
	virtual ~FunctionLexicon();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, FunctionLexicon, "?init@FunctionLexicon@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, FunctionLexicon, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, FunctionLexicon, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, FunctionLexicon, "?forwardSlot1@AddressThunk00105360@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, FunctionLexicon, "?m@Gen_00105370@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, FunctionLexicon, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, FunctionLexicon, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, FunctionLexicon, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceFunctionLexiconDeletingDestructor(const FunctionLexicon &that)
{
	FunctionLexicon value(that);
}
